#include "App/app.h"
#include <iostream>
#include "Engine/Scenes/SceneManager.h"
#include "Test/TestScene.h"
#include "Test/PhysicsTestScene.h"


void Init() {
	//setup the window
	App& app = App::GetApp();
	app.SetupWindow({ 1024, 768 }, "Physics Test");

	SceneManager::AddScene("Test", std::make_shared<PhysicsTestScene>());

	SceneManager::LoadScene("Test");

}
void Update(const float deltaTime) {
	SceneManager::Update(deltaTime);
}

void Render() {
	SceneManager::Render();
}

void Shutdown() {
	SceneManager::Shutdown();
}