#ifndef CORE_ASSET_MANAGEMENT_I_ASSET_REGISTRY_H_
#define CORE_ASSET_MANAGEMENT_I_ASSET_REGISTRY_H_

#include <cstddef>
#include <vector>

#include "../IO/Packaging/AssetType.h"
#include "../IO/Packaging/ResourceKey.h"

namespace DreamEngine::Core::AssetManagement
{

using namespace DreamEngine::Core::IO::Packaging;

class IAssetRegistry
{
   public:
    virtual ~IAssetRegistry() = default;
    virtual bool Contains(const ResourceKey& key) const = 0;
    virtual std::vector<ResourceKey> GetAssets() const = 0;
    virtual std::vector<ResourceKey> GetAssets(AssetType type) const = 0;
    virtual std::size_t GetCount() const noexcept = 0;
};

}  // namespace DreamEngine::Core::AssetManagement
#endif