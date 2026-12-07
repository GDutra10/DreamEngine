#include "RuntimeAssetRegistry.h"

using namespace DreamEngine::Core::AssetManagement;
using namespace DreamEngine::Core::IO::Packaging;

RuntimeAssetRegistry::RuntimeAssetRegistry(const AssetPackReader& assetPackReader) : m_assetPackReader(assetPackReader) {}

bool RuntimeAssetRegistry::Contains(const ResourceKey& key) const
{
    return m_assetPackReader.Contains(key.type, key.resourceId);
}

std::vector<ResourceKey> RuntimeAssetRegistry::GetAssets() const
{
    return m_assetPackReader.GetAssets();
}

std::vector<ResourceKey> RuntimeAssetRegistry::GetAssets(AssetType type) const
{
    return m_assetPackReader.GetAssets(type);
}

std::size_t RuntimeAssetRegistry::GetCount() const noexcept
{
    return m_assetPackReader.GetCount();
}