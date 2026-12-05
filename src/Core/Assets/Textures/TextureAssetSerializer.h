#ifndef CORE_ASSETS_TEXTURES_TEXTURE_ASSET_SERIALIZER_H_
#define CORE_ASSETS_TEXTURES_TEXTURE_ASSET_SERIALIZER_H_

#include <span>

#include "../../CoreExport.h"
#include "TextureAssetData.h"

namespace DreamEngine::Core::Assets::Textures
{

class CORE_API TextureAssetSerializer final
{
   public:
    static bool Serialize(const TextureAssetData& asset, std::vector<uint8_t>& payload);
    static bool Deserialize(std::span<const uint8_t> payload, uint32_t version, TextureAssetData& asset);

   private:
    static bool Validate(const TextureAssetData& asset);
    static bool IsValidTextureType(uint32_t type);
};
}  // namespace DreamEngine::Core::Assets::Textures
#endif