using DreamEngine.Audio;
using DreamEngine.Core;
using DreamEngine.ECS;
using DreamEngine.ECS.Components;
using DreamEngine.Math;
using DreamEngine.Sync;
using DreamEngine.Sync.Data;

namespace DreamEngine;

public class Scene
{
    public bool ShowCursor { get; internal set; }
    
    public Transform CameraTransform => CameraEntity.Transform;

    public SceneEnvironment Environment => environment;
    
    internal SceneEnvironment environment = new ();

    internal Dictionary<uint, Entity> Entities { get; } = [];
    internal Dictionary<uint, Entity> EntitiesToAdd { get; } = [];

    internal Entity CameraEntity { get; set; } = null!;

    public Entity CreateEntity(string tag, string name, Vector3 position)
    {
        var entity = SceneManager.CreateEntity(tag, name, position);

        EntitiesToAdd[entity.Id] = entity;

        entity.MustProcessCommandsNextUpdate = true;

        return entity;
    }

    public bool DestroyEntity(Entity entity)
    {
        return entity != null && SceneManager.DestroyEntity(entity.Id);
    }

    public bool PrefabInstantiate(string resourceId, Vector3 position) => SceneManager.PrefabInstantiate(resourceId, position);

    public void SetShowCursor(bool showCursor)
    {
        if (!SceneManager.SetShowCursor(showCursor))
            return;

        ShowCursor = showCursor;
    }

    public void SetGlobalLight(Color color, float intensity)
    {
        if (!SceneManager.SetGlobalLight(color.Red, color.Green, color.Blue, intensity))
            return;

        environment.Light = new Color()
        {
            Red = color.Red,
            Green = color.Green,
            Blue = color.Blue,
        };

        environment.LightIntensity = intensity;
    }

    public void SetCamera(CameraComponent cameraComponent)
    {
        var entityId = cameraComponent.EntityId;

        if (!SceneManager.SetCamera(entityId))
            return;

        CameraEntity = Entities[entityId];
    }

    internal void ClearEntities()
    {
        foreach (var entity in Entities.Values)
            entity.ReleaseScript();

        foreach (var entity in EntitiesToAdd.Values)
            entity.ReleaseScript();

        Entities.Clear();
        EntitiesToAdd.Clear();
    }

    public void ChangeScene(string sceneName)
    {
        if (!SceneManager.ChangeScene(sceneName))
            return;

        ClearEntities();
    }

    internal Entity CreateEntity(uint id)
    {
        var entity = new Entity()
        {
            Id = id,
        };

        Entities[id] = entity;

        return entity;
    }

    internal unsafe void Update(Dictionary<uint, int> indexById, EntityData* entityData)
    {
        foreach (var kv in Entities)
        {
            if (!indexById.TryGetValue(kv.Key, out var idx))
                continue;

            EntitySynchronizer.SynchronizeFromTo(kv.Value, ref entityData[idx]);
        }

        foreach (var entityToAdd in EntitiesToAdd)
        {
            Entities[entityToAdd.Key] = entityToAdd.Value;
        }

        if (EntitiesToAdd.Count > 0)
            EntitiesToAdd.Clear();
    }

    internal Entity? GetEntity(uint id) => Entities.TryGetValue(id, out var entity) ? entity : null;

    public struct SceneEnvironment
    {
        public Color Light { get; set; }
        public float LightIntensity { get; set; }
    }

    public static class Audio
    { 
        public static AudioHandle Play(string resourceId, AudioPlayOptions audioPlayOptions) => AudioSystem.Play(resourceId, audioPlayOptions);
        public static AudioHandle Play(Entity entity, string resourceId, AudioPlayOptions audioPlayOptions) => AudioSystem.Play(entity.Id, resourceId, audioPlayOptions);
        public static void Stop(AudioHandle handle) => AudioSystem.Stop(handle);
        public static void Pause(AudioHandle handle) => AudioSystem.Pause(handle);
        public static void Resume(AudioHandle handle) => AudioSystem.Resume(handle);
    }
}