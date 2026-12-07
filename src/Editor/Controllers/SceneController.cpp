#include "SceneController.h"

#include <fstream>
#include <regex>
#include <ranges>

#include "../../Core/Application.h"
#include "../../Core/Loggers/Logger.h"
#include "../../Core/Serializers/SceneDefinitionSerializer.h"
#include "../../Core/GameSystem/Definitions/SceneDefinition.h"
#include "../../Core/Systems/AudioSystem.h"
#include "ECS/Components/AudioEmitterComponent.h"
#include "ECS/Components/AudioListenerComponent.h"
#include "ECS/Components/ChildrenComponent.h"
#include "ECS/Components/MaterialComponent.h"
#include "ECS/Components/ParentComponent.h"
#include "ECS/Components/ScriptComponent.h"
#include "ECS/Components/CameraComponent.h"
#include "ECS/Components/UiComponent.h"
#include "Resources/ResourceManager.h"
#include "../EditorContext.h"

using namespace DreamEngine::Core;
using namespace DreamEngine::Core::ECS::Components;
using namespace DreamEngine::Core::GameSystem::Definitions;
using namespace DreamEngine::Core::Loggers;
using namespace DreamEngine::Core::Serializers;
using namespace DreamEngine::Core::Systems;
using namespace DreamEngine::Editor::Controllers;

SceneController::SceneController(EditorContext& editorContext) 
    : m_editorContext(editorContext)
    , m_pOriginalSceneData(nullptr){}

bool SceneController::ShouldLoadSceneData(path& path)
{
    // Check if path is scene
    return path != m_editorContext.GetSelectedScenePath();
}

void SceneController::LoadSceneData(path& path, bool isByChangeScene)
{
    Logger::LogTrace<SceneController>("Start");

    std::ifstream file(path.string());

    if (isByChangeScene && m_pOriginalSceneData == nullptr)
        m_pOriginalSceneData = m_editorContext.GetSceneData();

    SceneDefinition sceneDifinition = Serializers::SceneDefinitionSerializer::Deserialize(file);
    sceneDifinition.path = path;

    m_editorContext.SetSceneData(std::move(sceneDifinition));

    LoadScene();
    Logger::LogTrace<SceneController>("Finish");
}

