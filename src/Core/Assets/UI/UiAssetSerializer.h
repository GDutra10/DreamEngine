#ifndef CORE_ASSETS_UI_UI_ASSET_SERIALIZER_H_
#define CORE_ASSETS_UI_UI_ASSET_SERIALIZER_H_

#include <cstdint>
#include <span>
#include <vector>

#include "../../CoreExport.h"
#include "UiAssetData.h"

namespace DreamEngine::Core::Assets::UI
{

class CORE_API UiAssetSerializer final
{
   public:
    static bool Serialize(const UiAssetData& asset, std::vector<uint8_t>& payload);
    static bool Deserialize(std::span<const uint8_t> payload, uint32_t version, UiAssetData& asset);
};

}  // namespace DreamEngine::Core::Assets::UI
#endif