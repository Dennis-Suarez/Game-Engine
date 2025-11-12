#include "LifeTimeSystem.h"

void LifeTimeSystem::Init(Registry& registry)
{
	m_mask.set(registry.GetComponentId<LifeTime>());
}

void LifeTimeSystem::Update(Registry& registry, const float& deltaTime)
{
	for (Entity& entity : m_entities) {
		LifeTime& time = registry.GetComponent<LifeTime>(entity);
		time.timeLeft -= deltaTime;

		if (time.timeLeft <= 0.0f)registry.DestoryEntity(entity);
	}
}
