#include "AudioAssetSerializer.h"

#include <utility>

#include "../../IO/BinaryWriter.h"
#include "../../IO/BinaryReader.h"
#include "../../EngineDefine.h"

using namespace DreamEngine::Core::IO;
using namespace DreamEngine::Core::Assets::Audio;

bool AudioAssetSerializer::Serialize(const AudioAssetData& asset, std::vector<uint8_t>& payload)
{
    if (asset.name.size() > DEPK_AUDIO_MAX_NAME_LENGTH)
        return false;

    if (asset.data.empty())
        return false;

    BinaryWriter writer;

    if (!writer.OpenMemory())
        return false;

    if (!writer.WriteString(asset.name) || !writer.WriteUInt64(static_cast<uint64_t>(asset.data.size())) || !writer.WriteBytes(asset.data))
        return false;

    return writer.TakeBuffer(payload);
}

bool AudioAssetSerializer::Deserialize(std::span<const uint8_t> payload, uint32_t version, AudioAssetData& asset)
{
    if (version != DEPK_AUDIO_ASSET_VERSION)
        return false;

    BinaryReader reader;

    if (!reader.OpenMemory(payload))
        return false;

    AudioAssetData result;
    uint64_t dataSize = 0;

    if (!reader.ReadString(result.name, DEPK_AUDIO_MAX_NAME_LENGTH) || !reader.ReadUInt64(dataSize))
        return false;

    if (dataSize == 0)
        return false;

    uint64_t position = 0;

    if (!reader.GetPosition(position))
        return false;

    const uint64_t payloadSize = reader.GetSize();

    if (position > payloadSize)
        return false;

    if (dataSize != payloadSize - position)
        return false;

    if (dataSize > result.data.max_size())
        return false;

    result.data.resize(static_cast<std::size_t>(dataSize));

    if (!reader.ReadBytes(result.data))
        return false;

    if (!reader.Close())
        return false;

    asset = std::move(result);

    return true;
}
