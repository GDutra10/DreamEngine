#ifndef CORE_ASSETS_FONTS_FONT_ASSET_DATA_H_
#define CORE_ASSETS_FONTS_FONT_ASSET_DATA_H_

#include <cstdint>
#include <string>
#include <vector>

namespace DreamEngine::Core::Assets::Fonts
{

struct FontAssetData
{
    std::string name;
    std::vector<uint8_t> data;
};

}  // namespace DreamEngine::Core::Assets::Fonts
#endif