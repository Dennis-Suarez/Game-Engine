#pragma once
#include "..\\Definitions.h"
#include "..\\..\\Utils\Vec.h"
#include "..\\..\\App\app.h"
#include "..\\..\\Utils\Color.h"

struct Transform
{
	
	sptr<Transform> parent = nullptr;
	Vec2 position = { 0.0f, 0.0f };
	Vec2 scale = { 1.0f, 1.0f };
	float rotation = 0.0f;
};

struct SpriteRenderer
{
	sptr<Sprite> sprite = nullptr;
	int drawOrder = 0;
	bool considserCamera = true;
	bool active = true;
};

struct TextRenderer
{
	std::string text;
	Color color = Color::White();
	int drawOrder = 0;
	uint32_t size = 11U;
	bool considerCamera = true;
};

struct LifeTime
{
	float timeLeft = 60.0f;
};

struct RigidBody {
	Vec2 linearVelocity = { 0.0f, 0.0f };
	Vec2 force = { 0.0f, 0.0f };

	float angularVelocity = 0.0f;
	float density = 1.0f;
	float mass = 1.0f;
	float restitution = 0.5f;

	float staticFriction = 0.6f;
	float dynamicFriction = 0.4f;

	//further optimization: find a way of storing only the data needed for the actual shape type
	float radius = 1.0f;
	float width = 1.0f;
	float height = 1.0f;

	ShapeType type = ShapeType::Circle;
	uint32_t layer = 0;

	bool lockRotation = false;
	bool isKinematic = false;
	bool isTrigger = false;
	bool isStatic = false;

# if DEBUGDRAW
	bool debugDraw = false;
#endif
};