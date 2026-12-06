using DreamEngine.Commands;
using DreamEngine.Core;
using DreamEngine.ECS;
using DreamEngine.Exceptions;
using DreamEngine.Extensions;
using DreamEngine.Physics;
using DreamEngine.Scripting;
using DreamEngine.Sync;
using DreamEngine.Sync.Data;
using System.Reflection;
using System.Runtime.CompilerServices;
using System.Runtime.InteropServices;
using System.Runtime.Loader;

namespace DreamEngine.Managers;

internal static class ScriptManager
{
    private static AssemblyLoadContext? _scriptLoadContext = null;
    private static Assembly? _assembly = null;

    public static int AssemblyInitialize(string assemblyPath)
    {
        AssemblyLoadContext? context = null;

        try
        {
            if (_scriptLoadContext is not null || _assembly is not null)
            {
                Logger.LogError("An assembly is already loaded.");

                return 0;
            }

            Logger.LogInfo($"Initializing Assembly: {assemblyPath}");

            byte[] assemblyBytes = File.ReadAllBytes(assemblyPath);
            context = new AssemblyLoadContext(assemblyPath, true);
            using var stream = new MemoryStream(assemblyBytes);
            var assembly = context.LoadFromStream(stream);

            _scriptLoadContext = context;
            _assembly = assembly;

            return 1;
        }
        catch (Exception e)
        {
            Logger.LogError(e.ToString());

            context?.Unload();

            return 0;
        }
    }

    public static void AssembliesUnload()
    {
        try
        {
            if (_scriptLoadContext is null)
                return;

            Logger.LogInfo($"Unloading Assembly: {_assembly?.FullName ?? "<not loaded>"}");

            var context = _scriptLoadContext;
            context.Unload();

            _assembly = null;
            _scriptLoadContext = null;

            Logger.LogInfo("Assembly unload requested!");
        }
        catch (Exception e)
        {
            Logger.LogError(e.ToString());
        }
    }

    public static IntPtr GetScriptInfo(out int count)
    {
        count = 0;

        if (_scriptLoadContext is null || _assembly is null)
            return IntPtr.Zero;

        var result = new List<ScriptInfo>();

        foreach (var assembly in _scriptLoadContext.Assemblies)
        {
            foreach (var type in assembly.GetTypes())
            {
                if (type.IsSubclassOf(typeof(Script)))
                {
                    Logger.LogInfo($"Script Found: {type.FullName}, {assembly.GetName().Name}");

                    result.Add(new ScriptInfo
                    {
                        AssemblyName = Marshal.StringToHGlobalAnsi(assembly.GetName().Name),
                        Name = Marshal.StringToHGlobalAnsi(type.FullName)
                    });
                }
            }
        }

        count = result.Count;

        // Allocate memory for the result array
        var size = Marshal.SizeOf<ScriptInfo>();
        var ptr = Marshal.AllocHGlobal(size * count);

        for (int i = 0; i < count; i++)
        {
            var structPtr = IntPtr.Add(ptr, i * size);
            Marshal.StructureToPtr(result[i], structPtr, false);
        }

        return ptr;
    }

    public static void ReleaseScriptInfos(IntPtr ptr, int count)
    {
        var size = Marshal.SizeOf(typeof(ScriptInfo));

        for (var i = 0; i < count; i++)
        {
            IntPtr structPtr = IntPtr.Add(ptr, i * size);
            var native = Marshal.PtrToStructure<ScriptInfo>(structPtr);

            Marshal.FreeHGlobal(native.AssemblyName);
            Marshal.FreeHGlobal(native.Name);
        }

        Marshal.FreeHGlobal(ptr);
    }

    public static unsafe void UpdateGame(IntPtr gameDataHandle, IntPtr entitiesDataArrayPtr, int entityCount)
    {
        try
        {
            GameData* gameDataPtr = (GameData*)gameDataHandle;
            GameData gameData = *gameDataPtr;
            EntityData* entityData = (EntityData*)entitiesDataArrayPtr;

            // Sync managed scene from native data
            GameSynchronizer.Synchronize(ref gameData, entityData, entityCount);

            var entities = Game.Scene.Entities.Select(e => e.Value);

            CommandQueue.Process();

            // Scripts
            foreach (var entity in entities)
                entity.Script?.Update();

            // Map id -> index once
            var indexById = new Dictionary<uint, int>(entityCount);
            
            for (var i = 0; i < entityCount; i++)
                indexById[entityData[i].id] = i;

            // Write changes directly into native buffer
            Game.Scene.Update(indexById, entityData);

            // Write back game data (only if you actually modify it)
            //Marshal.StructureToPtr(gameData, gameDataHandle, false);
            *gameDataPtr = gameData;
        }
        catch (Exception e)
        {
            Logger.LogError(e.ToString());
        }
    }

    public static void ProcessEvent(int eventId)
    {
        try
        {
            UiManager.HandleEvent(eventId);
        }
        catch (Exception e)
        {
            Logger.LogError(e.ToString());
        }
    }

    public static void ProcessCollisionEvent(uint entityId, uint otherEntityId, uint eventType, byte isTrigger)
    {
        if (!Game.Scene.Entities.TryGetValue(entityId, out var entity))
            return;

        if (entity.Script == null)
            return;

        if (!Game.Scene.Entities.TryGetValue(otherEntityId, out var other))
            return;

        var type = (CollisionEventType)eventType;

        if (isTrigger.ToBool())
        {
            switch (type)
            {
                case CollisionEventType.Enter:
                    entity.Script.OnTriggerEnter(other);
                    break;

                case CollisionEventType.Stay:
                    entity.Script.OnTriggerStay(other);
                    break;

                case CollisionEventType.Exit:
                    entity.Script.OnTriggerExit(other);
                    break;
            }

            return;
        }

        switch (type)
        {
            case CollisionEventType.Enter:
                entity.Script.OnCollisionEnter(other);
                break;

            case CollisionEventType.Stay:
                entity.Script.OnCollisionStay(other);
                break;

            case CollisionEventType.Exit:
                entity.Script.OnCollisionExit(other);
                break;
        }
    }

    internal static IntPtr CreateInstance(string assemblyName, string name)
    {
        try
        {
            if (_assembly is null || _assembly.GetName().Name != assemblyName)
                throw new NotFoundAssemblyException(assemblyName);

            var type = _assembly.GetType(name);

            if (type is null)
                throw new TypeNotFoundException(name, assemblyName);

            var instance = Activator.CreateInstance(type);

            if (!type.IsSubclassOf(typeof(Script)))
                throw new InvalidScriptTypeException(type);

            // create on GC
            var handle = GCHandle.Alloc(instance);

            return GCHandle.ToIntPtr(handle);
        }
        catch (Exception e)
        {
            Logger.LogError(e.ToString());
        }

        return IntPtr.Zero;
    }
}
