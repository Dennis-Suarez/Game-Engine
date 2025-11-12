#include "PhysicsSystem.h"
#include "..//..//..//Utils/Collisions.h"

void PhysicsSystem::Init(Registry& registry)
{
    m_mask.set(registry.GetComponentId<RigidBody>());
    m_mask.set(registry.GetComponentId<Transform>());
}

void PhysicsSystem::Update(Registry& registry, const float& deltaTime)
{
    const float dt = deltaTime * 1000.0f;

    //divide the physics into sub steps to increase precision
    for (uint32_t i = 0; i < m_iterations; i++) {
        //clear the collisions list, and layers information
        m_collisions.clear();
        for (auto it = m_layersMap.begin(); it != m_layersMap.end(); it++) (*it).second.clear();
        m_layersToProcess.clear();

        //loop over all of the entities to do their movement step
        for (Entity entity : m_entities) {
            //get it's transform and rigid body
            Transform& trans = registry.GetComponent<Transform>(entity);
            RigidBody& body = registry.GetComponent<RigidBody>(entity);

            //do the movement step
            Step(trans, body, dt / (float)m_iterations);

            //add to their layer
            if (m_layersMap.find(body.layer) == m_layersMap.end()) m_layersMap[body.layer] = std::vector<Entity>();
            m_layersMap[body.layer].push_back(entity);
        }

        //loop over all of the collision layers to determine which ones need collision detection,
        // this doesn't improve time complexity but because there are less layers than
        //objects and not all layers are valid collisions it is less nested iterations overall
        for (auto it = m_layersMap.begin(); it != m_layersMap.end(); it++) {
            const uint32_t layer1 = (*it).first;
            for (auto it2 = m_layersMap.begin(); it2 != m_layersMap.end(); it2++) {
                const uint32_t layer2 = (*it2).first;

                const uint32_t lower = layer1 <= layer2 ? layer1 : layer2;
                const uint32_t higher = layer1 > layer2 ? layer1 : layer2;

                //if the layers shouldn't collide don't bother checking the collision
                if (m_invalidLayers.find({ lower, higher }) == m_invalidLayers.end()) m_layersToProcess.insert({ lower, higher });
            }
        }

        ProcessLayers(registry);

        //finally loop over all of the collisions to resolve them
        for (uint32_t i = 0; i < m_collisions.size(); i++) {
            ResolveCollision(registry, m_collisions[i]);
        }
    }

    //loop over all of the entities and reset their forces
    for (Entity entity : m_entities) {
        RigidBody& body = registry.GetComponent<RigidBody>(entity);
        FinishFrame(body);
    }

}
#if DEBUGDRAW
void PhysicsSystem::Render(Registry& registry, const Vec2& camera)
{
    App& app = App::GetApp();

    //go through each entity in the system
    for (Entity entity : m_entities) {
        const Transform& trans = registry.GetComponent<Transform>(entity);
        const RigidBody& body = registry.GetComponent<RigidBody>(entity);

        //if the body doesn't need to be rendered skip it to save time
        if (!body.debugDraw) continue;

        const Color colour = (body.isStatic) ? m_staticColour : m_debugColour;

        //otherwise render it based on the shape
        if (body.type == ShapeType::Circle) app.RenderCircle(trans.position, body.radius, Color::Transparent(), 1.0f, colour);
        else if (body.type  == ShapeType::Box) app.RenderQuad(trans.position, { body.width, body.height }, trans.rotation, Color::Transparent(), 1.0f, colour);
    }

    //guard case exit early if we don't want to render contact points
    if (!m_renderContactPoints) return;

    //otherwise render the contact points if their associated objects should also be rendered
    for (CollisionManifold& collision : m_collisions) {
        const RigidBody& body1 = registry.GetComponent<RigidBody>(collision.entity1);
        const RigidBody& body2 = registry.GetComponent<RigidBody>(collision.entity2);
        //guard case, if both objects aren't set to debug render, don't debug render them
        if (!body1.debugDraw && !body2.debugDraw) continue;

        //otherwise continue to render the contact point
        app.RenderQuad(collision.contact1, { 5.0f, 5.0f }, 0.0f, Color::Transparent(), 1.0f, m_contactPointColour);
        //if there's a second point render it too
        if (collision.contactCount == 2)  app.RenderQuad(collision.contact2, { 5.0f, 5.0f }, 0.0f, Color::Transparent(), 1.0f, m_contactPointColour);
    }
}
#endif
void PhysicsSystem::Step(Transform& trans, RigidBody& body, const float& deltaTime) const
{
    if (body.isStatic) return;
    if (!body.isKinematic) {
        const Vec2 acceleration = (body.force / body.mass) + m_gravity;
        body.linearVelocity += acceleration * deltaTime;
    }

    trans.position += body.linearVelocity*deltaTime;
    trans.rotation += body.angularVelocity * deltaTime;

}

