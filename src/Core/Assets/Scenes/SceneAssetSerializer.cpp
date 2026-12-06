#include "SceneAssetSerializer.h"

#include <nlohmann/json.hpp>
#include <utility>

#include "../../IO/BinaryReader.h"
#include "../../IO/BinaryWriter.h"
#include "../../Serializers/SceneDefinitionSerializer.h"
#include "../../EngineDefine.h"

using namespace DreamEngine::Core::IO;
using namespace DreamEngine::Core::Serializers;
using namespace DreamEngine::Core::Assets::Scenes;

bool SceneAssetSerializer::Serialize(SceneAssetData& asset, std::vector<uint8_t>& payload)
{
    if (asset.name.size() > DEPK_SCENE_MAX_NAME_LENGTH)
        return false;

    std::string content;

    try
    {
        content = SceneDefinitionSerializer::Serialize(asset.definition).dump();
    }
    catch (const nlohmann::json::exception&)
    {
        return false;
    }

    if (content.empty() || content.size() > DEPK_SCENE_MAX_CONTENT_LENGTH)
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

bool SceneAssetSerializer::Deserialize(std::span<const uint8_t> payload, uint32_t version, SceneAssetData& asset)
{
    if (version != DEPK_SCENE_ASSET_VERSION)
        return false;

    BinaryReader reader;

    if (!reader.OpenMemory(payload))
        return false;

    SceneAssetData result;
    std::string content;

    if (!reader.ReadString(result.name, DEPK_SCENE_MAX_NAME_LENGTH) || !reader.ReadString(content, DEPK_SCENE_MAX_CONTENT_LENGTH))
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
        const auto jsonScene = nlohmann::json::parse(content);

        if (!jsonScene.is_object())
            return false;

        result.definition = SceneDefinitionSerializer::Deserialize(jsonScene);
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