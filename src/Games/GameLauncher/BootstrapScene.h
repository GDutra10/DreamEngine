#ifndef GAMES_GAME_LAUNCHER_BOOTSTRAP_SCENE_H_
#define GAMES_GAME_LAUNCHER_BOOTSTRAP_SCENE_H_

#include "GameSystem/Scene.h"

namespace DreamEngine::Games::GameLauncher
{

class BootstrapScene final : public Core::GameSystem::Scene
{
   public:
    explicit BootstrapScene(const std::string& name);

    void Initialize() override;
};

}  // namespace DreamEngine::Games::GameLauncher
#endif