#include "Entity.h"

#include "EntityMemoryPool.h"
#include "../GameSystem/Definitions/EntityDefinition.h"

#include "../Resources/ResourceManager.h"

using namespace DreamEngine::Core::ECS;
using namespace DreamEngine::Core::GameSystem::Definitions;
using namespace DreamEngine::Core::Resources;

bool Entity::GetIsActive() const
{
    return !m_shouldIgnore;
}

size_t Entity::GetId() const
{
    return m_id;
}

std::string& Entity::GetTag()
{
    return EntityMemoryPool::Instance().GetTag(m_id);
}

std::string& Entity::GetName()
{
    return EntityMemoryPool::Instance().GetName(m_id);
}

std::string& Entity::GetIdentifier()
{
    return m_identifier;
}

void Entity::SetIdentifier(const std::string& identifier)
{
    m_identifier = identifier;
}

void Entity::SetActive(const bool value)
{
    m_shouldIgnore = !value;
}

glm::mat4 Entity::GetWorldTransform()
{
    const TransformComponent& transformComponent = GetComponent<TransformComponent>();
    const ParentComponent& parentComponent = GetComponent<ParentComponent>();

    if (parentComponent.has && parentComponent.parent != nullptr)
        return parentComponent.parent->GetWorldTransform() * transformComponent.transform;

    return transformComponent.transform;
}

const EntityDefinition Entity::GetDefinition()
{
    EntityDefinition definition{};

    definition.name = GetName();
    definition.tag = GetTag();
    definition.identifier = GetIdentifier();
    definition.isActive = GetIsActive();

    TransformComponent& transform = GetComponent<TransformComponent>();
    const glm::vec3& position = transform.GetPosition();
    const glm::vec3& rotation = transform.GetRotation();
    const glm::vec3& scale = transform.GetScale();

    definition.transform.position = {position.x, position.y, position.z};
    definition.transform.rotation = {rotation.x, rotation.y, rotation.z};
    definition.transform.scale = {scale.x, scale.y, scale.z};

    // components
    const ChildrenComponent& children = GetComponent<ChildrenComponent>();
    for (auto& child : children.children)
        definition.components.children.childIdentifiers.push_back(child->m_identifier);

    const MaterialComponent& material = GetComponent<MaterialComponent>();
    definition.components.material.resourceId = (material.has) ? material.material->resourceId : "";

    const MeshComponent& mesh = GetComponent<MeshComponent>();
    definition.components.mesh.resourceId = (mesh.has) ? mesh.mesh->resourceId : "";

    const ParentComponent& parent = GetComponent<ParentComponent>();
    definition.components.parent.parentIdentifier = (parent.has && parent.parent != nullptr) ? parent.parent->GetIdentifier() : "";

    const ScriptComponent& script = GetComponent<ScriptComponent>();
    if (script.has)
    {
        definition.components.script.resourceId = script.script->resourceId;
        definition.components.script.assemblyName = script.script->GetAssemblyName();
        definition.components.script.className = script.script->GetClassName();
    }

    const CameraComponent& camera = GetComponent<CameraComponent>();
    if (camera.has)
    {
        definition.components.camera.far = camera.far;
        definition.components.camera.fovDegree = camera.fovDegree;
        definition.components.camera.has = camera.has;
        definition.components.camera.near = camera.near;
    }

    const UiComponent& ui = GetComponent<UiComponent>();
    if (ui.has)
    {
        definition.components.ui.has = ui.has;
        definition.components.ui.resourceId = ui.content->resourceId;
        definition.components.ui.zOrder = ui.zOrder;
    }

    const ColliderComponent& collider = GetComponent<ColliderComponent>();
    if (collider.has)
    {
        definition.components.collider.has = collider.has;
        definition.components.collider.center.x = collider.center.x;
        definition.components.collider.center.y = collider.center.y;
        definition.components.collider.center.z = collider.center.z;
        definition.components.collider.size.x = collider.size.x;
        definition.components.collider.size.y = collider.size.y;
        definition.components.collider.size.z = collider.size.z;
        definition.components.collider.enabled = collider.enabled;
        definition.components.collider.isTrigger = collider.isTrigger;
    }

    const AudioEmitterComponent& audioEmitter = GetComponent<AudioEmitterComponent>();
    if (audioEmitter.has)
    {
        definition.components.audioEmitter.has = audioEmitter.has;
        definition.components.audioEmitter.enabled = audioEmitter.enabled;
        definition.components.audioEmitter.spatial = audioEmitter.spatial;
        definition.components.audioEmitter.minDistance = audioEmitter.minDistance;
        definition.components.audioEmitter.maxDistance = audioEmitter.maxDistance;
        definition.components.audioEmitter.pitch = audioEmitter.pitch;
        definition.components.audioEmitter.volume = audioEmitter.volume;
    }

    const AudioListenerComponent& audioListener = GetComponent<AudioListenerComponent>();
    if (audioListener.has)
    {
        definition.components.audioListener.has = audioListener.has;
        definition.components.audioListener.enabled = audioListener.enabled;
    }

    return definition;
}

