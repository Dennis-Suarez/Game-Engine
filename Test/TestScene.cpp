#include "TestScene.h"
#include <iostream>

TestScene::TestScene()
	: Scene()
{

}

TestScene::~TestScene()
{
}

void TestScene::InitScene()
{
	std::cout << "start up \n";
	sprite = new Sprite(".\\assets\\expolsion.bmp", 6, 1);
	std::vector<std::string> soundsEffects;
	for (int i = 1; i <= 3; i++) {
		soundsEffects.push_back(".\\assets\\Expolsion\\Expolsion" + std::to_string(i) + ".wav");
	}
	sfx = new SFX(soundsEffects);
	sfx->SetVolumeRange(40.0f, 45.0f);
	sfx->SetSemitonesRange(-4, 4);


	sprite->setPosition({ 400.0f, 300.0f });
	sprite->CreateAnimation(0, 1.0f / 8.0f, { 0,1,2,3,4,5 });
	sprite->SetAnimation(0);
}

void TestScene::Update(const float deltaTime)
{
	std::cout << std::fixed << deltaTime << "\n";
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W)) {
		circPos += Vec2(0.0f, -1.0f) * deltaTime * circSpeed;

	}
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S)) {
		circPos += Vec2(0.0f, 1.0f) * deltaTime * circSpeed;
	}
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) {
		circPos += Vec2(-1.0f, 0.0f) * deltaTime * circSpeed;
	}
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) {
		circPos += Vec2(1.0f, 0.0f) * deltaTime * circSpeed;
	}
	sprite->Update(deltaTime);
	if (Input::GetMouseButtonDown(MouseButton::Left)) {
		sfx->Play();
	}

}

void TestScene::Render()
{
	App& app = App::GetApp();

	app.RenderCircle(circPos, 25.0f);
	app.RenderQuad({ 0.0f, 0.0f }, { 100, 100 }, 0.0f, Color::Red());
	app.RenderQuad({ 100.0f, 100.0f }, { 100, 100 }, 0.0f, Color::White());
	app.RenderLine({ 110.0f, 110.0f }, { 220.0f, 220.0f }, Color::Red());
	app.RenderText("Test 123", { 250.0f, 250.0f }, 25);
	sprite->Draw();
}

void TestScene::UnloadScene()
{
	std::cout << "shut down";
	
	delete sprite;
	delete sfx;
}
