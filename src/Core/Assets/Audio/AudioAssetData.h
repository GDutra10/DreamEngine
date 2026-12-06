#ifndef CORE_ASSETS_AUDIO_AUDIO_ASSET_DATA_H_
#define CORE_ASSETS_AUDIO_AUDIO_ASSET_DATA_H_

#include <cstdint>
#include <string>
#include <vector>

namespace DreamEngine::Core::Assets::Audio
{

struct AudioAssetData
{
    std::string name;
    std::vector<uint8_t> data;
};

}  // namespace DreamEngine::Core::Assets::Audio
#endif