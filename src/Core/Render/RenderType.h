#ifndef CORE_RENDER_RENDER_TYPE_H_
#define CORE_RENDER_RENDER_TYPE_H_

namespace DreamEngine::Core::Render
{

enum CORE_API RenderType : std::uint32_t
{
    none = 0,
    openGL = 1,
    vulkan = 2
};
}  // namespace DreamEngine::Core::Render
#endif