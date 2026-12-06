#ifndef EDITOR_ASSET_MANAGEMENT_DEFINITIONS_MODEL_DEFINITION_H_
#define EDITOR_ASSET_MANAGEMENT_DEFINITIONS_MODEL_DEFINITION_H_

#include <vector>

#include "MeshDefinition.h"

namespace DreamEngine::Editor::AssetManagement::Definitions
{

struct ModelDefinition
{
    std::vector<MeshDefinition> meshes;
};

}  // namespace DreamEngine::Editor::AssetManagement::Definitions
#endif