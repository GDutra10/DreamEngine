#include "AssetDependencyValidator.h"

#include <utility>

#include "../../Core/EngineDefine.h"

using namespace DreamEngine::Editor::Packaging;

bool AssetDependencyValidator::Initialize(
    const IAssetRegistry& registry,
    const std::vector<PackagedAsset>& defaultAssets,
    const std::vector<PackagedAsset>& generatedAssets)
{
    m_lastError.clear();
    m_availableAssets.clear();
    m_initialized = false;

    std::unordered_set<ResourceKey, ResourceKeyHash> availableAssets;

    availableAssets.reserve(registry.GetCount() + defaultAssets.size() + generatedAssets.size());

    for (const auto& key : registry.GetAssets())
    {
        if (!RegisterAsset(availableAssets, key, "project"))
            return false;
    }

    for (const auto& asset : defaultAssets)
    {
        if (!RegisterAsset(availableAssets, asset.key, "default"))
            return false;
    }

    for (const auto& asset : generatedAssets)
    {
        if (!RegisterAsset(availableAssets, asset.key, "generated"))
            return false;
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

        case AssetType::GameConfiguration:
            typeName = "GameConfiguration";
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

bool AssetDependencyValidator::RegisterAsset(
    std::unordered_set<ResourceKey,
    ResourceKeyHash>& availableAssets,
    const ResourceKey& key, const char* category)
{
    if (key.type == AssetType::Unknown ||
        key.resourceId.empty() || 
        key.resourceId.size() > DEPK_MAX_RESOURCE_ID_LENGTH)
        return Fail(std::string("Invalid ") + category + " asset: " + Describe(key));

    if (!availableAssets.insert(key).second)
        return Fail(std::string("Duplicate ") + category + " asset: " + Describe(key));

    return true;
}
