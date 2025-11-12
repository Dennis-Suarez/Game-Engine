#pragma once
#include "..//Engine/Scenes/Scene.h"

class TestScene : public Scene {
public:
	TestScene();
	virtual ~TestScene() override;

	virtual void InitScene() override;
	virtual void Update(const float deltaTime) override;
	virtual void Render() override;
	virtual void UnloadScene() override;

private:
	Vec2 circPos = { 50.0f, 50.0f };
	float circSpeed = 500.0f;
	Sprite* sprite = nullptr;
	SFX* sfx = nullptr;

};