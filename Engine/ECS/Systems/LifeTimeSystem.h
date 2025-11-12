#pragma once
#include "..\\ECSRegistry.h"
#include "..\\EngineComponents.h"

//a system to automatically delete objects with limited lifetimes after they have existed for their entire lifetime

class LifeTimeSystem : public System {
public:
	//intializes the system, making sure it has the component data it needs
	virtual void Init(Registry& registry) override;

	//updtes the time remaining each frame
	void Update(Registry& registry, const float& deltTime);
};