#include "PrefabAssetSerializer.h"

#include <utility>
#include <nlohmann/json.hpp>

#include "../../IO/BinaryReader.h"
#include "../../IO/BinaryWriter.h"
#include "../../Serializers/PrefabEntityDefinitionSerializer.h"
#include "../../EngineDefine.h"

using namespace DreamEngine::Core::IO;
using namespace DreamEngine::Core::Serializers;
using namespace DreamEngine::Core::Assets::Prefabs;

bool PrefabAssetSerializer::Serialize(PrefabAssetData& asset, std::vector<uint8_t>& payload)
{
    if (asset.name.size() > DEPK_PREFAB_MAX_NAME_LENGTH)
        return false;

    std::string content;

    try
    {
        content = PrefabEntityDefinitionSerializer::Serialize(asset.root).dump();
    }
    catch (const nlohmann::json::exception&)
    {
        return false;
    }

    if (content.empty() || content.size() > DEPK_PREFAB_MAX_CONTENT_LENGTH)
    {
        return false;
    }

    BinaryWriter writer;

    if (!writer.OpenMemory())
        return false;

    if (!writer.WriteString(asset.name) || !writer.WriteString(content))
    {
        return false;
    }

    return writer.TakeBuffer(payload);
}

bool PrefabAssetSerializer::Deserialize(std::span<const uint8_t> payload, uint32_t version, PrefabAssetData& asset)
{
    if (version != DEPK_PREFAB_ASSET_VERSION)
        return false;

    BinaryReader reader;

    if (!reader.OpenMemory(payload))
        return false;

    PrefabAssetData result;
    std::string content;

    if (!reader.ReadString(result.name, DEPK_PREFAB_MAX_NAME_LENGTH) || !reader.ReadString(content, DEPK_PREFAB_MAX_CONTENT_LENGTH))
    {
        return false;
    }

    if (content.empty())
        return false;

    uint64_t position = 0;

    if (!reader.GetPosition(position))
        return false;

    if (position != reader.GetSize())
        return false;

    try
    {
        const auto jsonPrefab = nlohmann::json::parse(content);

        if (!jsonPrefab.is_object())
            return false;

        result.root = PrefabEntityDefinitionSerializer::Deserialize(jsonPrefab);
    }
    catch (const nlohmann::json::exception&)
    {
        return false;
    }

    if (!reader.Close())
        return false;

    asset = std::move(result);

    return true;
}
