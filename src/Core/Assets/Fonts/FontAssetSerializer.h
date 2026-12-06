#ifndef CORE_ASSETS_FONTS_FONT_ASSET_SERIALIZER_H_
#define CORE_ASSETS_FONTS_FONT_ASSET_SERIALIZER_H_

#include <cstdint>
#include <span>
#include <vector>

#include "../../CoreExport.h"
#include "FontAssetData.h"

#define DEPK_FONT_ASSET_VERSION 1u
#define DEPK_FONT_MAX_NAME_LENGTH 4096u

namespace DreamEngine::Core::Assets::Fonts
{

class CORE_API FontAssetSerializer final
{
   public:
    static bool Serialize(const FontAssetData& asset, std::vector<uint8_t>& payload);

    static bool Deserialize(std::span<const uint8_t> payload, uint32_t version, FontAssetData& asset);
};

}  // namespace DreamEngine::Core::Assets::Fonts
#endif