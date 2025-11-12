#pragma once

#include "..\\Engine\Scenes\Scene.h"

class PhysicsTestScene : public Scene {
public:
	PhysicsTestScene();
	virtual ~PhysicsTestScene() override;

	virtual void InitScene() override;
	virtual void Update(const float deltaTime) override;
	virtual void Render() override;
	virtual void UnloadScene() override;

private:
	void CreateWalls();
	bool CollisionResponse(Entity entity1, Entity entity2);
	void PlayerControls();

private:
	Entity player;
	int numberOfBodies = 20;
	std::vector<Entity> bodies;
	std::array<Entity, 4> walls;
	Entity platform;
};