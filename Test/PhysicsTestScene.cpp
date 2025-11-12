#include "PhysicsTestScene.h"

PhysicsTestScene::PhysicsTestScene()
	: Scene(), bodies(std::vector<Entity>())
{
}

PhysicsTestScene::~PhysicsTestScene()
{
	UnloadScene();
}


void PhysicsTestScene::InitScene()
{
	m_physicsSystem->SetGravity({ 0.0f, 0.0005f });
	m_physicsSystem->SetRenderContactPoints(true);
	m_physicsSystem->SetCollisionCallback([this](Entity entity1, Entity entity2) { return CollisionResponse(entity1, entity2);});
	m_physicsSystem->SetIterations(4);

	//layer 0 player, 1 platform and walls, 2 other bodies
	m_physicsSystem->AddInvalidLayers(1, 1); //don't bother checking the walls or platform against each other

	CreateWalls();

	App& app = App::GetApp();
	const float width = app.GetWindowWidth();
	const float height = app.GetWindowHeight();
	const float centerX = 0.5f * width;
	const float centerY = 0.5f * height;

	//player
	{
		player = CreateEntity();

		Transform& trans = AddComponent<Transform>(player);
		trans.position = { Math::RandRange(100.0f, 900.0f), Math::RandRange(50.0f, 700.0f) };
		trans.scale = { 0.25f, 0.25f };

		RigidBody& rigidBody = AddComponent<RigidBody>(player);
		rigidBody.type = ShapeType::Box;
		rigidBody.width = 40.0f;
		rigidBody.height = 40.0f;
#if DEBUGDRAW
		rigidBody.debugDraw = true;
#endif
		rigidBody.layer = 0;
	}

	//platform
	{
		platform = CreateEntity();

		Transform& trans = AddComponent<Transform>(platform);
		trans.position = { 512.0f, 384.0f };
		trans.rotation = M_PI / 8.0f;

		RigidBody& rigidBody = AddComponent<RigidBody>(platform);
		rigidBody.type = ShapeType::Box;
		rigidBody.width = 300.0f;
		rigidBody.height = 50.0f;
#if DEBUGDRAW
		rigidBody.debugDraw = true;
#endif
		rigidBody.isStatic = true;
		rigidBody.layer = 1;
	}

	//optimization reverse the bodies space in the vector so it doesn't resize any more than once
	bodies.reserve(static_cast<size_t>(numberOfBodies));

	//other bodies
	for (int i = 0; i < numberOfBodies; i++) {
		Entity entity = CreateEntity();

		Transform& trans = AddComponent<Transform>(entity);
		trans.position = { Math::RandRange(100.0f, 900.0f), Math::RandRange(50.0f, 700.0f) };
		trans.scale = { 0.25f, 0.25f };
		trans.rotation = Math::RandRange(0.0f, 2.0f * M_PI);

		RigidBody& rigidBody = AddComponent<RigidBody>(entity);
		rigidBody.type = ShapeType::Box;
		rigidBody.width = 20;
		rigidBody.height = 30;
#if DEBUGDRAW
		rigidBody.debugDraw = true;
#endif
		rigidBody.layer = 2;

		bodies.push_back(entity);
	}
}

void PhysicsTestScene::Update(const float deltaTime)
{
	PlayerControls();
	
	Scene::Update(deltaTime);
}

void PhysicsTestScene::Render()
{
	Scene::Render();
}

void PhysicsTestScene::UnloadScene()
{
	DestroyEntity(player);
	DestroyEntity(platform);
	for (size_t i = 0; i < bodies.size(); i++) {
		DestroyEntity(bodies[i]);
	}
	bodies.clear();
	for (size_t i = 0; i < walls.size(); i++) {
		DestroyEntity(walls[i]);
	}
	//because walls is an array we can't clear it
}

void PhysicsTestScene::CreateWalls()
{
	App& app = App::GetApp();
	const float width = app.GetWindowWidth();
	const float height = app.GetWindowHeight();

	//0 - top, 1 - bottom, 2 - right, 3 - left
	const std::array<Vec2, 4> positions = {
		Vec2(0.5f * width, -150.0f),
		Vec2(0.5f * width, height + 75.0f), //place the bottom wall a little above the bottom of the screen
		Vec2(width + 150.1f, 0.5f * height),
		Vec2(-150.1f, 0.5f * height)
	};

	const std::array<Vec2, 4> sizes = {
		Vec2(2.0f * width, 300.0f),
		Vec2(2.0f * width, 300.0f),
		Vec2(300.0f, 2.0f * height),
		 Vec2(300.0f, 2.0f * height)
	};

	for (size_t i = 0; i < walls.size(); i++) {
		walls[i] = CreateEntity();

		Transform& trans = AddComponent<Transform>(walls[i]);
		trans.position = positions[i];

		RigidBody& body = AddComponent<RigidBody>(walls[i]);
		body.type = ShapeType::Box;
		body.isStatic = true;
		body.width = sizes[i].x;
		body.height = sizes[i].y;
		body.layer = 0;
#if DEBUGDRAW
		body.debugDraw = true;
#endif
		body.layer = 1;
	}
}

bool PhysicsTestScene::CollisionResponse(Entity entity1, Entity entity2)
{
	//if the colliding objects are the player and the platform
	if (entity1 == player && entity2 == platform || entity2 == player && entity1 == platform) {
		RigidBody& playerBody = m_sceneRegistry.GetComponent<RigidBody>(player);
		//if the player is moving upwards do not resolve the collision
		if (playerBody.linearVelocity.y < 0.0f) return false;
	}

	return true;
}

void PhysicsTestScene::PlayerControls()
{
	RigidBody& playerBody = GetComponent<RigidBody>(player);

	Vec2 force = Vec2();
	if (Input::GetKey(KeyCode::D))
	{
		force.x += 1.0f;
	}
	if (Input::GetKey(KeyCode::A))
	{
		force.x -= 1.0f;
	}
	if (Input::GetKey(KeyCode::S))
	{
		force.y += 1.0f;
	}
	if (Input::GetKey(KeyCode::W))
	{
		force.y -= 1.0f;
	}
	Math::Normalize(force);
	playerBody.force = force * 0.001f;
}
