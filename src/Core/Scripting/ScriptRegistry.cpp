#include "ScriptRegistry.h"

#include <algorithm>
#include <string>

#include "Loggers/Logger.h"
#include "Resources/ResourceManager.h"

using namespace DreamEngine::Core::Scripting;
using namespace DreamEngine::Core::Resources;
using namespace DreamEngine::Core::Loggers;

void ScriptRegistry::Synchronize(const std::vector<ScriptInfo>& scriptInfos)
{
    Logger::LogTrace<ScriptRegistry>("Start");

    ResourceManager& resourceManager = ResourceManager::Instance();
    const auto& scripts = resourceManager.GetScripts();

    // Register new scripts
    for (const ScriptInfo& scriptInfo : scriptInfos)
    {
        const auto scriptIt = std::ranges::find_if(scripts, [&scriptInfo](const auto& pair) 
            { 
                return scriptInfo.AssemblyName == pair.second->GetAssemblyName() && scriptInfo.Name == pair.second->GetClassName(); 
            }
        );

        if (scriptIt != scripts.end())
            continue;

        std::string name = scriptInfo.Name;
        const size_t dotPos = name.find('.');
        name = dotPos != std::string::npos ? name.substr(dotPos + 1) : name;

        Script* script = new Script(scriptInfo.Name, scriptInfo.AssemblyName);
        script->name = name;

        resourceManager.AddScript(scriptInfo.Name, script);
    }

    // Identify obsolete scripts
    std::vector<Script*> scriptsToRemove;

    for (const auto& [resourceId, script] : scripts)
    {
        const auto scriptInfoIt = std::ranges::find_if(scriptInfos, [script](const ScriptInfo& scriptInfo) 
            { 
                return scriptInfo.AssemblyName == script->GetAssemblyName() && scriptInfo.Name == script->GetClassName(); 
            }
        );

        if (scriptInfoIt == scriptInfos.end())
            scriptsToRemove.push_back(script);
    }

    // Remove obsolete scripts
    for (Script* script : scriptsToRemove)
        resourceManager.RemoveScript(script);

    Logger::LogTrace<ScriptRegistry>("Finish");
}