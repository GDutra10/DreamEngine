#include "ShaderAssetSerializer.h"

#include <utility>

#include "../../IO/BinaryWriter.h"
#include "../../IO/BinaryReader.h"
#include "../../EngineDefine.h"

using namespace DreamEngine::Core::IO;
using namespace DreamEngine::Core::Assets::Shaders;

bool ShaderAssetSerializer::Validate(const ShaderAssetData& asset)
{
    if (asset.name.size() > DEPK_SHADER_MAX_NAME_LENGTH)
        return false;

    if (asset.vertexSource.empty() || asset.fragmentSource.empty())
        return false;

    if (asset.vertexSource.size() > DEPK_SHADER_MAX_SOURCE_LENGTH ||
        asset.fragmentSource.size() > DEPK_SHADER_MAX_SOURCE_LENGTH)
        return false;

    if (asset.vertexSource.find('\0') != std::string::npos ||
        asset.fragmentSource.find('\0') != std::string::npos)
        return false;

    return true;
}

bool ShaderAssetSerializer::Serialize(const ShaderAssetData& asset, std::vector<uint8_t>& payload)
{
    if (!Validate(asset))
        return false;

    BinaryWriter writer;

    if (!writer.OpenMemory())
        return false;

    if (!writer.WriteString(asset.name) ||
        !writer.WriteString(asset.vertexSource) ||
        !writer.WriteString(asset.fragmentSource))
        return false;

    return writer.TakeBuffer(payload);
}

bool ShaderAssetSerializer::Deserialize(std::span<const uint8_t> payload, uint32_t version, ShaderAssetData& asset)
{
    if (version != DEPK_SHADER_ASSET_VERSION)
        return false;

    BinaryReader reader;

    if (!reader.OpenMemory(payload))
        return false;

    ShaderAssetData result;

    if (!reader.ReadString(result.name, DEPK_SHADER_MAX_NAME_LENGTH) ||
        !reader.ReadString(result.vertexSource, DEPK_SHADER_MAX_SOURCE_LENGTH) ||
        !reader.ReadString(result.fragmentSource, DEPK_SHADER_MAX_SOURCE_LENGTH))
        return false;

    if (!Validate(result))
        return false;

    uint64_t position = 0;

    if (!reader.GetPosition(position))
        return false;

    if (position != reader.GetSize())
        return false;

    if (!reader.Close())
        return false;

    asset = std::move(result);

    return true;
}
