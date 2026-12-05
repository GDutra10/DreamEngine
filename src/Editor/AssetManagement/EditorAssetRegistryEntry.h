#ifndef EDITOR_ASSET_MANAGEMENT_EDITOR_ASSET_REGISTRY_ENTRY_H_
#define EDITOR_ASSET_MANAGEMENT_EDITOR_ASSET_REGISTRY_ENTRY_H_

#include <filesystem>
#include <string>

#include "../../Core/IO/Packaging/ResourceKey.h"

namespace DreamEngine::Editor::AssetManagement
{

using namespace DreamEngine::Core::IO::Packaging;

struct EditorAssetRegistryEntry
{
    ResourceKey key;
    std::string name;
    std::filesystem::path sourcePath;
};

}  // namespace DreamEngine::Editor::AssetManagement
#endif