#include "ECSRegistry.h"

Registry::Registry() : m_liveEntities(0), m_componentArrays(std::vector<sptr<BaseComponentArray>>()),
m_componentTypeIndices(std::unordered_map<std::string, size_t>()), m_systems(std::map<std::string, sptr<System>>()),
m_toDelete(std::set<Entity>())
{
	for (EntityID i = 0; i < MAX_ENTITIES; i++) {
		m_entityIdQueue.push(i);
	}
}

Entity Registry::CreateEntity()
{
	//if there is no more room for entites exit with an error
	assert(m_liveEntities < MAX_ENTITIES && "Trying to create more entities than the maximum allowed");

	//otherwise take an id from the queue
	const EntityID id = m_entityIdQueue.front();
	m_entityIdQueue.pop();
	m_liveEntities++;

	return Entity(id);
}

void Registry::DestoryEntity(Entity& entity)
{
	m_toDelete.insert(entity);
}

void Registry::DeleteQueuedEntities()
{
	for (Entity entity : m_toDelete) {
		//if the id is valid put it at the back of the queue
		if (entity.id != INVALID_ENTITY) {
			m_entityIdQueue.push(entity.id);
			m_liveEntities--;
		}
		//loop through all of the systems and remove this entity (erase should do nothing if the entity isn't in the system)
		for (const std::pair<std::string, sptr<System>> systemAndType : m_systems)
		{
			systemAndType.second->Erase(entity);
		}
		for (size_t i = 0; i < m_componentArrays.size(); i++)
		{
			m_componentArrays[i]->EntityDestroyed(entity.id);
			
		}
		entity.mask.reset();
	}
	m_toDelete.clear();
}

void Registry::EntityComponentMaskChanged(const Entity& entity)
{
	for (const std::pair<std::string,sptr<System>>& systemAndType:m_systems)
	{
		const sptr<System> system = systemAndType.second;
		
		if ((entity.mask & system->m_mask) == system->m_mask)system->Insert(entity);
		else system->Erase(entity);

		system->UpdateMask(entity);
	}
}
