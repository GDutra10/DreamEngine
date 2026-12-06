#include "ScriptEngine.h"

#include <filesystem>
#include <iostream>
#include <regex>
#include <vector>
#include <format>

#include "../Loggers/Logger.h"
#include "Platform/Platform.h"

#ifndef SCRIPT_ENGINE_ASSEMBLY_NAME
#define SCRIPT_ENGINE_ASSEMBLY_NAME "DreamEngine"
#endif

#ifndef SCRIPT_ENGINE_SCRIPT_MANAGER_NAME
#define SCRIPT_ENGINE_SCRIPT_MANAGER_NAME "DreamEngine.Managers.ScriptManager"
#endif

namespace
{

struct ScriptInfoInterop
{
    const char* AssemblyName;
    const char* Name;
};

}  // namespace

using namespace DreamEngine::Core::Scripting;
using namespace DreamEngine::Core::Loggers;

void* ScriptEngine::m_spHostHandle = nullptr;
unsigned int ScriptEngine::m_sDomainId = 0;
// coreclr
coreclr_initialize_ptr ScriptEngine::m_spCoreClrInitialize = nullptr;
coreclr_create_delegate_ptr ScriptEngine::m_spCoreClrCreateDelegate = nullptr;
coreclr_shutdown_ptr ScriptEngine::m_spCoreClrShutdown = nullptr;
// scripts delegate
getScriptInfoDelegate ScriptEngine::m_spGetScriptInfoDelegate = nullptr;
releaseScriptInfoDelegate ScriptEngine::m_spReleaseScriptInfoDelegate = nullptr;
updateGameDelegate ScriptEngine::m_spUpdateGameDelegate = nullptr;
processEventDelegate ScriptEngine::m_spProcessEventDelegate = nullptr;
processCollisionEventDelegate ScriptEngine::m_spProcessCollisionEventDelegate = nullptr;
// assembly delegate
assemblyInitializeDelegate ScriptEngine::m_spAssemblyInitializeDelegate = nullptr;
assembliesUnloadDelegate ScriptEngine::m_spAssembliesUnloadDelegate = nullptr;

ScriptEngine::ScriptEngine(const ScriptEngineOptions& options) : m_options(options) {}

ScriptEngine::~ScriptEngine()
{
    Shutdown();
}

bool ScriptEngine::Initialize()
{
    if (m_isInitialized)
        return true;

    if (m_initializationAttempted)
    {
        Logger::LogError<ScriptEngine>("ScriptEngine initialization cannot be repeated");

        return false;
    }

    Logger::LogTrace<ScriptEngine>("Start");

    if (!ValidateOptions())
        return false;

    m_initializationAttempted = true;

    Logger::LogDebug<ScriptEngine>("Runtime directory: " + m_options.runtimePath.string());
    Logger::LogDebug<ScriptEngine>("Managed directory: " + m_options.managedDirectory.string());

    if (!LoadCoreCLR())
    {
        Shutdown();
        return false;
    }

    if (!InitCoreCLR())
    {
        Shutdown();
        return false;
    }

    if (!CreateCoreCLRDelegates())
    {
        Shutdown();
        return false;
    }

    m_isInitialized = true;

    Logger::LogInfo<ScriptEngine>("ScriptEngine initialized successfully");

    return true;
}

bool ScriptEngine::LoadAssembly(const std::string& assemblyPath)
{
    Logger::LogTrace<ScriptEngine>("Start");

    if (!IsRunning() || m_spAssemblyInitializeDelegate == nullptr)
    {
        Logger::LogError<ScriptEngine>("Script Engine is not running!");

        return false;
    }

    if (m_isAssemblyLoaded)
    {
        Logger::LogWarning<ScriptEngine>("The Script Engine already has an assembly loaded!");

        return false;
    }

    if (assemblyPath.empty())
    {
        Logger::LogError<ScriptEngine>("Assembly path cannot be empty!");

        return false;
    }

    const int32_t result = m_spAssemblyInitializeDelegate(assemblyPath.c_str());

    if (result != 1)
    {
        Logger::LogError<ScriptEngine>("Failed to load assembly: " + assemblyPath);

        return false;
    }

    m_isAssemblyLoaded = true;

    Logger::LogInfo<ScriptEngine>("Assembly loaded successfully!");

    return true;
}

void ScriptEngine::UnloadAssembly()
{
    Logger::LogTrace<ScriptEngine>("Start");

    if (!IsRunning() || m_spAssembliesUnloadDelegate == nullptr)
    {
        Logger::LogWarning<ScriptEngine>("Script Engine is not running!");

        return;
    }

    if (!m_isAssemblyLoaded)
        return;

    m_spAssembliesUnloadDelegate();
    m_isAssemblyLoaded = false;
}

void ScriptEngine::Shutdown()
{
    Logger::LogTrace<ScriptEngine>("Start");

    m_isInitialized = false;
    m_isAssemblyLoaded = false;

    if (m_spHostHandle != nullptr && m_spCoreClrShutdown != nullptr)
    {
        const int shutdownStatus = m_spCoreClrShutdown(m_spHostHandle, m_sDomainId);

        if (shutdownStatus != 0)
        {
            Logger::LogError<ScriptEngine>("CoreCLR shutdown failed. Error code: " + std::to_string(shutdownStatus));
        }
        else
        {
            m_spHostHandle = nullptr;
            m_sDomainId = 0;

            Logger::LogInfo<ScriptEngine>("CoreCLR shutdown successfully");
        }
    }

    ResetDelegates();
}

