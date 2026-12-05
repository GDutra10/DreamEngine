#ifndef CORE_ASSETS_PREFABS_PREFAB_ASSET_SERIALIZER_H_
#define CORE_ASSETS_PREFABS_PREFAB_ASSET_SERIALIZER_H_

#include <cstdint>
#include <span>
#include <vector>

#include "../../CoreExport.h"
#include "PrefabAssetData.h"

namespace DreamEngine::Core::Assets::Prefabs
{

class CORE_API PrefabAssetSerializer final
{
   public:
    static bool Serialize(PrefabAssetData& asset, std::vector<uint8_t>& payload);

    static bool Deserialize(std::span<const uint8_t> payload, uint32_t version, PrefabAssetData& asset);
};

}  // namespace DreamEngine::Core::Assets::Prefabs
#endif