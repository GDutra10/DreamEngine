#ifndef CORE_GAME_SYSTEM_SCENE_H_
#define CORE_GAME_SYSTEM_SCENE_H_

#include <string>
#include "Camera.h"
#include "GlobalLight.h"
#include "Definitions/SceneDefinition.h"
#include "Definitions/PrefabEntityDefinition.h"
#include "../Color.h"
#include "../ECS/EntityManager.h"
#include "../Resources/ResourceManager.h"
#include "../Systems/PhysicsSystem.h"
#include "../Sync/SceneData.h"

namespace DreamEngine::Core::GameSystem
{

using namespace DreamEngine::Core::ECS;
using namespace DreamEngine::Core::Resources;
using namespace DreamEngine::Core::Systems;
using namespace DreamEngine::Core::Sync;
using namespace DreamEngine::Core::GameSystem::Definitions;

class CORE_API Scene
{
   public:
    virtual ~Scene() = default;
    explicit Scene(std::string name) : m_pBackgroundColor(new Color{0, 0, 0}),
                                       m_pEntityManager(nullptr),
                                       m_pResourceManager(nullptr),
                                       m_pGlobalLight(new GlobalLight()),
                                       m_showCursor(false),
                                       m_name(std::move(name)) {}

    void* viewport = nullptr;
    [[nodiscard]] bool GetShowCursor() const;
    [[nodiscard]] Color* GetBackgroundColor() const;
    [[nodiscard]] EntityManager* GetEntityManager() const;
    [[nodiscard]] GlobalLight* GetGlobalLight();
    [[nodiscard]] Entity* GetMainCameraEntity() const;
    [[nodiscard]] SceneData* GetSceneData() const;
    virtual Camera& GetCamera();
    virtual bool GetIsFocused() const;
    virtual bool ChangeScene(std::string sceneName);
    bool GetMustRunScriptComponents() const;
    void SetMustRunScriptComponents(bool val);
    void SetShowCursor(bool showCursor);
    void SetMainCameraEntity(Entity* entity);

    void ApplyDefinition(const SceneDefinition& definition);
    
    // its ok for now, but must be moved to elsewhere
    int InstantiatePrefab(const char* resourceId, glm::vec3 position);
    int InstantiatePrefab(PrefabEntityDefinition& definition, glm::vec3 position, int parentId = -1);
    
    std::string GetName() const { return m_name; }

    virtual void Update(const float deltaTime);

    // TODO: Initialize
    //         read entities from binary dll and add to the memory pool
    virtual void Initialize();

    // TODO: Unload
    //         remove all entities from the memory pool
    virtual void Unload();

   protected:
    Color* m_pBackgroundColor;
    Camera m_camera;
    EntityManager* m_pEntityManager;
    ResourceManager* m_pResourceManager;
    GlobalLight* m_pGlobalLight;
    Entity* m_pMainCameraEntity = nullptr;
    SceneData* m_pSceneData = new SceneData();
    PhysicsSystem* m_pPhysicsSystem = nullptr;
    bool m_showCursor;
    bool m_mustRunManagedScripts = true;
    bool m_mustRecreateEntitiesInScriptEngine = false;
   private:
    std::string m_name;

    std::vector<Entity*> CreateEntities(const SceneDefinition& definition);
    void SetParentAndChildren(const SceneDefinition& definition, const std::vector<Entity*>& entities);
};
}  // namespace DreamEngine::Core::GameSystem
#endif