bool SceneController::SaveSceneData()
{
    Logger::LogTrace<SceneController>("Start");

    SceneDefinition* sceneDefinition = m_editorContext.GetSceneData();

    if (sceneDefinition == nullptr)
    {
        Logger::LogWarning<SceneController>("There is no scene opened!");
        return false;
    }

    Scene* scene = Application::Instance().GetGame()->GetActiveScene();
    Entity* cameraEntity = scene->GetMainCameraEntity();
    sceneDefinition->mainCameraEntityIdentifier = cameraEntity != nullptr ? cameraEntity->GetIdentifier() : "";

    Color* backgroundColor = scene->GetBackgroundColor();
    sceneDefinition->backgroundColor.alpha = backgroundColor->alpha;
    sceneDefinition->backgroundColor.blue = backgroundColor->blue;
    sceneDefinition->backgroundColor.green = backgroundColor->green;
    sceneDefinition->backgroundColor.red = backgroundColor->red;

    GlobalLight* globalLight = scene->GetGlobalLight();
    glm::vec3 globalLightPosition = globalLight->transform.GetPosition();
    glm::vec3 globalLightRotation = globalLight->transform.GetRotation();
    glm::vec3 globalLightScale = globalLight->transform.GetScale();

    sceneDefinition->globalLight.transform.position.x = globalLightPosition.x;
    sceneDefinition->globalLight.transform.position.y = globalLightPosition.y;
    sceneDefinition->globalLight.transform.position.z = globalLightPosition.z;

    sceneDefinition->globalLight.transform.rotation.x = globalLightRotation.x;
    sceneDefinition->globalLight.transform.rotation.y = globalLightRotation.y;
    sceneDefinition->globalLight.transform.rotation.z = globalLightRotation.z;

    sceneDefinition->globalLight.transform.scale.x = globalLightScale.x;
    sceneDefinition->globalLight.transform.scale.y = globalLightScale.y;
    sceneDefinition->globalLight.transform.scale.z = globalLightScale.z;

    sceneDefinition->globalLight.directionalLight.color.blue = globalLight->directionalLight.color.blue;
    sceneDefinition->globalLight.directionalLight.color.green = globalLight->directionalLight.color.green;
    sceneDefinition->globalLight.directionalLight.color.red = globalLight->directionalLight.color.red;
    sceneDefinition->globalLight.directionalLight.color.alpha = globalLight->directionalLight.color.alpha;

    sceneDefinition->globalLight.directionalLight.influence = globalLight->directionalLight.influence;
    sceneDefinition->globalLight.directionalLight.specular.x = globalLight->directionalLight.specular.x;
    sceneDefinition->globalLight.directionalLight.specular.y = globalLight->directionalLight.specular.y;
    sceneDefinition->globalLight.directionalLight.specular.z = globalLight->directionalLight.specular.z;

    sceneDefinition->entities.clear();

    for (Entity* entity : m_editorContext.GetEntityManager()->GetEntities())
    {
        EntityDefinition entityConfig;
        TransformComponent& transform = entity->GetComponent<TransformComponent>();
        glm::vec3 position = transform.GetPosition();
        glm::vec3 scale = transform.GetScale();
        glm::vec3 rotation = transform.GetRotation();

        entityConfig.identifier = entity->GetIdentifier();
        entityConfig.name = entity->GetName();
        entityConfig.tag = entity->GetTag();
        entityConfig.isActive = entity->GetIsActive();

        entityConfig.transform.position.x = position.x;
        entityConfig.transform.position.y = position.y;
        entityConfig.transform.position.z = position.z;

        entityConfig.transform.scale.x = scale.x;
        entityConfig.transform.scale.y = scale.y;
        entityConfig.transform.scale.z = scale.z;

        entityConfig.transform.rotation.x = rotation.x;
        entityConfig.transform.rotation.y = rotation.y;
        entityConfig.transform.rotation.z = rotation.z;

        if (const MeshComponent& mesh = entity->GetComponent<MeshComponent>(); mesh.has && mesh.mesh != nullptr)
            entityConfig.components.mesh.resourceId = mesh.mesh->resourceId;

        if (const MaterialComponent& material = entity->GetComponent<MaterialComponent>(); material.has && material.material != nullptr)
            entityConfig.components.material.resourceId = material.material->resourceId;

        if (const ScriptComponent& script = entity->GetComponent<ScriptComponent>(); script.has && script.script != nullptr)
        {
            entityConfig.components.script.resourceId = script.script->resourceId;
            entityConfig.components.script.assemblyName = script.script->GetAssemblyName();
            entityConfig.components.script.className = script.script->GetClassName();
        }

        if (const CameraComponent& camera = entity->GetComponent<CameraComponent>(); camera.has)
        {
            entityConfig.components.camera.has = true;
            entityConfig.components.camera.fovDegree = camera.fovDegree;
            entityConfig.components.camera.near = camera.near;
            entityConfig.components.camera.far = camera.far;
        }

        if (const ChildrenComponent& children = entity->GetComponent<ChildrenComponent>(); children.has && !children.children.empty())
        {
            for (Entity* child : children.children)
                entityConfig.components.children.childIdentifiers.push_back(child->GetIdentifier());
        }

        if (const ParentComponent& parent = entity->GetComponent<ParentComponent>(); parent.has && parent.parent != nullptr)
            entityConfig.components.parent.parentIdentifier = parent.parent->GetIdentifier();

        if (const UiComponent& uiComponent = entity->GetComponent<UiComponent>(); uiComponent.has)
        {
            entityConfig.components.ui.has = true;
            entityConfig.components.ui.zOrder = uiComponent.zOrder;
            entityConfig.components.ui.resourceId = uiComponent.content->resourceId;
        }

        if (const ColliderComponent& colliderComponent = entity->GetComponent<ColliderComponent>(); colliderComponent.has)
        {
            entityConfig.components.collider.has = true;
            entityConfig.components.collider.enabled = colliderComponent.enabled;
            entityConfig.components.collider.isTrigger = colliderComponent.isTrigger;
            entityConfig.components.collider.center.x = colliderComponent.center.x;
            entityConfig.components.collider.center.y = colliderComponent.center.y;
            entityConfig.components.collider.center.z = colliderComponent.center.z;
            entityConfig.components.collider.size.x = colliderComponent.size.x;
            entityConfig.components.collider.size.y = colliderComponent.size.y;
            entityConfig.components.collider.size.z = colliderComponent.size.z;
        }

        if (const AudioEmitterComponent& audioEmitterComponent = entity->GetComponent<AudioEmitterComponent>(); audioEmitterComponent.has)
        {
            entityConfig.components.audioEmitter.has = true;
            entityConfig.components.audioEmitter.enabled = audioEmitterComponent.enabled;
            entityConfig.components.audioEmitter.spatial = audioEmitterComponent.spatial;

            entityConfig.components.audioEmitter.minDistance = audioEmitterComponent.minDistance;
            entityConfig.components.audioEmitter.maxDistance = audioEmitterComponent.maxDistance;
            entityConfig.components.audioEmitter.pitch = audioEmitterComponent.pitch;
            entityConfig.components.audioEmitter.volume = audioEmitterComponent.volume;
        }

        if (const AudioListenerComponent& audioListenerComponent = entity->GetComponent<AudioListenerComponent>(); audioListenerComponent.has)
        {
            entityConfig.components.audioListener.has = true;
            entityConfig.components.audioListener.enabled = audioListenerComponent.enabled;
        }

        sceneDefinition->entities.push_back(entityConfig);
    }

    if (std::ofstream file(sceneDefinition->path); file.is_open())
    {
        file << Serializers::SceneDefinitionSerializer::Serialize(*sceneDefinition).dump(4);
        file.close();

        Logger::LogInfo<SceneController>("Scene '" + sceneDefinition->path.string() + "' saved successfully");
    }
    else
    {
        Logger::LogError<SceneController>("Failed to open the scene file");
        return false;
    }

    return true;
}

