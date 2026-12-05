#ifndef CORE_ASSETS_MESHES_MESH_ASSET_DATA_H_
#define CORE_ASSETS_MESHES_MESH_ASSET_DATA_H_

#include <cstdint>
#include <string>
#include <vector>

#include "../../Render/PrimitiveTopology.h"
#include "../../Render/Vertex.h"

namespace DreamEngine::Core::Assets::Meshes
{

struct MeshAssetData
{
    std::string name;

    Render::PrimitiveTopology topology = Render::PrimitiveTopology::Triangles;

    std::vector<Render::Vertex> vertices;
    std::vector<uint32_t> indices;
    std::vector<std::string> textureIds;
};

}  // namespace DreamEngine::Core::Assets::Meshes
#endif