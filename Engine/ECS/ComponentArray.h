#pragma once
#include "..\\Definitions.h"
#include <array>
#include <assert.h>

class BaseComponentArray
{
public:
	virtual ~BaseComponentArray() = default;
	virtual void EntityDestroyed(EntityID entity) = 0;
};

template<typename T>
class ComponentArray : public BaseComponentArray
{
	//a component array, acts as a "bucket" which stores every instance of a component of the same type together for efficient memory access

public:
	ComponentArray() {
		for (size_t i = 0; i < m_indices.size(); i++) m_indices[i] = INVALID_ENTITY;
		m_size = 0;
	}


	T& InsertComponent(EntityID& entity) {
		assert(entity != INVALID_ENTITY && "Trying to add component to invalid entity");
		assert(m_indices[entity] >= m_size && "Trying to add component to an entity that already has this component");

		const size_t index = m_size;
		m_indices[entity] = index;
		m_data[index] = T();
		m_size++;
		return m_data[index];
	}

	T& RetriveComponent(EntityID& entity) {
		assert(entity != INVALID_ENTITY && "Trying to retrive a component from an invalid entity");
		assert(m_indices[entity] < m_size && "Trying to retrive a component from an entity that dosent have this component");
		
		return m_data[m_indices[entity]];
	}

	void ExtractComponent(EntityID& entity) {
		assert(entity != INVALID_ENTITY && "Trying to remove a component from an invalid entity");
		assert(m_indices[entity] < m_size && "Trying to remove a component from an entity that dosent have this component");

		const size_t index = m_indices[entity];
		const size_t lastIndex = m_size -1;
		m_data[index] = m_data[lastIndex];
		m_indices.at(std::distance(m_indices.begin(), std::find(m_indices.begin(), m_indices.end(), lastIndex))) = index;
		m_size--;

		m_indices[entity] = INVALID_ENTITY;
	}

	void EntityDestroyed(EntityID entity) override {
		if (entity < INVALID_ENTITY && m_indices[entity] >= m_size && m_indices[entity] != INVALID_ENTITY ) ExtractComponent(entity);
	}
	


private:
	std::array<T, MAX_ENTITIES> m_data;
	std::array<size_t, MAX_ENTITIES> m_indices; 
	
	

	//Tracks how many active components are stored in the data array
	size_t m_size;
};

