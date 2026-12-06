#ifndef EDITOR_MODELS_GAME_EXPORT_CONFIGURATION_H_
#define EDITOR_MODELS_GAME_EXPORT_CONFIGURATION_H_

#include <filesystem>

#include "GameSystem/GameConfiguration.h"

namespace DreamEngine::Editor::Models
{

struct GameExportConfiguration
{
    Core::GameSystem::GameConfiguration gameConfiguration;

    std::filesystem::path outputDirectory;
};

}  // namespace DreamEngine::Editor::Models
#endif