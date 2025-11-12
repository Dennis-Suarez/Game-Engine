#pragma once
#include "ComponentArray.h"
#include "System.h"
#include <queue>
#include <unordered_map>
#include <map>
#include <set>

//Registry Class, wraps a complete entity component system
class Registry {

public:
	Registry();
	~Registry() = default;

	//Creates and returns a new entity with a unique EntityID and no components
	Entity CreateEntity();

	//takes in an entity and destroys it, removing all of it's components and removing it from all systems
	void DestoryEntity(Entity& entity);

	template<typename T>
	T& AddComponent(Entity& entity);

	template<typename T>
	void RemoveComponent(Entity& entity);

	template<typename T>
	T& GetComponent(Entity& entity);

	template<typename T>
	bool HasComponent(Entity& entity);

	template<typename T>
	size_t GetComponentId();

	template<typename T>
	sptr<T> RegisterSystem();

	
	void DeleteQueuedEntities();

private:
	std::unordered_map<std::string, size_t> m_componentTypeIndices; 

	//queue to distribute entity ids whenever a new entity is created
	std::queue<EntityID> m_entityIdQueue; 

	//a vector to store each component array
	std::vector<sptr<BaseComponentArray>> m_componentArrays;

	//maps system naems and indices into pointers for each system, since we have to both search and iterate over this map is preferable
	//to unordered_map
	std::map<std::string, sptr<System>> m_systems;

	//entities to delete
	std::set<Entity> m_toDelete;

	//a counter for how many entities are still alive in this entity component system
	size_t m_liveEntities;

	//registers a new component, help function used when a component is aadded for the first time, creates the array to store that 
	// component
	template<typename T>
	void RegisterComponent();

	//help us access the pointer to the exact component array we want 
	template<typename T>
	sptr <ComponentArray<T>> GetComponentArray();

	//function that make sure every system is aware of every entity it should know about
	void EntityComponentMaskChanged(const Entity& entity);

};

template<typename T>
inline T& Registry::AddComponent(Entity& entity)
{
	const std::string componentName = typeid(T).name();

	if (m_componentTypeIndices.find(componentName) == m_componentTypeIndices.end())RegisterComponent<T>();

	const sptr<ComponentArray<T>> arr = GetComponentArray<T>();
	assert(arr != nullptr && "Trying to add a component to a component array that does not exist");

	entity.mask.set(m_componentTypeIndices[componentName]);
	EntityComponentMaskChanged(entity);

	return arr->InsertComponent(entity.id);
}

template<typename T>
inline void Registry::RemoveComponent(Entity& entity)
{
	const std::string componentName = typeid(T).name();

	assert(m_componentTypeIndices.find(componentName) != m_componentTypeIndices.end() && "Trying to remove a component that hasn't been registered");
	const sptr<ComponentArray<T>> arr = GetComponentArray<T>();
	assert(arr != nullptr && "Trying to remove a component from a component array that does not exist");

	arr->ExtractComponent(entity.id);

	entity.mask.reset(m_componentTypeIndices[componentName]);
	EntityComponentMaskChanged(entity);
}

template<typename T>
inline T& Registry::GetComponent(Entity& entity)
{
	const std::string componentName = typeid(T).name();

	assert(m_componentTypeIndices.find(componentName) != m_componentTypeIndices.end() && "Trying to get a component that hasn't been registered");
	const sptr<ComponentArray<T>> arr = GetComponentArray<T>();
	assert(arr != nullptr && "Trying to get a component from a component array that does not exist");

	return arr->RetriveComponent(entity.id);
}

template<typename T>
inline bool Registry::HasComponent(Entity& entity)
{
	const std::string componentName = typeid(T).name();
	
	const auto it = m_componentTypeIndices.find(componentName);
	if (it != m_componentTypeIndices.end() && entity.mask.test((*it).second))return true; 

	return false;
}

template<typename T>
inline size_t Registry::GetComponentId()
{
	const std::string componentName = typeid(T).name();

	if (m_componentTypeIndices.find(componentName) == m_componentTypeIndices.end())RegisterComponent<T>();


	return m_componentTypeIndices[componentName];
}

template<typename T>
inline sptr<T> Registry::RegisterSystem()
{
	const std::string systemName = typeid(T).name();
	if (m_systems.find(systemName) != m_systems.end()) return std::static_pointer_cast<T>(m_systems.at(systemName));

	const sptr<T> newSystem = std::make_shared<T>();
	m_systems[systemName] = newSystem;
	newSystem->Init(*this);
	return newSystem;

	
}


template<typename T>
inline void Registry::RegisterComponent()
{
	const std::string componentName = typeid(T).name();

	if (m_componentTypeIndices.find(componentName) != m_componentTypeIndices.end()) return;
	m_componentTypeIndices[componentName] = m_componentArrays.size();

	const sptr<ComponentArray<T>> newComponentArray = std::make_shared<ComponentArray<T>>();
	
	m_componentArrays.push_back(std::static_pointer_cast<BaseComponentArray>(newComponentArray));

}

template<typename T>
inline sptr<ComponentArray<T>> Registry::GetComponentArray()
{
	const std::string componentName = typeid(T).name();
	
	assert(m_componentTypeIndices.find(componentName) != m_componentTypeIndices.end() && "Trying to get a component array that does not exist");

	const sptr<BaseComponentArray> basePointer = m_componentArrays[m_componentTypeIndices[componentName]];

	return std::static_pointer_cast<ComponentArray<T>>(basePointer);
}
