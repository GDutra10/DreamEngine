#ifndef EDITOR_ASSET_MANAGEMENT_DEFINITIONS_MODEL_METADATA_H_
#define EDITOR_ASSET_MANAGEMENT_DEFINITIONS_MODEL_METADATA_H_

#include <string>
#include <vector>

#include "TextureDefinition.h"

namespace DreamEngine::Editor::AssetManagement::Definitions
{

struct MeshMetadata
{
    std::string resourceId;
    std::string name;
};

struct ModelMetadata
{
    std::vector<MeshMetadata> meshes;
    std::vector<TextureDefinition> textures;
};

}  // namespace DreamEngine::Editor::AssetManagement::Definitions
#endif