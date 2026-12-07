#include "TextureImporter.h"

#include "Resources/TextureLoader.h"

using namespace DreamEngine::Core::Render;
using namespace DreamEngine::Core::Resources;
using namespace DreamEngine::Editor::Importers;

Texture* TextureImporter::Import(std::string const& path, const char* fileName, TextureType& textureType)
{
    Texture* texture = TextureLoader::Load(path, true);

    if (texture == nullptr)
        return nullptr;

    texture->type = textureType;
    texture->name = fileName;
    texture->path = path;

    return texture;
}