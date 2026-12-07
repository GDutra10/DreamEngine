#ifndef CORE_RENDER_OPEN_GL_OPEN_GL_TEXTURE_H_
#define CORE_RENDER_OPEN_GL_OPEN_GL_TEXTURE_H_

#include "../Texture.h"

namespace DreamEngine::Core::Render::OpenGL
{

class OpenGLTexture final : public Texture
{
   public:
    OpenGLTexture() = default;
    ~OpenGLTexture() override;

    OpenGLTexture(const OpenGLTexture&) = delete;
    OpenGLTexture& operator=(const OpenGLTexture&) = delete;
};

}  // namespace DreamEngine::Core::Render::OpenGL
#endif