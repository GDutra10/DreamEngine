#include "AssetDependencyValidator.h"

#include <utility>

#include "../../Core/EngineDefine.h"

using namespace DreamEngine::Editor::Packaging;

bool AssetDependencyValidator::Initialize(const IAssetRegistry& registry, const std::vector<PackagedAsset>& defaultAssets)
{
    m_lastError.clear();
    m_availableAssets.clear();
    m_initialized = false;

    std::unordered_set<ResourceKey, ResourceKeyHash> availableAssets;

    availableAssets.reserve(registry.GetCount() + defaultAssets.size());

    for (const auto& key : registry.GetAssets())
    {
        if (key.type == AssetType::Unknown || key.resourceId.empty() || key.resourceId.size() > DEPK_MAX_RESOURCE_ID_LENGTH)
        {
            return Fail("Invalid project asset: " + Describe(key));
        }

        if (!availableAssets.insert(key).second)
        {
            return Fail("Duplicate project asset: " + Describe(key));
        }
    }

    for (const auto& asset : defaultAssets)
    {
        const auto& key = asset.key;

        if (key.type == AssetType::Unknown || key.resourceId.empty() || key.resourceId.size() > DEPK_MAX_RESOURCE_ID_LENGTH)
        {
            return Fail("Invalid default asset: " + Describe(key));
        }

        if (!availableAssets.insert(key).second)
        {
            return Fail("Default asset resource ID collision: " + Describe(key));
        }
    }

    m_availableAssets = std::move(availableAssets);
    m_initialized = true;

    return true;
}

bool AssetDependencyValidator::Validate(const PackagedAsset& asset)
{
    m_lastError.clear();

    if (!m_initialized)
    {
        return Fail("Asset dependency validator is not initialized");
    }

    if (!Contains(asset.key))
    {
        return Fail("Asset is not registered: " + Describe(asset.key));
    }

    for (const auto& dependency : asset.dependencies)
    {
        if (!Contains(dependency))
        {
            return Fail("Missing dependency: " + Describe(dependency) + " required by " + Describe(asset.key));
        }
    }

    return true;
}

bool AssetDependencyValidator::Contains(const ResourceKey& key) const
{
    return m_initialized && m_availableAssets.contains(key);
}

std::string AssetDependencyValidator::Describe(const ResourceKey& key)
{
    const char* typeName = "Unknown";

    switch (key.type)
    {
        case AssetType::Mesh:
            typeName = "Mesh";
            break;

        case AssetType::Texture:
            typeName = "Texture";
            break;

        case AssetType::Material:
            typeName = "Material";
            break;

        case AssetType::Shader:
            typeName = "Shader";
            break;

        case AssetType::Audio:
            typeName = "Audio";
            break;

        case AssetType::Font:
            typeName = "Font";
            break;

        case AssetType::UI:
            typeName = "UI";
            break;

        case AssetType::Prefab:
            typeName = "Prefab";
            break;

        case AssetType::Scene:
            typeName = "Scene";
            break;

        default:
            break;
    }

    return std::string(typeName) + " [" + key.resourceId + "]";
}

bool AssetDependencyValidator::Fail(const std::string& message)
{
    m_lastError = message;

    return false;
}

const std::string& AssetDependencyValidator::GetLastError() const noexcept
{
    return m_lastError;
}
