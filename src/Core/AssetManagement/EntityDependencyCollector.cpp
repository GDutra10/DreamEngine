#include "EntityDependencyCollector.h"

#include <unordered_set>

#include "../IO/Packaging/ResourceKeyHash.h"

using namespace DreamEngine::Core::AssetManagement;
using namespace DreamEngine::Core::GameSystem::Definitions;
using namespace DreamEngine::Core::IO::Packaging;

namespace
{

using DependencySet = std::unordered_set<ResourceKey, ResourceKeyHash>;

void AddDependency(AssetType type, const std::string& resourceId, DependencySet& registered, std::vector<ResourceKey>& dependencies)
{
    if (resourceId.empty())
        return;

    ResourceKey key{type, resourceId};

    if (registered.insert(key).second)
        dependencies.push_back(key);
}

void CollectEntityDependencies(const EntityDefinition& definition, DependencySet& registered, std::vector<ResourceKey>& dependencies)
{
    const auto& components = definition.components;

    AddDependency(AssetType::Mesh, components.mesh.resourceId, registered, dependencies);

    AddDependency(AssetType::Material, components.material.resourceId, registered, dependencies);

    if (components.ui.has)
    {
        AddDependency(AssetType::UI, components.ui.resourceId, registered, dependencies);
    }
}

void CollectPrefabDependencies(const PrefabEntityDefinition& definition, DependencySet& registered, std::vector<ResourceKey>& dependencies)
{
    CollectEntityDependencies(definition.entity, registered, dependencies);

    for (const auto& child : definition.children)
    {
        CollectPrefabDependencies(child, registered, dependencies);
    }
}

}  // namespace

void EntityDependencyCollector::Collect(const EntityDefinition& definition, std::vector<ResourceKey>& dependencies)
{
    DependencySet registered(dependencies.begin(), dependencies.end());

    CollectEntityDependencies(definition, registered, dependencies);
}

void EntityDependencyCollector::Collect(const PrefabEntityDefinition& definition, std::vector<ResourceKey>& dependencies)
{
    DependencySet registered(dependencies.begin(), dependencies.end());

    CollectPrefabDependencies(definition, registered, dependencies);
}

void EntityDependencyCollector::Collect(const SceneDefinition& definition, std::vector<ResourceKey>& dependencies)
{
    DependencySet registered(dependencies.begin(), dependencies.end());

    for (const auto& entity : definition.entities)
    {
        CollectEntityDependencies(entity, registered, dependencies);
    }
}