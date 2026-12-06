#ifndef CORE_RENDER_MESH_GEOMETRY_H_
#define CORE_RENDER_MESH_GEOMETRY_H_

#include <cstdint>
#include <vector>

#include "Vertex.h"

namespace DreamEngine::Core::Render
{

struct MeshGeometry
{
    std::vector<Vertex> vertices;
    std::vector<uint32_t> indices;
};

}  // namespace DreamEngine::Core::Render
#endif