void PhysicsSystem::FinishFrame(RigidBody& body) const
{
    body.force = { 0.0f, 0.0f };
}

void PhysicsSystem::ProcessLayers(Registry& registry)
{
    //TODO: further optimization, add a positional based broad phase
    for (const std::pair<uint32_t, uint32_t>& layer: m_layersToProcess)
    {
        ProcessLayer(registry, layer);
    }
}

void PhysicsSystem::ProcessLayer(Registry& registry, const std::pair<uint32_t, uint32_t>& layer)
{
    for (size_t i = 0; i < m_layersMap[layer.first].size(); i++) {
        Entity entity1 = m_layersMap[layer.first][i];
        for (size_t j = 0; j < m_layersMap[layer.second].size(); j++) {
            Entity entity2 = m_layersMap[layer.second][j];

            CollisionManifold collision = Collide(entity1, entity2, registry);

            if (collision.occurred)
            {
                m_collisions.push_back(collision);
            }
        }
    }
}

CollisionManifold PhysicsSystem::Collide(Entity& entity1, Entity& entity2, Registry& registry)
{
    Transform& trans1 = registry.GetComponent<Transform>(entity1);
    RigidBody& body1 = registry.GetComponent<RigidBody>(entity1);
    Transform& trans2 = registry.GetComponent<Transform>(entity2);
    RigidBody& body2 = registry.GetComponent<RigidBody>(entity2);

    CollisionManifold collision = CollisionManifold(false, entity1, entity2, Vec2(NAN, NAN), 0.0f);

    //if either are both static or triggers then don't bother actually checking a collision
    const bool entity1StaticOrTrigger = body1.isStatic || body1.isTrigger;
    const bool entity2StaticOrTrigger = body2.isStatic || body2.isTrigger;
    if (entity1StaticOrTrigger && entity2StaticOrTrigger) return collision;

    //if the first object is a circle
    if (body1.type == ShapeType::Circle) {
        //and the second is also a circle
        if (body2.type == ShapeType::Circle) {
            collision.occurred = Collisions::CircleCircle(trans1.position, body1.radius, trans2.position, body2.radius, collision.normal, collision.depth);
            //if there was a collision find the contact point
            if (collision.occurred) {
                collision.contact1 = Collisions::FindContactPoint(trans1.position, body1.radius, trans2.position);
            }
        }
        //or the second is box
        else if (body2.type == ShapeType::Box) {
            const std::array<Vec2, 4> box = CalculateBoxVertices(trans2.position, trans2.rotation, body2.width, body2.height);
            collision.occurred = Collisions::CirclePolygon(trans1.position, body1.radius, trans2.position, box, collision.normal, collision.depth);
            //if there was collision find the contact point
            if (collision.occurred) {
                collision.contact1 = Collisions::FindContactPoint(trans1.position, box);
            }
        }
    }

    //if the first object is a box
    else if (body1.type == ShapeType::Box) {
        //and the second is a circle
        if (body2.type == ShapeType::Circle) {
            const std::array<Vec2, 4> box = CalculateBoxVertices(trans1.position, trans1.rotation, body1.width, body1.height);
            collision.occurred = Collisions::CirclePolygon(trans2.position, body2.radius, trans1.position, box, collision.normal, collision.depth);
            //in this case the normal will be facing the opposite direction so just invert it 
            collision.normal *= -1.0f;
            //if there was a collision find the contact point
            if (collision.occurred) {
                collision.contact1 = Collisions::FindContactPoint(trans2.position, box);
            }
        }

        //of the second is also a box
        else if (body2.type == ShapeType::Box) {
            const std::array<Vec2, 4> box1 = CalculateBoxVertices(trans1.position, trans1.rotation, body1.width, body1.height);
            const std::array<Vec2, 4> box2 = CalculateBoxVertices(trans2.position, trans2.rotation, body2.width, body2.height);
            collision.occurred = Collisions::PolygonPolygon(trans1.position, box1, trans2.position, box2, collision.normal, collision.depth);
            //if there was a collision find the contact points(s)
            if (collision.occurred) {
                collision.contactCount = Collisions::FindContactPoints(box1, box2, collision.contact1, collision.contact2);
            }
        }
    }

    //check if the collision did occur and either of the bodies were trigger and use the trigger callback if they were
    if (collision.occurred && (body1.isTrigger || body2.isTrigger)) {
        if (m_triggerCallback != nullptr) m_triggerCallback(entity1, entity2);
        collision.occurred = false; //we don't resolve collisions for triggers
    }

    //otherwise if the collision occurred, check the collision callback, to see if we should cancel resolving it (might be used in some cases
    //like a platformer where the player should be able to jump through a platform but still land on it, thus cancelling the resolution when the player
    //is moving up) 
    else if (collision.occurred && m_collisionCallback != nullptr) collision.occurred = m_collisionCallback(entity1, entity2);

    return collision;
}

