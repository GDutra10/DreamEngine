#ifndef CORE_SCRIPTING_SCRIPT_ENGINE_OPTIONS_H_
#define CORE_SCRIPTING_SCRIPT_ENGINE_OPTIONS_H_

#include <filesystem>

namespace DreamEngine::Core::Scripting
{

struct ScriptEngineOptions
{
    std::filesystem::path runtimePath;
    std::filesystem::path managedDirectory;
    std::filesystem::path initialAssemblyPath;
};

}  // namespace DreamEngine::Core::Scripting
#endif