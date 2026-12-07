#ifndef CORE_RENDER_TEXTURE_H_
#define CORE_RENDER_TEXTURE_H_

#include <string>

#include "../CoreExport.h"
#include "../Resources/Resource.h"
#include "TextureType.h"

namespace DreamEngine::Core::Render
{

using namespace DreamEngine::Core::Resources;

class CORE_API Texture : public Resource
{
   public:
    unsigned int id = 0;
    TextureType type = TextureType::Diffuse;
    std::string path;

    Texture() = default;
    virtual ~Texture() = default;
};

}  // namespace DreamEngine::Core::Render
#endif