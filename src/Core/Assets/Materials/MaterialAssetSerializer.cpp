#include "MaterialAssetSerializer.h"

#include <cmath>
#include <utility>

#include "../../IO/BinaryReader.h"
#include "../../IO/BinaryWriter.h"
#include "../../EngineDefine.h"

using namespace DreamEngine::Core::IO;
using namespace DreamEngine::Core::Assets::Materials;

bool MaterialAssetSerializer::Validate(const MaterialAssetData& asset)
{
    if (asset.name.size() > DEPK_MATERIAL_MAX_NAME_LENGTH)
        return false;

    if (asset.shaderId.empty() || asset.shaderId.size() > DEPK_MAX_RESOURCE_ID_LENGTH)
    {
        return false;
    }

    if (!std::isfinite(asset.ambient.x) || !std::isfinite(asset.ambient.y) || !std::isfinite(asset.ambient.z))
    {
        return false;
    }

    if (!std::isfinite(asset.diffuse.x) || !std::isfinite(asset.diffuse.y) || !std::isfinite(asset.diffuse.z))
    {
        return false;
    }

    if (!std::isfinite(asset.specular.x) || !std::isfinite(asset.specular.y) || !std::isfinite(asset.specular.z))
    {
        return false;
    }

    if (!std::isfinite(asset.shininess))
        return false;

    return true;
}

bool MaterialAssetSerializer::Serialize(const MaterialAssetData& asset, std::vector<uint8_t>& payload)
{
    if (!Validate(asset))
        return false;

    BinaryWriter writer;

    if (!writer.OpenMemory())
        return false;

    if (!writer.WriteString(asset.name) || 
        !writer.WriteString(asset.shaderId) ||

        !writer.WriteFloat(asset.ambient.x) || 
        !writer.WriteFloat(asset.ambient.y) || 
        !writer.WriteFloat(asset.ambient.z) ||

        !writer.WriteFloat(asset.diffuse.x) || 
        !writer.WriteFloat(asset.diffuse.y) || 
        !writer.WriteFloat(asset.diffuse.z) ||

        !writer.WriteFloat(asset.specular.x) || 
        !writer.WriteFloat(asset.specular.y) || 
        !writer.WriteFloat(asset.specular.z) ||

        !writer.WriteFloat(asset.shininess))
    {
        return false;
    }

    return writer.TakeBuffer(payload);
}

bool MaterialAssetSerializer::Deserialize(std::span<const uint8_t> payload, uint32_t version, MaterialAssetData& asset)
{
    if (version != DEPK_MATERIAL_ASSET_VERSION)
        return false;

    BinaryReader reader;

    if (!reader.OpenMemory(payload))
        return false;

    MaterialAssetData result;

    if (!reader.ReadString(result.name, DEPK_MATERIAL_MAX_NAME_LENGTH) ||

        !reader.ReadString(result.shaderId, DEPK_MAX_RESOURCE_ID_LENGTH) ||

        !reader.ReadFloat(result.ambient.x) || !reader.ReadFloat(result.ambient.y) || !reader.ReadFloat(result.ambient.z) ||

        !reader.ReadFloat(result.diffuse.x) || !reader.ReadFloat(result.diffuse.y) || !reader.ReadFloat(result.diffuse.z) ||

        !reader.ReadFloat(result.specular.x) || !reader.ReadFloat(result.specular.y) || !reader.ReadFloat(result.specular.z) ||

        !reader.ReadFloat(result.shininess))
    {
        return false;
    }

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