void Entity::ApplyDefinition(const EntityDefinition& definition)
{
    GetName() = definition.name;
    GetTag() = definition.tag;
    SetActive(definition.isActive);

    ResourceManager& resourceManager = ResourceManager::Instance();
    const auto& components = definition.components;

    // Transform
    TransformComponent& transform = GetComponent<TransformComponent>();
    transform.SetPosition({definition.transform.position.x, definition.transform.position.y, definition.transform.position.z});
    transform.SetRotation({definition.transform.rotation.x, definition.transform.rotation.y, definition.transform.rotation.z});
    transform.SetScale({definition.transform.scale.x, definition.transform.scale.y, definition.transform.scale.z});

    // Parent and children are handled externally.

    // Material
    MaterialComponent& material = GetComponent<MaterialComponent>();
    material.has = !components.material.resourceId.empty();
    material.material = material.has ? resourceManager.GetMaterial(components.material.resourceId) : nullptr;

    // Mesh
    MeshComponent& mesh = GetComponent<MeshComponent>();
    mesh.has = !components.mesh.resourceId.empty();
    mesh.mesh = mesh.has ? resourceManager.GetMesh(components.mesh.resourceId) : nullptr;

    // Script
    ScriptComponent& script = GetComponent<ScriptComponent>();
    script.has = !components.script.resourceId.empty();
    script.script = script.has ? resourceManager.GetScript(components.script.resourceId) : nullptr;

    // Camera
    CameraComponent& camera = GetComponent<CameraComponent>();
    camera.has = components.camera.has;

    if (camera.has)
    {
        camera.far = components.camera.far;
        camera.near = components.camera.near;
        camera.fovDegree = components.camera.fovDegree;
    }

    // UI
    UiComponent& ui = GetComponent<UiComponent>();
    ui.has = components.ui.has;
    ui.content = ui.has && !components.ui.resourceId.empty() ? resourceManager.GetUiContent(components.ui.resourceId) : nullptr;

    if (ui.has)
    {
        ui.zOrder = components.ui.zOrder;
    }

    // Collider
    ColliderComponent& collider = GetComponent<ColliderComponent>();
    collider.has = components.collider.has;

    if (collider.has)
    {
        collider.center.x = components.collider.center.x;
        collider.center.y = components.collider.center.y;
        collider.center.z = components.collider.center.z;
        collider.size.x = components.collider.size.x;
        collider.size.y = components.collider.size.y;
        collider.size.z = components.collider.size.z;
        collider.enabled = components.collider.enabled;
        collider.isTrigger = components.collider.isTrigger;
    }

    // Audio Emitter
    AudioEmitterComponent& audioEmitter = GetComponent<AudioEmitterComponent>();
    audioEmitter.has = components.audioEmitter.has;

    if (audioEmitter.has)
    {
        audioEmitter.enabled = components.audioEmitter.enabled;
        audioEmitter.volume = components.audioEmitter.volume;
        audioEmitter.pitch = components.audioEmitter.pitch;
        audioEmitter.spatial = components.audioEmitter.spatial;
        audioEmitter.minDistance = components.audioEmitter.minDistance;
        audioEmitter.maxDistance = components.audioEmitter.maxDistance;
    }

    // Audio Listener
    AudioListenerComponent& audioListener = GetComponent<AudioListenerComponent>();
    audioListener.has = components.audioListener.has;

    if (audioListener.has)
    {
        audioListener.enabled = components.audioListener.enabled;
    }
}

template <IsComponent T>
T& Entity::GetComponent()
{
    return EntityMemoryPool::Instance().GetComponent<T>(m_id);
}

template <IsComponent T>
bool Entity::HasComponent() const
{
    return EntityMemoryPool::Instance().HasComponent<T>(m_id);
}

// Explicit template instantiation for specific types
template CORE_API TransformComponent& Entity::GetComponent<TransformComponent>();
template CORE_API MeshComponent& Entity::GetComponent<MeshComponent>();
template CORE_API DirectionalLightComponent& Entity::GetComponent<DirectionalLightComponent>();
template CORE_API MaterialComponent& Entity::GetComponent<MaterialComponent>();
template CORE_API ScriptComponent& Entity::GetComponent<ScriptComponent>();
template CORE_API ChildrenComponent& Entity::GetComponent<ChildrenComponent>();
template CORE_API ParentComponent& Entity::GetComponent<ParentComponent>();
template CORE_API NativeScriptComponent& Entity::GetComponent<NativeScriptComponent>();
template CORE_API CameraComponent& Entity::GetComponent<CameraComponent>();
template CORE_API UiComponent& Entity::GetComponent<UiComponent>();
template CORE_API ColliderComponent& Entity::GetComponent<ColliderComponent>();
template CORE_API AudioEmitterComponent& Entity::GetComponent<AudioEmitterComponent>();
template CORE_API AudioListenerComponent& Entity::GetComponent<AudioListenerComponent>();
template CORE_API bool Entity::HasComponent<TransformComponent>() const;
template CORE_API bool Entity::HasComponent<MeshComponent>() const;
template CORE_API bool Entity::HasComponent<DirectionalLightComponent>() const;
template CORE_API bool Entity::HasComponent<MaterialComponent>() const;
template CORE_API bool Entity::HasComponent<ScriptComponent>() const;
template CORE_API bool Entity::HasComponent<ChildrenComponent>() const;
template CORE_API bool Entity::HasComponent<ParentComponent>() const;
template CORE_API bool Entity::HasComponent<NativeScriptComponent>() const;
template CORE_API bool Entity::HasComponent<CameraComponent>() const;
template CORE_API bool Entity::HasComponent<UiComponent>() const;
template CORE_API bool Entity::HasComponent<ColliderComponent>() const;
template CORE_API bool Entity::HasComponent<AudioEmitterComponent>() const;
template CORE_API bool Entity::HasComponent<AudioListenerComponent>() const;

