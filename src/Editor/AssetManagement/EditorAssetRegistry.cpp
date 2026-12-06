#include "EditorAssetRegistry.h"

#include "../../Core/EngineDefine.h"

using namespace DreamEngine::Editor::AssetManagement;
using namespace DreamEngine::Core::IO::Packaging;

bool EditorAssetRegistry::Register(const EditorAssetRegistryEntry& entry)
{
    if (entry.key.type == AssetType::Unknown)
        return false;

    if (entry.key.resourceId.empty())
        return false;

    if (entry.key.resourceId.size() > DEPK_MAX_RESOURCE_ID_LENGTH)
        return false;

    if (entry.sourcePath.empty())
        return false;

    return m_entries.try_emplace(entry.key, entry).second;
}

bool EditorAssetRegistry::Unregister(const ResourceKey& key)
{
    return m_entries.erase(key) > 0;
}

bool EditorAssetRegistry::Contains(const ResourceKey& key) const
{
    return m_entries.contains(key);
}

const EditorAssetRegistryEntry* EditorAssetRegistry::Find(const ResourceKey& key) const
{
    const auto it = m_entries.find(key);

    if (it == m_entries.end())
        return nullptr;

    return &it->second;
}

std::vector<ResourceKey> EditorAssetRegistry::GetAssets() const
{
    std::vector<ResourceKey> assets;

    assets.reserve(m_entries.size());

    for (const auto& [key, entry] : m_entries)
        assets.push_back(key);

    return assets;
}

std::vector<ResourceKey> EditorAssetRegistry::GetAssets(AssetType type) const
{
    std::vector<ResourceKey> assets;

    for (const auto& [key, entry] : m_entries)
    {
        if (key.type == type)
            assets.push_back(key);
    }

    return assets;
}

std::size_t EditorAssetRegistry::GetCount() const noexcept
{
    return m_entries.size();
}

void EditorAssetRegistry::Clear()
{
    m_entries.clear();
}