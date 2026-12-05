#ifndef CORE_ASSETS_SHADERS_SHADER_ASSET_SERIALIZER_H_
#define CORE_ASSETS_SHADERS_SHADER_ASSET_SERIALIZER_H_

#include <cstdint>
#include <span>
#include <vector>

#include "../../CoreExport.h"
#include "ShaderAssetData.h"

namespace DreamEngine::Core::Assets::Shaders
{

class CORE_API ShaderAssetSerializer final
{
   public:
    static bool Serialize(const ShaderAssetData& asset, std::vector<uint8_t>& payload);
    static bool Deserialize(std::span<const uint8_t> payload, uint32_t version, ShaderAssetData& asset);

   private:
    static bool Validate(const ShaderAssetData& asset);
};
}  // namespace DreamEngine::Core::Assets::Shaders

#endif