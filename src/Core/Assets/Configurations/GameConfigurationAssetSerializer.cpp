#include "GameConfigurationAssetSerializer.h"

#include "../../EngineDefine.h"
#include "../../IO/BinaryReader.h"
#include "../../IO/BinaryWriter.h"

#include <filesystem>
#include <utility>

using namespace DreamEngine::Core;
using namespace DreamEngine::Core::IO;
using namespace DreamEngine::Core::Render;
using namespace DreamEngine::Core::Assets::Configurations;

bool GameConfigurationAssetSerializer::Serialize(const GameConfiguration& configuration, std::vector<uint8_t>& payload)
{
    if (!Validate(configuration))
        return false;

    BinaryWriter writer;

    if (!writer.OpenMemory())
        return false;

    const auto& options = configuration.applicationOptions;
    const auto& window = options.windowConfiguration;

    if (!writer.WriteString(configuration.name) || !writer.WriteString(configuration.version) || !writer.WriteString(configuration.startupSceneId) ||
        !writer.WriteString(configuration.scriptAssembly) || !writer.WriteUInt32(static_cast<uint32_t>(options.renderType)) || !writer.WriteInt32(window.width) ||
        !writer.WriteInt32(window.height) || !writer.WriteString(window.title) || !writer.WriteUInt32(static_cast<uint32_t>(window.mode)))
    {
        return false;
    }

    return writer.TakeBuffer(payload);
}

bool GameConfigurationAssetSerializer::Deserialize(std::span<const uint8_t> payload, uint32_t version, GameConfiguration& configuration)
{
    if (version != DEPK_GAME_CONFIGURATION_ASSET_VERSION)
        return false;

    BinaryReader reader;

    if (!reader.OpenMemory(payload))
        return false;

    GameConfiguration result;

    auto& options = result.applicationOptions;
    auto& window = options.windowConfiguration;

    uint32_t renderType = 0;
    uint32_t windowMode = 0;

    int32_t width = 0;
    int32_t height = 0;

    if (!reader.ReadString(result.name, DEPK_GAME_CONFIGURATION_MAX_NAME_LENGTH) || !reader.ReadString(result.version, DEPK_GAME_CONFIGURATION_MAX_VERSION_LENGTH) ||
        !reader.ReadString(result.startupSceneId, DEPK_MAX_RESOURCE_ID_LENGTH) || !reader.ReadString(result.scriptAssembly, DEPK_GAME_CONFIGURATION_MAX_PATH_LENGTH) ||
        !reader.ReadUInt32(renderType) || !reader.ReadInt32(width) || !reader.ReadInt32(height) || !reader.ReadString(window.title, DEPK_GAME_CONFIGURATION_MAX_TITLE_LENGTH) ||
        !reader.ReadUInt32(windowMode))
    {
        return false;
    }

    options.renderType = static_cast<RenderType>(renderType);

    window.width = width;
    window.height = height;
    window.mode = static_cast<WindowMode>(windowMode);

    uint64_t position = 0;

    if (!reader.GetPosition(position) || position != reader.GetSize())
    {
        return false;
    }

    if (!Validate(result))
        return false;

    configuration = std::move(result);

    return true;
}

bool GameConfigurationAssetSerializer::Validate(const GameConfiguration& configuration)
{
    const auto& options = configuration.applicationOptions;
    const auto& window = options.windowConfiguration;

    const auto isValidString = [](const std::string& value, size_t maxLength)
    {
        return !value.empty() && value.size() <= maxLength && value.find('\0') == std::string::npos;
    };

    if (!isValidString(configuration.name, DEPK_GAME_CONFIGURATION_MAX_NAME_LENGTH) || !isValidString(configuration.version, DEPK_GAME_CONFIGURATION_MAX_VERSION_LENGTH) ||
        !isValidString(configuration.startupSceneId, DEPK_MAX_RESOURCE_ID_LENGTH) || !isValidString(configuration.scriptAssembly, DEPK_GAME_CONFIGURATION_MAX_PATH_LENGTH) ||
        !isValidString(window.title, DEPK_GAME_CONFIGURATION_MAX_TITLE_LENGTH))
    {
        return false;
    }

    if (window.width <= 0 || window.height <= 0)
        return false;

    if (options.renderType != RenderType::openGL)
        return false;

    switch (window.mode)
    {
        case WindowMode::Windowed:
        case WindowMode::Borderless:
        case WindowMode::Fullscreen:
            break;

        default:
            return false;
    }

    const std::filesystem::path assemblyPath(configuration.scriptAssembly);

    if (assemblyPath.has_root_path() || assemblyPath.extension() != ".dll")
    {
        return false;
    }

    for (const auto& part : assemblyPath)
    {
        if (part == "..")
            return false;
    }

    return true;
}
