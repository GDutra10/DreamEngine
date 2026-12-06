#ifndef CORE_RENDER_TEXTURE_TYPE_H_
#define CORE_RENDER_TEXTURE_TYPE_H_

#include "CoreExport.h"

#include <cstdint>

namespace DreamEngine::Core::Render
{

enum CORE_API TextureType : uint32_t
{
   Diffuse = 0,
   Specular = 1,
   Normal = 2,
   Height = 3
};
}  // namespace DreamEngine::Core::Render
#endif