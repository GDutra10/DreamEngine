#ifndef CORE_ASSETS_PREFABS_PREFAB_ASSET_DATA_H_
#define CORE_ASSETS_PREFABS_PREFAB_ASSET_DATA_H_

#include <string>

#include "../../GameSystem/Definitions/PrefabEntityDefinition.h"

namespace DreamEngine::Core::Assets::Prefabs
{

struct PrefabAssetData
{
    std::string name;

    GameSystem::Definitions::PrefabEntityDefinition root{};
};

}  // namespace DreamEngine::Core::Assets::Prefabs
#endif