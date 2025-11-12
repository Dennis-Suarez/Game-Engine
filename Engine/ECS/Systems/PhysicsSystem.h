#pragma once
#include "..\\ECSRegistry.h"
#include "..\\EngineComponents.h"
#include "..\\..\\Utils\Color.h"
#include "..\\..\\Utils\MathUtils.h"
#include <functional>
#include <unordered_set>
#include <map>

struct CollisionManifold
{
	Entity entity1;
	Entity entity2;

	Vec2 contact1;
	Vec2 contact2;

	Vec2 normal;
	float depth;

	uint32_t contactCount;
	bool occurred;
	CollisionManifold(const bool& occurred, const Entity& entity1, const Entity& entity2, const Vec2& normal, const float& depth, const Vec2& contact1 = { NAN, NAN }, Vec2 contact2 = { NAN, NAN }, uint32_t contactCount = 1)
		: occurred(occurred), entity1(entity1), entity2(entity2), normal(normal), depth(depth), contact1(contact1), contact2(contact2), contactCount(contactCount) {
	}
};

class PhysicsSystem : public System
{
public:
	//intializes the system, making sure it has the component data it needs
	virtual void Init(Registry& registry) override;

	//updtes the time remaining each frame
	void Update(Registry& registry, const float& deltTime);
#if DEBUGDRAW
	//renders all of the entities in the system
	void Render(Registry& registry, const Vec2& camera = { 0.0f, 0.0f });
#endif
public: 
	bool GetRenerContactPoints() const { return m_renderContactPoints; }
	void SetRenderContactPoints(const bool shouldRender) { m_renderContactPoints = shouldRender; }
	
	Color GetDebugColor() const { return m_debugColour; }
	void SetDebugColor(const Color& colour) { m_debugColour = colour; }

	Color GetStaticColor() const { return m_staticColour; }
	void SetStaticColor(const Color& colour) { m_staticColour = colour; }

	Color GetContactPointColor() const { return m_contactPointColour; }
	void SetContactPointColor(const Color& colour) { m_contactPointColour = colour; }
	 
	Vec2 GetGravity() const { return m_gravity; }
	void SetGravity(const Vec2& gravity) { m_gravity = gravity; }

	uint32_t GetIterations() const { return m_iterations; }
	void SetIterations(const uint32_t iterations) { m_iterations = Math::Clamp(iterations, 1U, 128U); }                 

	void SetCollisionCallback(std::function<bool(Entity&, Entity&)> callback) { m_collisionCallback = callback; }
	void SetTriggerCallback(std::function<bool(Entity&, Entity&)> callback) { m_triggerCallback = callback; }

	size_t GetCollisionCount() const { return m_collisions.size(); }
	CollisionManifold GetCollision(const uint32_t index) { return m_collisions[index]; }

	void AddInvalidLayers(const uint32_t layer1, const uint32_t layer2) {
		const uint32_t lower = layer1 <= layer2 ? layer1 : layer2;
		const uint32_t higher = layer1 > layer2 ? layer1 : layer2;

		m_invalidLayers.insert({ lower, higher });
	}

private:
	struct LayerHash {
		inline std::uint32_t operator()(const std::pair<uint32_t, uint32_t>& value) const {
			return (value.first * 48 + value.second); //48 is arbitrary just need a way to hash the two values
		}
	};

	void Step(Transform& trans, RigidBody& body, const float& deltaTime) const;

	void FinishFrame(RigidBody& body) const;

	void ProcessLayers(Registry& registry);
	void ProcessLayer(Registry& registry, const std::pair<uint32_t, uint32_t>& layer);

	CollisionManifold Collide(Entity& entity1, Entity& entity2, Registry& registry);

	void ResolveCollision(Registry& registry, CollisionManifold& collision);
	void ResolveCollisionRotationalAndFrictional(Registry& registry, CollisionManifold& collision, const float& body1InverseMass, const float& body2InverseMass);

	std::array<Vec2, 4> CalculateBoxVertices(const Vec2& position, const float rotation, const float width, const float height);

	float CalculateRotationalInertia(const RigidBody& body);



private:
	std::unordered_set<std::pair<uint32_t, uint32_t>, LayerHash> m_invalidLayers;
	std::function<bool(Entity&, Entity&)> m_collisionCallback;
	std::function<bool(Entity&, Entity&)> m_triggerCallback;
	
	std::vector<CollisionManifold> m_collisions = std::vector<CollisionManifold>();

	std::set<std::pair<uint32_t, uint32_t>> m_layersToProcess = std::set<std::pair<uint32_t, uint32_t>>();
	std::map<uint32_t, std::vector<Entity>> m_layersMap = std::map<uint32_t, std::vector<Entity>>();

	Color m_debugColour = Color::Green();
	Color m_staticColour = Color::Blue();
	Color m_contactPointColour = Color::Red();

	Vec2 m_gravity = { 0.0f, 0.0f };

	uint32_t m_iterations = 4;

	bool m_renderContactPoints = false;

	
};
