#ifndef CORE_RESOURCES_TEXTURE_LOADER_H_
#define CORE_RESOURCES_TEXTURE_LOADER_H_

#include <cstdint>
#include <filesystem>
#include <span>

#include "../CoreExport.h"
#include "../Render/Texture.h"

namespace DreamEngine::Core::Resources
{

using namespace DreamEngine::Core::Render;

class CORE_API TextureLoader final
{
   public:
    static Texture* Load(const std::filesystem::path& path, bool flipVertically);

    static Texture* Load(std::span<const uint8_t> data, bool flipVertically);
};

}  // namespace DreamEngine::Core::Resources
#endif