#pragma once
#include "../Definitions.h"
#include <vector>
#include "../../Utils/Vec.h"

class Registry;

//system is a base class that you inherit from to implement the systems you need
class System {
public:
	virtual void Init(Registry& ecs) = 0; 
	std::vector<Entity> m_entities;
	ComponentMask m_mask;
	void Insert(const Entity& entity){
		if (std::find(m_entities.begin(), m_entities.end(), entity) == m_entities.end()) m_entities.push_back(entity);
	}
	void Erase(const Entity& entity) {
		const std::vector<Entity>::iterator it = std::find(m_entities.begin(), m_entities.end(), entity);
		if (it != m_entities.end()) m_entities.erase(it);
	}
	void UpdateMask(const Entity& entity) {
		const std::vector<Entity>::iterator it = std::find(m_entities.begin(), m_entities.end(), entity);
		if (it != m_entities.end()) (*it).mask = entity.mask;
		
	}
	virtual void Update(Registry& ecs, float deltaTime) {};
	virtual void Render(Registry& ecs, const Vec2& camera = {0.0f, 0.0f}) {};


};