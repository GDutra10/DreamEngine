#ifndef EDITOR_PACKAGING_PROJECT_ASSET_EXTRACTOR_H_
#define EDITOR_PACKAGING_PROJECT_ASSET_EXTRACTOR_H_

#include <filesystem>
#include <string>

#include "PackagedAsset.h"

#include "../AssetManagement/EditorAssetRegistryEntry.h"
#include "../Models/ProjectConfiguration.h"

#include "../../Core/AssetManagement/EntityDependencyCollector.h"

namespace DreamEngine::Editor::Packaging
{

using namespace DreamEngine::Editor::AssetManagement;
using namespace DreamEngine::Editor::Models;
using namespace DreamEngine::Core::AssetManagement;

class ProjectAssetExtractor final
{
   public:
    bool Extract(const EditorAssetRegistryEntry& entry, const ProjectConfiguration& configuration, PackagedAsset& asset);

    const std::string& GetLastError() const noexcept;

   private:
    std::string m_lastError;

    bool ExtractMaterial(const EditorAssetRegistryEntry& entry, PackagedAsset& asset);

    bool ExtractAudio(const EditorAssetRegistryEntry& entry, const ProjectConfiguration& configuration, PackagedAsset& asset);

    bool ExtractMesh(const EditorAssetRegistryEntry& entry, PackagedAsset& asset);

    bool ExtractTexture(const EditorAssetRegistryEntry& entry, const ProjectConfiguration& configuration, PackagedAsset& asset);

    bool ExtractUI(const EditorAssetRegistryEntry& entry, PackagedAsset& asset);

    bool ExtractPrefab(const EditorAssetRegistryEntry& entry, PackagedAsset& asset);

    bool ExtractScene(const EditorAssetRegistryEntry& entry, PackagedAsset& asset);

    static std::filesystem::path ResolveSourcePath(const std::filesystem::path& path, const ProjectConfiguration& configuration);

    bool Fail(const EditorAssetRegistryEntry& entry, const std::string& message);
};

}  // namespace DreamEngine::Editor::Packaging
#endif