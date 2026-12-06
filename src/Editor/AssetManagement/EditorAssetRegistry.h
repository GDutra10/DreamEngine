#ifndef EDITOR_ASSET_MANAGEMENT_EDITOR_ASSET_REGISTRY_H_
#define EDITOR_ASSET_MANAGEMENT_EDITOR_ASSET_REGISTRY_H_

#include <cstddef>
#include <unordered_map>
#include <vector>

#include "../../Core/AssetManagement/IAssetRegistry.h"
#include "../../Core/IO/Packaging/ResourceKeyHash.h"
#include "EditorAssetRegistryEntry.h"

namespace DreamEngine::Editor::AssetManagement
{

using namespace DreamEngine::Core::AssetManagement;
using namespace DreamEngine::Core::IO::Packaging;

class EditorAssetRegistry final : public IAssetRegistry
{
   public:
    bool Register(const EditorAssetRegistryEntry& entry);
    bool Unregister(const ResourceKey& key);
    bool Contains(const ResourceKey& key) const override;
    const EditorAssetRegistryEntry* Find(const ResourceKey& key) const;
    std::vector<ResourceKey> GetAssets() const override;
    std::vector<ResourceKey> GetAssets(AssetType type) const override;
    std::size_t GetCount() const noexcept override;
    void Clear();

   private:
    std::unordered_map<ResourceKey, EditorAssetRegistryEntry, ResourceKeyHash> m_entries;
};

}  // namespace DreamEngine::Editor::AssetManagement
#endif