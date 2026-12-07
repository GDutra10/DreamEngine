#include "EntityManager.h"

#include "EntityMemoryPool.h"
#include "../Loggers/Logger.h"
#include "UI/UiManager.h"
#include "../Systems/AudioSystem.h"

using namespace DreamEngine::Core::ECS;

EntityManager::EntityManager(): m_totalEntities(0)
{
    // just initialize the pool
	EntityMemoryPool::Instance();
}

EntityManager::~EntityManager()
{
    for (Entity* entity : m_entities)
    {
        EntityMemoryPool::Instance().RemoveEntity(entity->GetId());
        delete entity;
    }

    for (Entity* entity : m_entitiesToAdd)
    {
        EntityMemoryPool::Instance().RemoveEntity(entity->GetId());
        delete entity;
    }
}

void EntityManager::Update()
{
    for (auto entity : m_entitiesToRemove)
    {
        const auto entityTag = EntityMemoryPool::Instance().GetTag(entity->GetId());
        m_entities.erase(std::remove(m_entities.begin(), m_entities.end(), entity), m_entities.end());

        std::vector<Entity*> entityVecMap = m_entityMap[entityTag];

        // if have more than one tag, remove the entity from the vector
        if (entityVecMap.size() > 1)
        {
            entityVecMap.erase(std::remove(entityVecMap.begin(), entityVecMap.end(), entity), entityVecMap.end());
            m_entityMap[entityTag] = entityVecMap;
        }
        else  // remove the tag in entity_map
            m_entityMap.erase(entityTag);

        DreamEngine::Core::Systems::AudioSystem::Instance().StopByEntity(entity->GetId());
        EntityMemoryPool::Instance().RemoveEntity(entity->GetId());

        delete entity;
    }

    for (auto entity : m_entitiesToAdd)
	{
		const auto entityTag = EntityMemoryPool::Instance().GetTag(entity->GetId());
		m_entities.push_back(entity);

		if (!m_entityMap.contains(entityTag))
			m_entityMap[entityTag] = std::vector<Entity*>();

		auto entityVecMap = m_entityMap[entityTag];
		entityVecMap.push_back(entity);
		m_entityMap[entityTag] = entityVecMap;
	}

	m_entitiesToAdd.clear();
    m_entitiesToRemove.clear();
}

Entity* EntityManager::AddEntity(const std::string& tag)
{
    const auto entityId = EntityMemoryPool::Instance().AddEntity(tag);
	const auto entity = new Entity(entityId);
    
    Loggers::Logger::LogTrace<EntityManager>("Adding entity with tag: " + tag + ", id: " + std::to_string(entityId));

	m_entitiesToAdd.push_back(entity);
	m_totalEntities++;

	return entity;
}

Entity* EntityManager::AddEntity(const std::string& tag, Entity* parent)
{
    Entity* entity = AddEntity(tag);

	ParentComponent& parentComponent = entity->GetComponent<ParentComponent>();
    parentComponent.has = true;
    parentComponent.parent = parent;

	ChildrenComponent& childrenComponent = parent->GetComponent<ChildrenComponent>();
    childrenComponent.has = true;
    childrenComponent.children.push_back(entity);

	return entity;
}

Entity* EntityManager::GetEntityById(size_t id, bool shouldLookEntitiesToAdd)
{
    auto it = std::find_if(
        m_entities.begin(), 
        m_entities.end(), 
        [id](const Entity* e)
        {
            return e->GetId() == id;
        });

    if (it != m_entities.end())
        return *it;

    if (shouldLookEntitiesToAdd)
    {
        auto it = std::find_if(
            m_entitiesToAdd.begin(),
            m_entitiesToAdd.end(), 
            [id](const Entity* e)
            { 
                return e->GetId() == id; 
            });

        if (it != m_entitiesToAdd.end())
            return *it;
    }

    return nullptr;
}

void EntityManager::RemoveEntity(Entity* entity)
{
    Loggers::Logger::LogTrace<EntityManager>("Removing entity with id: " + std::to_string(entity->GetId()));

    std::vector<Entity*> entitiesToRemove;

    const bool hasEntity = std::ranges::any_of(m_entitiesToRemove, [entity](Entity* e)
    {
        return e->GetIdentifier() == entity->GetIdentifier();
    });

    if (!hasEntity)
        entitiesToRemove.push_back(entity);

    AddChildToRemove(entity, entitiesToRemove);

	// remove entities
	for (Entity* entityToRemove : entitiesToRemove)
	{
        ParentComponent& parentComponent = entityToRemove->GetComponent<ParentComponent>();
        entityToRemove->GetComponent<ChildrenComponent>().children.clear();

	    if (parentComponent.parent != nullptr)
        {
            // remove from the parent children
            ChildrenComponent& parentChildrenComponent = parentComponent.parent->GetComponent<ChildrenComponent>();
            parentComponent.parent->GetComponent<ChildrenComponent>().children.erase(
                std::remove(parentChildrenComponent.children.begin(),
                            parentChildrenComponent.children.end(),
                            entityToRemove),
                parentComponent.parent->GetComponent<ChildrenComponent>().children.end());
            parentComponent.parent = nullptr;
        }

        m_entitiesToRemove.push_back(entityToRemove);
	}
    
    m_totalEntities = m_totalEntities - entitiesToRemove.size();
}

const std::vector<Entity*>& EntityManager::GetEntities() { return m_entities; }

const std::vector<Entity*>& EntityManager::GetEntities(const std::string& tag) { return m_entityMap[tag]; }

const std::map<std::string, std::vector<Entity*>>& EntityManager::GetEntityMap() { return m_entityMap; }

void EntityManager::Reset()
{
    for (Entity* entity : m_entities)
    {
        entity->GetName() = "";
        entity->GetTag() = "";

        // reset components
        entity->GetComponent<TransformComponent>().Reset();
        entity->GetComponent<CameraComponent>().Reset();
        entity->GetComponent<DirectionalLightComponent>().Reset();
        entity->GetComponent<MaterialComponent>().Reset();
        entity->GetComponent<MeshComponent>().Reset();
        entity->GetComponent<NativeScriptComponent>().Reset();
        entity->GetComponent<ScriptComponent>().Reset();
        entity->GetComponent<ColliderComponent>().Reset();
        entity->GetComponent<AudioEmitterComponent>().Reset();
        entity->GetComponent<AudioListenerComponent>().Reset();
        UiComponent& uiComponent = entity->GetComponent<UiComponent>();

        uiComponent.Reset();

        if (uiComponent.instance != nullptr)
        {
            UiManager::Destroy(uiComponent.instance);
            uiComponent.instance = nullptr;
        }

        RemoveEntity(entity);
    }
}

void EntityManager::AddChildToRemove(Entity* entity, std::vector<Entity*>& entitiesToRemove)
{
    ChildrenComponent& childrenComponent = entity->GetComponent<ChildrenComponent>();

    for (Entity* child : childrenComponent.children)
    {
        entitiesToRemove.push_back(child);

        AddChildToRemove(child, entitiesToRemove);
    }
}