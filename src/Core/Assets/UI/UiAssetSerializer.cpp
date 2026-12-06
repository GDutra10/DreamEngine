#include "UiAssetSerializer.h"

#include <utility>

#include "../../IO/BinaryWriter.h"
#include "../../IO/BinaryReader.h"
#include "../../EngineDefine.h"

using namespace DreamEngine::Core::IO;
using namespace DreamEngine::Core::Assets::UI;

bool UiAssetSerializer::Serialize(const UiAssetData& asset, std::vector<uint8_t>& payload)
{
    if (asset.name.size() > DEPK_UI_MAX_NAME_LENGTH)
        return false;

    if (asset.content.empty() || asset.content.size() > DEPK_UI_MAX_CONTENT_LENGTH)
    {
        return false;
    }

    BinaryWriter writer;

    if (!writer.OpenMemory())
        return false;

    if (!writer.WriteString(asset.name) || !writer.WriteString(asset.content))
    {
        return false;
    }

    return writer.TakeBuffer(payload);
}

bool UiAssetSerializer::Deserialize(std::span<const uint8_t> payload, uint32_t version, UiAssetData& asset)
{
    if (version != DEPK_UI_ASSET_VERSION)
        return false;

    BinaryReader reader;

    if (!reader.OpenMemory(payload))
        return false;

    UiAssetData result;

    if (!reader.ReadString(result.name, DEPK_UI_MAX_NAME_LENGTH) || !reader.ReadString(result.content, DEPK_UI_MAX_CONTENT_LENGTH))
    {
        return false;
    }

    if (result.content.empty())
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