void SceneController::Play()
{
    Logger::LogTrace<SceneController>("Start");

    if (SaveSceneData())
        m_editorContext.GetEditorScene()->SetMustRunScriptComponents(true);
}

void SceneController::Stop()
{
    Logger::LogTrace<SceneController>("Start");

    AudioSystem::Instance().StopAll();
    m_editorContext.GetEditorScene()->SetMustRunScriptComponents(false);

    if (m_pOriginalSceneData != nullptr)
    {
        m_editorContext.SetSceneData(*m_pOriginalSceneData);
        m_pOriginalSceneData = nullptr;
    }

    LoadScene();
}

void SceneController::LoadScene()
{
    Logger::LogTrace<SceneController>("Start");

    Scene* scene = Application::Instance().GetGame()->GetActiveScene();
    SceneDefinition* sceneDefinition = m_editorContext.GetSceneData();

    if (scene == nullptr || sceneDefinition == nullptr)
    {
        Logger::LogWarning<SceneController>("There is no SceneData loaded!");
        return;
    }

    // Reset Editor state
    m_editorContext.GetEditorScene()->SetMainCameraEntity(nullptr);
    m_editorContext.SetSelectedEntity(nullptr);
    m_editorContext.SetIsViewSceneData(false);

    // Reset existing entities
    m_editorContext.GetEntityManager()->Reset();

    // Reconstruct scene
    scene->ApplyDefinition(*sceneDefinition);

    Logger::LogTrace<SceneController>("Finish");
}
