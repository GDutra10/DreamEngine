#include "RuntimeScene.h"

#include <format>
#include <stdexcept>
#include <vector>

#include "Application.h"
#include "AssetManagement/EntityDependencyCollector.h"
#include "Assets/Scenes/SceneAssetData.h"
#include "Loggers/Logger.h"
#include "Scripting/ScriptEngine.h"
#include "Scripting/ScriptRegistry.h"

using namespace DreamEngine::Games::GameLauncher;
using namespace DreamEngine::Core;
using namespace DreamEngine::Core::AssetManagement;
using namespace DreamEngine::Core::Assets::Scenes;
using namespace DreamEngine::Core::IO::Packaging;
using namespace DreamEngine::Core::Loggers;
using namespace DreamEngine::Core::Scripting;

RuntimeScene::RuntimeScene(const std::string& sceneId, RuntimeAssetLoader& assetLoader) : Scene(sceneId), m_sceneId(sceneId), m_assetLoader(assetLoader) {}

void RuntimeScene::Initialize()
{
    Logger::LogInfo<RuntimeScene>(std::format("Initializing scene: {}", m_sceneId));

    Scene::Initialize();
    SetMustRunScriptComponents(false);

    // Register managed scripts
    RegisterScripts();

    // Preload application-wide fonts
    if (!m_assetLoader.PreloadFonts())
        throw std::runtime_error("Could not preload fonts");

    // Load scene definition
    SceneAssetData asset;
    if (!m_assetLoader.LoadScene(m_sceneId, asset))
        throw std::runtime_error(std::format("Could not load scene: {}", m_sceneId));

    // Collect and load scene dependencies
    std::vector<ResourceKey> dependencies;
    EntityDependencyCollector::Collect(asset.definition, dependencies);

    if (!m_assetLoader.LoadDependencies(dependencies))
        throw std::runtime_error(std::format("Could not load scene dependencies: {}", m_sceneId));

    // Reconstruct scene
    ApplyDefinition(asset.definition);

    // Enable managed gameplay
    SetMustRunScriptComponents(true);

    Logger::LogInfo<RuntimeScene>(std::format("Scene initialized: {} ({} entities, {} direct dependencies)", m_sceneId, asset.definition.entities.size(), dependencies.size()));
}

void RuntimeScene::RegisterScripts()
{
    ScriptEngine* scriptEngine = Application::Instance().GetScriptEngine();
    if (scriptEngine == nullptr || !scriptEngine->IsRunning())
        throw std::runtime_error("Script Engine is not running");

    const auto scriptInfos = scriptEngine->GetClassInfoList();
    ScriptRegistry::Synchronize(scriptInfos);

    Logger::LogInfo<RuntimeScene>(std::format("Discovered managed scripts: {}", scriptInfos.size()));
}