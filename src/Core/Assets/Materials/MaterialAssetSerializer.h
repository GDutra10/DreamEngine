#ifndef CORE_ASSETS_MATERIALS_MATERIAL_ASSET_SERIALIZER_H_
#define CORE_ASSETS_MATERIALS_MATERIAL_ASSET_SERIALIZER_H_

#include <cstdint>
#include <span>
#include <vector>

#include "../../CoreExport.h"
#include "MaterialAssetData.h"

namespace DreamEngine::Core::Assets::Materials
{

class CORE_API MaterialAssetSerializer final
{
   public:
    static bool Serialize(const MaterialAssetData& asset, std::vector<uint8_t>& payload);
    static bool Deserialize(std::span<const uint8_t> payload, uint32_t version, MaterialAssetData& asset);

   private:
    static bool Validate(const MaterialAssetData& asset);
};

}  // namespace DreamEngine::Core::Assets::Materials
#endif