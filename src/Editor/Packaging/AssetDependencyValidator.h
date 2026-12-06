#ifndef EDITOR_PACKAGING_ASSET_DEPENDENCY_VALIDATOR_H_
#define EDITOR_PACKAGING_ASSET_DEPENDENCY_VALIDATOR_H_

#include <string>
#include <unordered_set>
#include <vector>

#include "PackagedAsset.h"

#include "../../Core/AssetManagement/IAssetRegistry.h"
#include "../../Core/IO/Packaging/ResourceKeyHash.h"

namespace DreamEngine::Editor::Packaging
{

using namespace DreamEngine::Core::AssetManagement;

class AssetDependencyValidator final
{
   public:
    bool Initialize(
        const IAssetRegistry& registry,
        const std::vector<PackagedAsset>& defaultAssets,
        const std::vector<PackagedAsset>& generatedAssets = {});

    bool Validate(const PackagedAsset& asset);

    bool Contains(const ResourceKey& key) const;

    const std::string& GetLastError() const noexcept;

   private:
    std::unordered_set<ResourceKey, ResourceKeyHash> m_availableAssets;

    std::string m_lastError;

    bool m_initialized = false;

    bool Fail(const std::string& message);

    static std::string Describe(const ResourceKey& key);

    bool RegisterAsset(
        std::unordered_set<ResourceKey,
        ResourceKeyHash>& availableAssets,
        const ResourceKey& key,
        const char* category);
};

}  // namespace DreamEngine::Editor::Packaging
#endif