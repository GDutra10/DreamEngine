#ifndef CORE_ASSETS_SCENES_SCENE_ASSET_DATA_H_
#define CORE_ASSETS_SCENES_SCENE_ASSET_DATA_H_

#include <string>

#include "../../GameSystem/Definitions/SceneDefinition.h"

namespace DreamEngine::Core::Assets::Scenes
{

struct SceneAssetData
{
    std::string name;

    GameSystem::Definitions::SceneDefinition definition{};
};

}  // namespace DreamEngine::Core::Assets::Scenes
#endif