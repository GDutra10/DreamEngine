#ifndef CORE_ASSETS_SCENES_SCENE_ASSET_SERIALIZER_H_
#define CORE_ASSETS_SCENES_SCENE_ASSET_SERIALIZER_H_

#include <cstdint>
#include <span>
#include <vector>

#include "../../CoreExport.h"
#include "SceneAssetData.h"

namespace DreamEngine::Core::Assets::Scenes
{

class CORE_API SceneAssetSerializer final
{
   public:
    static bool Serialize(SceneAssetData& asset, std::vector<uint8_t>& payload);

    static bool Deserialize(std::span<const uint8_t> payload, uint32_t version, SceneAssetData& asset);
};

}  // namespace DreamEngine::Core::Assets::Scenes
#endif