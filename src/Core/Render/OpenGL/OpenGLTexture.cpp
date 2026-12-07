#include "OpenGLTexture.h"

#include <glad/glad.h>

using namespace DreamEngine::Core::Render::OpenGL;

OpenGLTexture::~OpenGLTexture()
{
    if (id != 0)
        glDeleteTextures(1, &id);
}