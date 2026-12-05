#ifndef CORE_RENDER_PRIMITIVE_TOPOLOGY_H_
#define CORE_RENDER_PRIMITIVE_TOPOLOGY_H_

#include "CoreExport.h"

namespace DreamEngine::Core::Render
{

enum class CORE_API PrimitiveTopology : uint32_t
{
    Triangles = 0,
    Lines = 1
};
}  // namespace DreamEngine::Core::Render
#endif