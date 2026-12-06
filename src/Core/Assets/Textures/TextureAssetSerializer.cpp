#include "TextureAssetSerializer.h"

#include <utility>

#include "../../IO/BinaryReader.h"
#include "../../IO/BinaryWriter.h"
#include "../../EngineDefine.h"

using namespace DreamEngine::Core::IO;
using namespace DreamEngine::Core::Render;
using namespace DreamEngine::Core::Assets::Textures;

bool TextureAssetSerializer::IsValidTextureType(uint32_t type)
{
    switch (type)
    {
        case TextureType::Diffuse:
        case TextureType::Specular:
        case TextureType::Normal:
        case TextureType::Height:
            return true;

        default:
            return false;
    }
}

bool TextureAssetSerializer::Validate(const TextureAssetData& asset)
{
    if (asset.name.size() > DEPK_TEXTURE_MAX_NAME_LENGTH)
        return false;

    if (!IsValidTextureType(static_cast<uint32_t>(asset.type)))
    {
        return false;
    }

    if (asset.data.empty())
        return false;

    return true;
}

bool TextureAssetSerializer::Serialize(const TextureAssetData& asset, std::vector<uint8_t>& payload)
{
    if (!Validate(asset))
        return false;

    BinaryWriter writer;

    if (!writer.OpenMemory())
        return false;

    if (!writer.WriteString(asset.name) || !writer.WriteUInt32(static_cast<uint32_t>(asset.type)) || !writer.WriteUInt64(static_cast<uint64_t>(asset.data.size())) ||
        !writer.WriteBytes(asset.data))
    {
        return false;
    }

    return writer.TakeBuffer(payload);
}

bool TextureAssetSerializer::Deserialize(std::span<const uint8_t> payload, uint32_t version, TextureAssetData& asset)
{
    if (version != DEPK_TEXTURE_ASSET_VERSION)
        return false;

    BinaryReader reader;

    if (!reader.OpenMemory(payload))
        return false;

    TextureAssetData result;

    uint32_t textureType = 0;
    uint64_t dataSize = 0;

    if (!reader.ReadString(result.name, DEPK_TEXTURE_MAX_NAME_LENGTH) || !reader.ReadUInt32(textureType) || !reader.ReadUInt64(dataSize))
    {
        return false;
    }

    if (!IsValidTextureType(textureType))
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

    result.type = static_cast<TextureType>(textureType);

    result.data.resize(static_cast<std::size_t>(dataSize));

    if (!reader.ReadBytes(result.data))
        return false;

    if (!reader.Close())
        return false;

    asset = std::move(result);

    return true;
}

