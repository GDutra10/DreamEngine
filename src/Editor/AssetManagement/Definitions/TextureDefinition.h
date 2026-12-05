#ifndef EDITOR_ASSET_MANAGEMENT_DEFINITIONS_TEXTURE_DEFINITION_H_
#define EDITOR_ASSET_MANAGEMENT_DEFINITIONS_TEXTURE_DEFINITION_H_

#include <string>

#include "../../../Core/Render/TextureType.h"

namespace DreamEngine::Editor::AssetManagement::Definitions
{

using namespace DreamEngine::Core::Render;

struct TextureDefinition
{
    std::string resourceId;
    std::string name;
    std::string path;

    TextureType type = TextureType::Diffuse;
};

}  // namespace DreamEngine::Editor::AssetManagement::Definitions
#endif