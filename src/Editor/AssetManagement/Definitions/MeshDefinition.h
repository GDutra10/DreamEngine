#ifndef EDITOR_ASSET_MANAGEMENT_DEFINITIONS_MESH_DEFINITION_H_
#define EDITOR_ASSET_MANAGEMENT_DEFINITIONS_MESH_DEFINITION_H_

#include <cstdint>
#include <string>
#include <vector>

#include "../../../Core/Render/PrimitiveTopology.h"
#include "../../../Core/Render/Vertex.h"

#include "TextureDefinition.h"

namespace DreamEngine::Editor::AssetManagement::Definitions
{

using namespace DreamEngine::Core::Render;

struct MeshDefinition
{
    std::string resourceId;
    std::string name;

    PrimitiveTopology topology = PrimitiveTopology::Triangles;

    std::vector<Vertex> vertices;
    std::vector<uint32_t> indices;

    std::vector<TextureDefinition> textures;
};

}  // namespace DreamEngine::Editor::AssetManagement::Definitions
#endif