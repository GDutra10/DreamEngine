#include "TextureHelper.h"

#include <filesystem>

#include "Resources/TextureLoader.h"

using namespace DreamEngine::Core::Render;
using namespace DreamEngine::Core::Resources;
using namespace DreamEngine::Editor::Helpers;

Texture* TextureHelper::LoadTextureFromFile(const std::string& filePath)
{
    const auto path = std::filesystem::current_path() / filePath;

    return TextureLoader::Load(path, false);
}