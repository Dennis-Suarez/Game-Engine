#include "Scene.h"

Scene::Scene()
    : m_sceneRegistry(Registry()), m_cameraPosition(Vec2())
{
    m_lifetimeSystem = m_sceneRegistry.RegisterSystem<LifeTimeSystem>();
    m_physicsSystem = m_sceneRegistry.RegisterSystem<PhysicsSystem>();


}

Scene::~Scene()
{
    UnloadScene();
}

Entity Scene::CreateEntity()
{
    return m_sceneRegistry.CreateEntity();
}

void Scene::DestroyEntity(Entity& entity)
{
    m_sceneRegistry.DestoryEntity(entity);
}

void Scene::UnloadScene()
{
    FrameEnd();

}

void Scene::Update(const float deltaTime)
{
    m_physicsSystem->Update(m_sceneRegistry, deltaTime);
    m_lifetimeSystem->Update(m_sceneRegistry, deltaTime);
}

void Scene::Render()
{
#if DEBUGDRAW
    m_physicsSystem->Render(m_sceneRegistry, m_cameraPosition);
#endif
}

void Scene::FrameEnd()
{
    m_sceneRegistry.DeleteQueuedEntities();
}
