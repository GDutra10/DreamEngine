#ifndef CORE_SCRIPTING_SCRIPT_ENGINE_H_
#define CORE_SCRIPTING_SCRIPT_ENGINE_H_

#include <string>
#include <vector>
#include <cstdint>
//#include <windows.h>
#include "coreclrhost.h"
#include "ScriptInfo.h"
#include "CoreExport.h"
#include "ScriptEngineOptions.h"
#include "Sync/EntityData.h"
#include "Sync/GameData.h"

namespace DreamEngine::Core::Scripting
{

// to avoid add windows.h
#define MAX_PATH 260

typedef void* HMODULE;
typedef void* FARPROC;
typedef unsigned long DWORD;

extern "C"
{
    __declspec(dllimport) HMODULE __stdcall LoadLibraryA(const char* lpLibFileName);
    __declspec(dllimport) FARPROC __stdcall GetProcAddress(HMODULE hModule, const char* lpProcName);
    __declspec(dllimport) int __stdcall FreeLibrary(HMODULE hModule);
    __declspec(dllimport) DWORD __stdcall GetModuleFileNameA(HMODULE hModule, char* lpFilename, DWORD nSize);
}

// scripts manager
typedef void* (*getScriptInfoDelegate)(int32_t*);
typedef void (*releaseScriptInfoDelegate)(void*, int32_t);
typedef void (*updateGameDelegate)(Sync::GameData*, Sync::EntityData*, int32_t);
typedef void (*processEventDelegate)(int32_t);
typedef void (*processCollisionEventDelegate)(uint32_t entityId, uint32_t otherEntityId, uint32_t eventType, uint8_t isTrigger);

// assembly manager
typedef int32_t (*assemblyInitializeDelegate)(const char*);
typedef void (*assembliesUnloadDelegate)();

class CORE_API ScriptEngine
{
   public:
    ScriptEngine(const ScriptEngineOptions& options);
    ~ScriptEngine();

    bool Initialize();
    bool LoadAssembly(const std::string& assemblyPath);
    void UnloadAssembly();
    void Shutdown();
    bool IsRunning();

    static void UpdateGame(Sync::GameData* gameData, Sync::EntityData* entityDataArray, int32_t entityCount);
    static void ProcessEvent(int32_t eventId);
    static void ProcessCollisionEvent(uint32_t entityId, uint32_t otherEntityId, uint32_t eventType, uint8_t isTrigger);
    std::vector<ScriptInfo> GetClassInfoList();

   private:
    ScriptEngineOptions m_options;
    bool m_isInitialized = false;
    bool m_initializationAttempted = false;
    // .NET runtime
    static void* m_spHostHandle;
    static unsigned int m_sDomainId;
    void* m_pCoreClrLibrary = nullptr;
    bool m_isAssemblyLoaded = false;
    // coreclr functions
    static coreclr_initialize_ptr m_spCoreClrInitialize;
    static coreclr_create_delegate_ptr m_spCoreClrCreateDelegate;
    static coreclr_shutdown_ptr m_spCoreClrShutdown;
    // scripts delegate
    static getScriptInfoDelegate m_spGetScriptInfoDelegate;
    static releaseScriptInfoDelegate m_spReleaseScriptInfoDelegate;
    static updateGameDelegate m_spUpdateGameDelegate;
    static processEventDelegate m_spProcessEventDelegate;
    static processCollisionEventDelegate m_spProcessCollisionEventDelegate;
    // assembly delegate
    static assemblyInitializeDelegate m_spAssemblyInitializeDelegate;
    static assembliesUnloadDelegate m_spAssembliesUnloadDelegate;

    bool LoadCoreCLR();
    bool InitCoreCLR();
    bool CreateCoreCLRDelegates();
    bool ValidateOptions() const;
    template <typename TDelegate>
    bool BindDelegate(const char* methodName, TDelegate& delegate);
    static std::string NormalizePath(const std::string& path);

    // helper functions
    static HMODULE LoadLibrary(const char* path);
    bool BuildTpaList(std::string& tpaList) const;
    static FARPROC GetFunction(HMODULE library, const char* name);
    void ResetDelegates();
};
}  // namespace DreamEngine::Core::Scripts
#endif