bool ScriptEngine::IsRunning()
{
    return m_spHostHandle != nullptr;
}

void ScriptEngine::UpdateGame(Sync::GameData* gameData, Sync::EntityData* entityDataArray, int32_t entityCount)
{
    m_spUpdateGameDelegate(gameData, entityDataArray, entityCount);
}

void ScriptEngine::ProcessEvent(int32_t eventId)
{
    m_spProcessEventDelegate(eventId);
}

void ScriptEngine::ProcessCollisionEvent(uint32_t entityId, uint32_t otherEntityId, uint32_t eventType, uint8_t isTrigger)
{
    m_spProcessCollisionEventDelegate(entityId, otherEntityId, eventType, isTrigger);
}

std::vector<ScriptInfo> ScriptEngine::GetClassInfoList()
{
    Logger::LogTrace<ScriptEngine>("Start");

    std::vector<ScriptInfo> scriptInfos;

    if (!IsRunning() || m_spGetScriptInfoDelegate == nullptr || m_spReleaseScriptInfoDelegate == nullptr)
    {
        Logger::LogWarning<ScriptEngine>("Script Engine is not running!");

        return scriptInfos;
    }

    if (!m_isAssemblyLoaded)
    {
        Logger::LogWarning<ScriptEngine>("No gameplay assembly loaded!");

        return scriptInfos;
    }

    int32_t count = 0;

    void* result = m_spGetScriptInfoDelegate(&count);

    if (result == nullptr)
        return scriptInfos;

    try
    {
        if (count > 0)
        {
            const auto* infos = static_cast<const ScriptInfoInterop*>(result);
            scriptInfos.reserve(count);

            for (int32_t i = 0; i < count; i++)
            {
                scriptInfos.push_back({infos[i].AssemblyName, infos[i].Name});
            }
        }
    }
    catch (...)
    {
        m_spReleaseScriptInfoDelegate(result, count);

        throw;
    }

    m_spReleaseScriptInfoDelegate(result, count);

    if (scriptInfos.empty())
        Logger::LogWarning<ScriptEngine>("No classes found inheriting from Script!");

    return scriptInfos;
}

bool ScriptEngine::BuildTpaList(std::string& tpaList) const
{
    Logger::LogTrace<ScriptEngine>("Start");

    std::string result;

    try
    {
        for (const auto& entry : std::filesystem::directory_iterator(m_options.runtimePath))
        {
            if (!entry.is_regular_file())
                continue;

            if (entry.path().extension() != ".dll")
                continue;

            if (!result.empty())
                result += ";";

            result += entry.path().string();
        }
    }
    catch (const std::filesystem::filesystem_error& exception)
    {
        Logger::LogError<ScriptEngine>(std::string("Failed to build TPA list: ") + exception.what());

        return false;
    }

    if (result.empty())
    {
        Logger::LogError<ScriptEngine>("No runtime assemblies found");

        return false;
    }

    result += ";";
    result += (m_options.managedDirectory / "DreamEngine.dll").string();

    tpaList = std::move(result);

    return true;
}

bool ScriptEngine::LoadCoreCLR()
{
    Logger::LogTrace<ScriptEngine>("Start");

    const auto libraryPath = m_options.runtimePath / "coreclr.dll";

    Logger::LogDebug<ScriptEngine>("Loading CoreCLR: " + libraryPath.string());

    m_pCoreClrLibrary = LoadLibrary(libraryPath.string().c_str());

    if (!m_pCoreClrLibrary)
    {
        Logger::LogError<ScriptEngine>("Failed to load CoreCLR: " + libraryPath.string());

        return false;
    }

    m_spCoreClrInitialize = reinterpret_cast<coreclr_initialize_ptr>(GetFunction(m_pCoreClrLibrary, "coreclr_initialize"));
    m_spCoreClrCreateDelegate = reinterpret_cast<coreclr_create_delegate_ptr>(GetFunction(m_pCoreClrLibrary, "coreclr_create_delegate"));
    m_spCoreClrShutdown = reinterpret_cast<coreclr_shutdown_ptr>(GetFunction(m_pCoreClrLibrary, "coreclr_shutdown"));

    if (!m_spCoreClrInitialize || !m_spCoreClrCreateDelegate || !m_spCoreClrShutdown)
    {
        Logger::LogError<ScriptEngine>("Failed to load CoreCLR APIs");

        return false;
    }

    return true;
}

