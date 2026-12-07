#ifndef GAMES_GAME_LAUNCHER_RUNTIME_SCENE_H_
#define GAMES_GAME_LAUNCHER_RUNTIME_SCENE_H_

#include <string>

#include "AssetManagement/RuntimeAssetLoader.h"
#include "GameSystem/Scene.h"

namespace DreamEngine::Games::GameLauncher
{

using namespace DreamEngine::Core::AssetManagement;
using namespace DreamEngine::Core::GameSystem;

class RuntimeScene final : public Scene
{
   public:
    RuntimeScene(const std::string& sceneId, RuntimeAssetLoader& assetLoader);

    void Initialize() override;

   private:
    void RegisterScripts();

   private:
    std::string m_sceneId;
    RuntimeAssetLoader& m_assetLoader;
};

}  // namespace DreamEngine::Games::GameLauncher
#endif