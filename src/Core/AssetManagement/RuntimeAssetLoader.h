#ifndef CORE_ASSET_MANAGEMENT_RUNTIME_ASSET_LOADER_H_
#define CORE_ASSET_MANAGEMENT_RUNTIME_ASSET_LOADER_H_

#include <string>
#include <unordered_set>
#include <vector>

#include "../Assets/Scenes/SceneAssetData.h"
#include "../CoreExport.h"
#include "../IO/Packaging/AssetPackReader.h"
#include "../IO/Packaging/ResourceKeyHash.h"
#include "IAssetLoader.h"
#include "IAssetRegistry.h"

namespace DreamEngine::Core::Resources
{
class ResourceManager;
}

namespace DreamEngine::Core::AssetManagement
{

using namespace DreamEngine::Core::Assets::Scenes;
using namespace DreamEngine::Core::IO::Packaging;
using namespace DreamEngine::Core::Resources;

class CORE_API RuntimeAssetLoader final : public IAssetLoader
{
   public:
    RuntimeAssetLoader(const IAssetRegistry& assetRegistry, AssetPackReader& assetPackReader, ResourceManager& resourceManager);

    bool Load(const ResourceKey& key) override;
    bool LoadDependencies(const std::vector<ResourceKey>& dependencies);
    bool LoadScene(const std::string& resourceId, SceneAssetData& asset);
    bool PreloadFonts();

   private:
    bool LoadAsset(const ResourceKey& key);
    bool LoadShader(const std::string& resourceId);
    bool LoadTexture(const std::string& resourceId);
    bool LoadMaterial(const std::string& resourceId);
    bool LoadMesh(const std::string& resourceId);
    bool LoadFont(const std::string& resourceId);
    bool LoadUiContent(const std::string& resourceId);
    bool LoadAudio(const std::string& resourceId);
    bool LoadPrefab(const std::string& resourceId);

   private:
    const IAssetRegistry& m_assetRegistry;
    AssetPackReader& m_assetPackReader;
    ResourceManager& m_resourceManager;

    std::unordered_set<ResourceKey, ResourceKeyHash> m_loadingAssets;
};

}  // namespace DreamEngine::Core::AssetManagement
#endif