bool ScriptEngine::InitCoreCLR()
{
    Logger::LogTrace<ScriptEngine>("Start");

    const auto executable = Platform::Platform::GetExecutablePath();
    const std::string executablePath = executable.string();
    const std::string executableDirectory = executable.parent_path().string();
    const std::string managedDirectory = m_options.managedDirectory.string();
    const std::string runtimeDirectory = m_options.runtimePath.string();

    std::string tpaPaths;

    if (!BuildTpaList(tpaPaths))
        return false;

    const std::string nativePaths = executableDirectory + ";" + runtimeDirectory + ";" + managedDirectory;
    const char* propertyValues[] = {tpaPaths.c_str(), managedDirectory.c_str(), nativePaths.c_str()};
    const char* propertyKeys[] = {
        "TRUSTED_PLATFORM_ASSEMBLIES",
        "APP_PATHS",
        "NATIVE_DLL_SEARCH_DIRECTORIES"
    };

    Logger::LogDebug<ScriptEngine>("Initializing CoreCLR host");

    const int initStatus = m_spCoreClrInitialize(
        executablePath.c_str(), "DreamEngineDomain",// Path to your C++ executable
        static_cast<int>(std::size(propertyKeys)),  // Friendly name for the AppDomain
        propertyKeys,                               // Number of properties
        propertyValues,                             // Pointer to keys
        &m_spHostHandle,                            // Pointer to values
        &m_sDomainId                                // [OUT] Handle to the runtime
    );                                              // [OUT] AppDomain ID

    if (initStatus != 0)
    {
        Logger::LogError<ScriptEngine>("Failed to initialize CoreCLR. Error code: " + std::to_string(initStatus));

        return false;
    }

    Logger::LogInfo<ScriptEngine>("CoreCLR initialized successfully");

    return true;
}

bool ScriptEngine::ValidateOptions() const
{
    namespace fs = std::filesystem;

    std::error_code error;

    if (!fs::is_directory(m_options.runtimePath, error))
    {
        Logger::LogError<ScriptEngine>("Invalid CoreCLR runtime directory: " + m_options.runtimePath.string());

        return false;
    }

    if (!fs::is_directory(m_options.managedDirectory, error))
    {
        Logger::LogError<ScriptEngine>("Invalid managed assembly directory: " + m_options.managedDirectory.string());

        return false;
    }

    const auto coreClrPath = m_options.runtimePath / "coreclr.dll";

    if (!fs::is_regular_file(coreClrPath, error))
    {
        Logger::LogError<ScriptEngine>("CoreCLR library not found: " + coreClrPath.string());

        return false;
    }

    const auto frameworkPath = m_options.managedDirectory / "DreamEngine.dll";

    if (!fs::is_regular_file(frameworkPath, error))
    {
        Logger::LogError<ScriptEngine>("Managed DreamEngine assembly not found: " + frameworkPath.string());

        return false;
    }

    return true;
}

template <typename TDelegate>
bool ScriptEngine::BindDelegate(const char* methodName, TDelegate& delegate)
{
    delegate = nullptr;

    void* function = nullptr;

    const int status = m_spCoreClrCreateDelegate(
        m_spHostHandle,
        m_sDomainId,
        SCRIPT_ENGINE_ASSEMBLY_NAME,
        SCRIPT_ENGINE_SCRIPT_MANAGER_NAME,
        methodName,
        &function);

    if (status != 0 || function == nullptr)
    {
        Logger::LogError<ScriptEngine>(std::format("Failed to bind '{}' delegate. Error code: {}", methodName, status));

        return false;
    }

    delegate = reinterpret_cast<TDelegate>(function);

    Logger::LogDebug<ScriptEngine>(std::format("Delegate '{}' bound successfully", methodName));

    return true;
}

std::string ScriptEngine::NormalizePath(const std::string& path)
{
#ifdef _WIN32
    std::string normalized = path;
    std::replace(normalized.begin(), normalized.end(), '/', '\\');
    return normalized;
#else
    return path;
#endif
}

bool ScriptEngine::CreateCoreCLRDelegates()
{
    Logger::LogTrace<ScriptEngine>("Start");

    return BindDelegate("GetScriptInfo", m_spGetScriptInfoDelegate) &&
           BindDelegate("UpdateGame", m_spUpdateGameDelegate) &&
           BindDelegate("AssemblyInitialize", m_spAssemblyInitializeDelegate) &&
           BindDelegate("AssembliesUnload", m_spAssembliesUnloadDelegate) &&
           BindDelegate("ReleaseScriptInfos", m_spReleaseScriptInfoDelegate) &&
           BindDelegate("ProcessEvent", m_spProcessEventDelegate) &&
           BindDelegate("ProcessCollisionEvent", m_spProcessCollisionEventDelegate);
}

// Helper functions to load CoreCLR
HMODULE ScriptEngine::LoadLibrary(const char* path)
{
    return LoadLibraryA(path);
}

FARPROC ScriptEngine::GetFunction(HMODULE library, const char* name)
{
    return GetProcAddress(library, name);
}

void ScriptEngine::ResetDelegates()
{
    m_spAssemblyInitializeDelegate = nullptr;
    m_spAssembliesUnloadDelegate = nullptr;

    m_spGetScriptInfoDelegate = nullptr;
    m_spReleaseScriptInfoDelegate = nullptr;

    m_spUpdateGameDelegate = nullptr;
    m_spProcessEventDelegate = nullptr;
    m_spProcessCollisionEventDelegate = nullptr;
}

