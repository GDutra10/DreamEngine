#include <cstdlib>
#include <exception>
#include <filesystem>
#include <iostream>
#include <map>
#include <stdexcept>
#include <string>
#include <vector>

#include "Application.h"
#include "Assets/Configurations/GameConfigurationAssetSerializer.h"
#include "EngineDefine.h"
#include "GameSystem/Game.h"
#include "GameSystem/GameConfiguration.h"
#include "IO/Packaging/AssetPackReader.h"

#include "BootstrapScene.h"
#include "Platform/Platform.h"
#include "Loggers/Logger.h"
#include "Loggers/ConsoleLogSink.h"

using namespace DreamEngine::Core;
using namespace DreamEngine::Core::GameSystem;
using namespace DreamEngine::Core::IO::Packaging;
using namespace DreamEngine::Core::Assets::Configurations;
using namespace DreamEngine::Games::GameLauncher;

namespace
{

bool LoadGameConfiguration(const std::filesystem::path& packagePath, GameConfiguration& configuration)
{
    AssetPackReader reader;

    if (!reader.Open(packagePath))
    {
        std::cerr << "Could not open game package: " << packagePath << std::endl;

        return false;
    }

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

    reader.Close();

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

        GameConfiguration configuration;

        if (!LoadGameConfiguration(packagePath, configuration))
            return EXIT_FAILURE;

        auto& options = configuration.applicationOptions;
        auto& scriptEngineOptions = options.scriptEngineOptions;
        scriptEngineOptions.runtimePath = executableDirectory / "Runtime" / "DotNet";
        scriptEngineOptions.managedDirectory = executableDirectory / "Managed";
        scriptEngineOptions.initialAssemblyPath = executableDirectory / configuration.scriptAssembly;

        const auto& window = options.windowConfiguration;

        BootstrapScene bootstrapScene(configuration.startupSceneId);

        std::map<std::string, Scene*> scenes;

        scenes.emplace(configuration.startupSceneId, &bootstrapScene);

        Game game(window.width, window.height, executableDirectory.string(), scenes);

        // Temporarily disabled until M2.6.
        //game.hasScriptEngine = false;

        if (!game.SetStartupScene(configuration.startupSceneId))
            return EXIT_FAILURE;

        return Application::Instance().Run(&game, options) 
            ? EXIT_SUCCESS 
            : EXIT_FAILURE;
    }
    catch (const std::exception& exception)
    {
        std::cerr << exception.what() << std::endl;

        return EXIT_FAILURE;
    }
}