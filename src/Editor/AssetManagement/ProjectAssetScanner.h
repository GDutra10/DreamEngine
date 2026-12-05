#ifndef EDITOR_ASSET_MANAGEMENT_PROJECT_ASSET_SCANNER_H_
#define EDITOR_ASSET_MANAGEMENT_PROJECT_ASSET_SCANNER_H_

#include <filesystem>
#include <string>
#include <unordered_map>

#include "Definitions/TextureDefinition.h"
#include "EditorAssetRegistry.h"

#include "../Models/ProjectConfiguration.h"

namespace DreamEngine::Editor::AssetManagement
{

using namespace DreamEngine::Editor::Models;
using namespace DreamEngine::Editor::AssetManagement::Definitions;

class ProjectAssetScanner final
{
   public:
    bool Scan(const ProjectConfiguration& configuration, EditorAssetRegistry& registry);

    const std::string& GetLastError() const noexcept;

   private:
    struct TextureSource
    {
        TextureDefinition definition;
        std::filesystem::path resolvedPath;
    };

    std::string m_lastError;

    std::unordered_map<std::string, TextureSource> m_textureSources;

    bool ScanFile(const std::filesystem::path& path, const ProjectConfiguration& configuration, EditorAssetRegistry& registry);

    bool ScanMaterial(const std::filesystem::path& path, EditorAssetRegistry& registry);

    bool ScanModel(const std::filesystem::path& path, const ProjectConfiguration& configuration, EditorAssetRegistry& registry);

    bool ScanAudio(const std::filesystem::path& path, EditorAssetRegistry& registry);

    bool ScanPrefab(const std::filesystem::path& path, EditorAssetRegistry& registry);

    bool ScanPathBasedAsset(AssetType type, const std::filesystem::path& path, const ProjectConfiguration& configuration, EditorAssetRegistry& registry);

    bool RegisterAsset(const EditorAssetRegistryEntry& entry, EditorAssetRegistry& registry);

    bool RegisterTexture(const TextureDefinition& definition, const std::filesystem::path& modelPath, const ProjectConfiguration& configuration, EditorAssetRegistry& registry);

    bool Fail(const std::filesystem::path& path, const std::string& message);
};

}  // namespace DreamEngine::Editor::AssetManagement
#endif