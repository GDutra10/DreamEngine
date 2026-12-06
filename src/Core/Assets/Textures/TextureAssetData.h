#ifndef CORE_ASSETS_TEXTURES_TEXTURE_ASSET_DATA_H_
#define CORE_ASSETS_TEXTURES_TEXTURE_ASSET_DATA_H_

#include <cstdint>
#include <string>
#include <vector>

#include "../../Render/TextureType.h"

namespace DreamEngine::Core::Assets::Textures
{

struct TextureAssetData
{
    std::string name;
    Render::TextureType type = Render::TextureType::Diffuse;
    std::vector<uint8_t> data;
};

}  // namespace DreamEngine::Core::Assets::Textures
#endif