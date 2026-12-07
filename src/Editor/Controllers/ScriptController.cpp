#include "ScriptController.h"

#include <string>

#include "DotNetCliController.h"
#include "../EditorDefine.h"
#include "../../Core/Application.h"
#include "../../Core/Loggers/Logger.h"
#include "../../Core/ECS/Components/ScriptComponent.h"
#include "../../Core/Scripting/ScriptRegistry.h"

using namespace DreamEngine::Core;
using namespace DreamEngine::Core::ECS::Components;
using namespace DreamEngine::Core::Loggers;
using namespace DreamEngine::Core::Scripting;
using namespace DreamEngine::Editor::Controllers;

DreamEngine::Editor::Controllers::ScriptController::ScriptController(EditorContext& editorContext, ResourceController& resourceController) 
    : m_editorContext(editorContext)
    , m_resourceController(resourceController) {}

void ScriptController::ReloadScripts()
{
    Logger::LogTrace<ScriptController>("Start");

    if (!BuildSolution())
        return;

    const auto& projectConfig = m_editorContext.GetProjectConfiguration();
    ScriptEngine* scriptEngine = Application::Instance().GetScriptEngine();

    if (scriptEngine == nullptr || !scriptEngine->IsRunning())
    {
        Logger::LogError<ScriptController>("Script Engine is not running!");

        return;
    }

    const auto assemblyPath = std::filesystem::path(projectConfig.csProjectDebugPath) / projectConfig.csProjectDebugDll;
    scriptEngine->UnloadAssembly();

    if (!scriptEngine->LoadAssembly(assemblyPath.string()))
    {
        Logger::LogError<ScriptController>("Could not reload gameplay scripts!");

        return;
    }

    const auto scriptInfo = scriptEngine->GetClassInfoList();

    ScriptRegistry::Synchronize(scriptInfo);

    Logger::LogTrace<ScriptController>("Finish");
}

bool ScriptController::BuildSolution()
{
    Logger::LogTrace<ScriptController>("Start");

    const auto& projectConfig = m_editorContext.GetProjectConfiguration();
    const int result = DotNetCliController::Build(projectConfig.csProjectPath, projectConfig.csSolution);

    if (result == EDITOR_DOTNET_CLI_COMMAND_RESULT_SUCCESS)
    {
        Logger::LogInfo<ScriptController>("Build succeeded!");

        return true;
    }
    
    Logger::LogError<ScriptController>("Build failed with error code: " + std::to_string(result));

    return false;
}
