#ifndef CORE_ASSET_MANAGEMENT_RUNTIME_ASSET_REGISTRY_H_
#define CORE_ASSET_MANAGEMENT_RUNTIME_ASSET_REGISTRY_H_

#include "../CoreExport.h"
#include "../IO/Packaging/AssetPackReader.h"
#include "IAssetRegistry.h"

namespace DreamEngine::Core::AssetManagement
{

using namespace DreamEngine::Core::IO::Packaging;

class CORE_API RuntimeAssetRegistry final : public IAssetRegistry
{
   public:
    explicit RuntimeAssetRegistry(const AssetPackReader& assetPackReader);

    bool Contains(const ResourceKey& key) const override;
    std::vector<ResourceKey> GetAssets() const override;
    std::vector<ResourceKey> GetAssets(AssetType type) const override;
    std::size_t GetCount() const noexcept override;

   private:
    const AssetPackReader& m_assetPackReader;
};

}  // namespace DreamEngine::Core::AssetManagement
#endif