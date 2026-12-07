#include "TextureLoader.h"

#include <format>
#include <limits>
#include <memory>
#include <vector>

#include "../Application.h"
#include "../IO/BinaryReader.h"
#include "../Loggers/Logger.h"
#include "../Render/RenderAPI.h"
#include "../Vendors/stb_image.h"

using namespace DreamEngine::Core;
using namespace DreamEngine::Core::IO;
using namespace DreamEngine::Core::Loggers;
using namespace DreamEngine::Core::Render;
using namespace DreamEngine::Core::Resources;

Texture* TextureLoader::Load(const std::filesystem::path& path, bool flipVertically)
{
    BinaryReader reader;

    if (!reader.Open(path))
    {
        Logger::LogError<TextureLoader>(std::format("Could not open texture file: {}", path.string()));

        return nullptr;
    }

    const uint64_t size = reader.GetSize();

    if (size == 0 || size > std::numeric_limits<int>::max())
    {
        Logger::LogError<TextureLoader>(std::format("Invalid texture file size: {}", path.string()));

        return nullptr;
    }

    std::vector<uint8_t> data(static_cast<std::size_t>(size));

    if (!reader.ReadBytes(data))
    {
        Logger::LogError<TextureLoader>(std::format("Could not read texture file: {}", path.string()));

        return nullptr;
    }

    reader.Close();

    return Load(data, flipVertically);
}

Texture* TextureLoader::Load(std::span<const uint8_t> data, bool flipVertically)
{
    if (data.empty() || data.size() > std::numeric_limits<int>::max())
    {
        Logger::LogError<TextureLoader>("Invalid encoded texture data");

        return nullptr;
    }

    RenderAPI* renderAPI = Application::Instance().GetRenderAPI();

    if (renderAPI == nullptr)
    {
        Logger::LogError<TextureLoader>("RenderAPI is not available");

        return nullptr;
    }

    // Decode image
    stbi_set_flip_vertically_on_load(flipVertically ? 1 : 0);

    int width = 0;
    int height = 0;
    int nrChannels = 0;

    std::unique_ptr<unsigned char, decltype(&stbi_image_free)> decodedData(stbi_load_from_memory(data.data(), static_cast<int>(data.size()), &width, &height, &nrChannels, 0),
                                                                           stbi_image_free);

    if (decodedData == nullptr)
    {
        const char* reason = stbi_failure_reason();

        Logger::LogError<TextureLoader>(std::format("Could not decode texture: {}", reason != nullptr ? reason : "Unknown error"));

        return nullptr;
    }

    // Create GPU resource
    return renderAPI->CreateTexture(decodedData.get(), width, height, nrChannels);
}