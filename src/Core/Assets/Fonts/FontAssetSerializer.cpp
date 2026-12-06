#include "FontAssetSerializer.h"

#include <utility>

#include "../../IO/BinaryReader.h"
#include "../../IO/BinaryWriter.h"

using namespace DreamEngine::Core::IO;
using namespace DreamEngine::Core::Assets::Fonts;

bool FontAssetSerializer::Serialize(const FontAssetData& asset, std::vector<uint8_t>& payload)
{
    if (asset.name.size() > DEPK_FONT_MAX_NAME_LENGTH)
        return false;

    if (asset.data.empty())
        return false;

    BinaryWriter writer;

    if (!writer.OpenMemory())
        return false;

    if (!writer.WriteString(asset.name) || !writer.WriteUInt64(static_cast<uint64_t>(asset.data.size())) || !writer.WriteBytes(asset.data))
    {
        return false;
    }

    return writer.TakeBuffer(payload);
}

bool FontAssetSerializer::Deserialize(std::span<const uint8_t> payload, uint32_t version, FontAssetData& asset)
{
    if (version != DEPK_FONT_ASSET_VERSION)
        return false;

    BinaryReader reader;

    if (!reader.OpenMemory(payload))
        return false;

    FontAssetData result;

    uint64_t dataSize = 0;

    if (!reader.ReadString(result.name, DEPK_FONT_MAX_NAME_LENGTH) || !reader.ReadUInt64(dataSize))
    {
        return false;
    }

    if (dataSize == 0 || dataSize > result.data.max_size())
        return false;

    uint64_t position = 0;

    if (!reader.GetPosition(position))
        return false;

    const uint64_t size = reader.GetSize();

    if (position > size)
        return false;

    if (dataSize != size - position)
        return false;

    result.data.resize(static_cast<size_t>(dataSize));

    if (!reader.ReadBytes(result.data))
        return false;

    if (!reader.Close())
        return false;

    asset = std::move(result);

    return true;
}