void PhysicsSystem::ResolveCollision(Registry& registry, CollisionManifold& collision)
{
    Transform& trans1 = registry.GetComponent<Transform>(collision.entity1);
    RigidBody& body1 = registry.GetComponent<RigidBody>(collision.entity1);
    Transform& trans2 = registry.GetComponent<Transform>(collision.entity2);
    RigidBody& body2 = registry.GetComponent<RigidBody>(collision.entity2);

    //calculate the inverse masses
    float body1InverseMass = (1.0f / body1.mass);
    float body2InverseMass = (1.0f / body2.mass);

    //move the shapes out of each other and adjust inverse mass for static objects
    if (body1.isStatic) {
        trans2.position += collision.normal * collision.depth;
        body1InverseMass = 0.0f;
    }
    else if (body2.isStatic) {
        trans1.position += (collision.normal * -1) * collision.depth;
        body2InverseMass = 0.0f;
    }
    else {
        trans1.position += (collision.normal * -1) * (collision.depth / 2.0f);
        trans2.position += collision.normal * (collision.depth / 2.0f);
    }

    ResolveCollisionRotationalAndFrictional(registry, collision, body1InverseMass, body2InverseMass);
}

void PhysicsSystem::ResolveCollisionRotationalAndFrictional(Registry& registry, CollisionManifold& collision, const float& body1InverseMass, const float& body2InverseMass)
{
    Transform& trans1 = registry.GetComponent<Transform>(collision.entity1);
    RigidBody& body1 = registry.GetComponent<RigidBody>(collision.entity1);
    Transform& trans2 = registry.GetComponent<Transform>(collision.entity2);
    RigidBody& body2 = registry.GetComponent<RigidBody>(collision.entity2);

    Vec2 contacts[2] = { collision.contact1, collision.contact2 };
    Vec2 impulses[2] = { Vec2(0.0f, 0.0f), Vec2(0.0f, 0.0f) };
    Vec2 r1s[2] = { Vec2(0.0f, 0.0f), Vec2(0.0f, 0.0f) };
    Vec2 r2s[2] = { Vec2(0.0f, 0.0f), Vec2(0.0f, 0.0f) };
    Vec2 r1Normals[2] = { Vec2(0.0f, 0.0f), Vec2(0.0f, 0.0f) };
    Vec2 r2Normals[2] = { Vec2(0.0f, 0.0f), Vec2(0.0f, 0.0f) };
    float js[2] = { 0.0f, 0.0f };
    Vec2 frictionImpulses[2] = { Vec2(0.0f, 0.0f), Vec2(0.0f, 0.0f) };

    const float e = (std::min)(body1.restitution, body2.restitution);

    //get the inverse inertia of both bodies
    const float body1InverseInertia = body1.isStatic ? 0.0f : 1.0f / CalculateRotationalInertia(body1);
    const float body2InverseInertia = body2.isStatic ? 0.0f : 1.0f / CalculateRotationalInertia(body2);

    //get the average friction of the two bodies (not 100% realistic but good enough and means no need to implement any sort of friction lookup table)
    const float staticFriction = (body1.staticFriction + body2.staticFriction) * 0.5f;
    const float dynamicFriction = (body1.dynamicFriction + body2.dynamicFriction) * 0.5f;

    for (uint32_t i = 0; i < collision.contactCount; i++) {
        r1s[i] = contacts[i] - trans1.position;
        r2s[i] = contacts[i] - trans2.position;

        r1Normals[i] = Vec2(-r1s[i].y, r1s[i].x);
        r2Normals[i] = Vec2(-r2s[i].y, r2s[i].x);
        
        //represent each body's angular velocity as a linear velocity
        const Vec2 angularAsLinear1 = r1Normals[i] * body1.angularVelocity;
        const Vec2 angularAsLinear2 = r2Normals[i] * body2.angularVelocity;

        const Vec2 relativeVelocity = (body2.linearVelocity + angularAsLinear2) - (body1.linearVelocity + angularAsLinear1);
         
        const float contactVelocityMag = Math::Dot(relativeVelocity, collision.normal);

        //if their velocities are already going to resolve the collision skip the rest of the steps for this contact point
        if (contactVelocityMag > 0.0f) continue;

        //r normal dot collision normal
        const float r1NdotCN = Math::Dot(r1Normals[i], collision.normal);
        const float r2NdotCN = Math::Dot(r2Normals[i], collision.normal);

        //calculate j
        float jDenominator = (body1InverseMass + body2InverseMass) + ((r1NdotCN * r1NdotCN) * body1InverseInertia) + ((r2NdotCN * r2NdotCN) * body2InverseInertia);
        js[i] = (-(1.0f + e) * contactVelocityMag) / jDenominator;
        //divide j by the number of contact points to account for the fact that two contact point collisions don't have 
        // any more force than a single contact point collision does
        js[i] /= (float)collision.contactCount;

        //save the impulse
        impulses[i] = js[i] * collision.normal;

    }

    for (uint32_t i = 0; i < collision.contactCount; i++) {
        const Vec2 impulse = impulses[i];

        //if body 1 isn't kinematic add impulse
        if (!body1.isKinematic) {
            body1.linearVelocity -= impulse * body1InverseMass;
            if (!body1.lockRotation) body1.angularVelocity -= Math::Cross(r1s[i], impulse) * body1InverseInertia;
        }
        //if body 2 isn't kinematic add impulse
        if (!body2.isKinematic) {
            body2.linearVelocity += impulse * body2InverseMass;
            if (!body2.lockRotation) body2.angularVelocity += Math::Cross(r2s[i], impulse) * body2InverseInertia;
        }
    }


    for (uint32_t i = 0; i < collision.contactCount; i++) {

        //represent each body's angular velocity as a linear velocity
        const Vec2 angularAsLinear1 = r1Normals[i] * body1.angularVelocity;
        const Vec2 angularAsLinear2 = r2Normals[i] * body2.angularVelocity;

        const Vec2 relativeVelocity = (body2.linearVelocity + angularAsLinear2) - (body1.linearVelocity + angularAsLinear1);
        
        //get the tangent vector to the normal and relative velocity
        Vec2 tangent = relativeVelocity - (Math::Dot(relativeVelocity, collision.normal) * collision.normal);
        //if the tangent vector is zero there is no friction for this contact point so just skip it
        if (Math::CloseEnoughToBeEqual(tangent, Vec2(0.0f, 0.0f), 0.0005f)) continue;
        //otherwise make sure it's normalized
        Math::Normalize(tangent);

        //r normal dot collision tangent
        const float r1NdotCT = Math::Dot(r1Normals[i], tangent);
        const float r2NdotCT = Math::Dot(r2Normals[i], tangent);

        //calculate j
        const float jDenominator = (body1InverseMass + body2InverseMass) + ((r1NdotCT * r1NdotCT) * body1InverseInertia) + ((r2NdotCT * r2NdotCT) * body2InverseInertia);
        float jTangent = -Math::Dot(relativeVelocity, tangent) / jDenominator;
        //divide j by the number of contact points to account for the fact that two contact point collisions don't have any more force than a single contact point collision does
        jTangent /= (float)collision.contactCount;

        //save the impulse for the friction, applying coulomb's law limiting friction
        if (std::abs(jTangent) <= js[i] * staticFriction) {
            frictionImpulses[i] = jTangent * tangent;
        }
        else {
            frictionImpulses[i] = -js[i] * tangent * dynamicFriction;
        }
    }

    //and once again we'll apply all of the friction impulses
    for (uint32_t i = 0; i < collision.contactCount; i++) {
        const Vec2 impulse = frictionImpulses[i];

        //if body 1 isn't kinematic add impulse
        if (!body1.isKinematic) {
            body1.linearVelocity -= impulse * body1InverseMass;
            if (!body1.lockRotation) body1.angularVelocity -= Math::Cross(r1s[i], impulse) * body1InverseInertia;
        }
        //if body 2 isn't kinematic add impulse
        if (!body2.isKinematic) {
            body2.linearVelocity += impulse * body2InverseMass;
            if (!body2.lockRotation) body2.angularVelocity += Math::Cross(r2s[i], impulse) * body2InverseInertia;
        }
    }



}

std::array<Vec2, 4> PhysicsSystem::CalculateBoxVertices(const Vec2& position, const float rotation, const float width, const float height)
{
    const std::array<Vec2, 4> vertices = {
        position + Math::Rotated(Vec2(-width / 2,height / 2),rotation),
        position + Math::Rotated(Vec2(width / 2,height / 2),rotation),
        position + Math::Rotated(Vec2(width / 2,-height / 2),rotation),
        position + Math::Rotated(Vec2(-width / 2,-height / 2),rotation) };

    return vertices;
}

float PhysicsSystem::CalculateRotationalInertia(const RigidBody& body)
{
    if (body.type == ShapeType::Circle) {
        return(1.0f / 2.0f) * body.mass * body.radius * body.radius; //1/2mass * r^2
    }

    if (body.type == ShapeType::Box) {
        return(1.0f / 12.0f) * body.mass * (body.width * body.width + body.height * body.height); //1/12mass * (w^2 + h^2)
    }
    return (std::numeric_limits<float>::max)();
}
