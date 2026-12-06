#ifndef CORE_ASSETS_AUDIO_AUDIO_ASSET_SERIALIZER_H_
#define CORE_ASSETS_AUDIO_AUDIO_ASSET_SERIALIZER_H_

#include <span>

#include "../../CoreExport.h"
#include "AudioAssetData.h"



namespace DreamEngine::Core::Assets::Audio
{

class CORE_API AudioAssetSerializer final
{
   public:
    static bool Serialize(const AudioAssetData& asset, std::vector<uint8_t>& payload);
    static bool Deserialize(std::span<const uint8_t> payload, uint32_t version, AudioAssetData& asset);
};

}  // namespace DreamEngine::Core::Assets::Audio
#endif