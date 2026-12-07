#include <cstdlib>
#include <exception>
#include <filesystem>
#include <iostream>
#include <map>
#include <stdexcept>
#include <string>
#include <vector>
#include <memory>

#include "Application.h"
#include "AssetManagement/RuntimeAssetLoader.h"
#include "AssetManagement/RuntimeAssetRegistry.h"
#include "Assets/Configurations/GameConfigurationAssetSerializer.h"
#include "EngineDefine.h"
#include "GameSystem/Game.h"
#include "GameSystem/GameConfiguration.h"
#include "IO/Packaging/AssetPackReader.h"
#include "Resources/ResourceManager.h"

#include "RuntimeScene.h"
#include "Loggers/ConsoleLogSink.h"
#include "Loggers/Logger.h"
#include "Platform/Platform.h"

using namespace DreamEngine::Core;
using namespace DreamEngine::Core::GameSystem;
using namespace DreamEngine::Core::IO::Packaging;
using namespace DreamEngine::Core::AssetManagement;
using namespace DreamEngine::Core::Assets::Configurations;
using namespace DreamEngine::Core::Resources;
using namespace DreamEngine::Games::GameLauncher;

namespace
{

class AssetLoaderScope final
{
   public:
    AssetLoaderScope(ResourceManager& resourceManager, IAssetLoader& assetLoader) : m_resourceManager(resourceManager) { m_resourceManager.SetAssetLoader(&assetLoader); }

    ~AssetLoaderScope() { m_resourceManager.SetAssetLoader(nullptr); }

    AssetLoaderScope(const AssetLoaderScope&) = delete;
    AssetLoaderScope& operator=(const AssetLoaderScope&) = delete;

   private:
    ResourceManager& m_resourceManager;
};

bool LoadGameConfiguration(AssetPackReader& reader, GameConfiguration& configuration)
{
    const auto* entry = reader.Find(AssetType::GameConfiguration, DEPK_GAME_CONFIGURATION_ID);

    if (entry == nullptr)
    {
        std::cerr << "Game configuration not found" << std::endl;

        return false;
    }

    std::vector<uint8_t> payload;

    if (!reader.Read(AssetType::GameConfiguration, DEPK_GAME_CONFIGURATION_ID, payload))
    {
        std::cerr << "Could not read game configuration" << std::endl;

        return false;
    }

    if (!GameConfigurationAssetSerializer::Deserialize(payload, entry->version, configuration))
    {
        std::cerr << "Invalid game configuration" << std::endl;

        return false;
    }

    return true;
}

}  // namespace

int main()
{
    try
    {
#ifdef _DEBUG
        DreamEngine::Core::Loggers::Logger::Attach(new DreamEngine::Core::Loggers::ConsoleLogSink());
#endif

        const auto executableDirectory = DreamEngine::Core::Platform::Platform::GetExecutableDirectory();
        const auto packagePath = executableDirectory / "Game.pak";

        // Open game package
        AssetPackReader assetPackReader;

        if (!assetPackReader.Open(packagePath))
        {
            std::cerr << "Could not open game package: " << packagePath << std::endl;

            return EXIT_FAILURE;
        }

        // Load game configuration
        GameConfiguration configuration;

        if (!LoadGameConfiguration(assetPackReader, configuration))
            return EXIT_FAILURE;

        // Discover available assets
        RuntimeAssetRegistry assetRegistry(assetPackReader);

        if (!assetRegistry.Contains({AssetType::Scene, configuration.startupSceneId}))
        {
            std::cerr << "Startup scene not found: " << configuration.startupSceneId << std::endl;

            return EXIT_FAILURE;
        }

        // Configure asset loading
        ResourceManager& resourceManager = ResourceManager::Instance();
        RuntimeAssetLoader assetLoader(assetRegistry, assetPackReader, resourceManager);
        AssetLoaderScope assetLoaderScope(resourceManager, assetLoader);

        // Configure application
        auto& options = configuration.applicationOptions;
        auto& scriptEngineOptions = options.scriptEngineOptions;
        scriptEngineOptions.runtimePath = executableDirectory / "Runtime" / "DotNet";
        scriptEngineOptions.managedDirectory = executableDirectory / "Managed";
        scriptEngineOptions.initialAssemblyPath = executableDirectory / configuration.scriptAssembly;

        const auto& window = options.windowConfiguration;

        // Initialize game
        std::vector<std::unique_ptr<RuntimeScene>> runtimeScenes;
        std::map<std::string, Scene*> scenes;

        const auto sceneAssets = assetRegistry.GetAssets(AssetType::Scene);
        runtimeScenes.reserve(sceneAssets.size());

        for (const auto& sceneAsset : sceneAssets)
        {
            auto runtimeScene = std::make_unique<RuntimeScene>(sceneAsset.resourceId, assetLoader);
            scenes.emplace(sceneAsset.resourceId, runtimeScene.get());
            runtimeScenes.push_back(std::move(runtimeScene));
        }

        Game game(window.width, window.height, executableDirectory.string(), scenes);

        if (!game.SetStartupScene(configuration.startupSceneId))
            return EXIT_FAILURE;

        return Application::Instance().Run(&game, options) ? EXIT_SUCCESS : EXIT_FAILURE;
    }
    catch (const std::exception& exception)
    {
        std::cerr << exception.what() << std::endl;

        return EXIT_FAILURE;
    }
}