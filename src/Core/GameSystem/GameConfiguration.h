#ifndef CORE_GAME_SYSTEM_GAME_CONFIGURATION_H_
#define CORE_GAME_SYSTEM_GAME_CONFIGURATION_H_

#include <string>

#include "../ApplicationOptions.h"

namespace DreamEngine::Core::GameSystem
{

struct GameConfiguration
{
    std::string name;
    std::string version = "1.0.0";
    std::string startupSceneId;
    std::string scriptAssembly;

    ApplicationOptions applicationOptions;
};

}  // namespace DreamEngine::Core::GameSystem
#endif