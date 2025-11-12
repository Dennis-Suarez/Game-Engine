#pragma once
#include "..//ECS//ECSRegistry.h"
#include "..//ECS//Systems/LifeTimeSystem.h"
#include "..//ECS//Systems/PhysicsSystem.h"

//class to represent a single scene like a menu or level, should e overloaded by child classes that contain actual entities and custom systems a given scene needs

class Scene {
public:
	Scene();
	virtual ~Scene();

	//Entity Management
	//creates a new entity with no components and returns it's struct
	Entity CreateEntity();
	//takes in an entity and destroys it
	void DestroyEntity(Entity& entity);

	//Component Management
	//Add a component to the specified entity
	template<typename T>
	T& AddComponent(Entity& entity) { return m_sceneRegistry.AddComponent<T>(entity); }

	//remove the specifed component from the specified entity
	template<typename T>
	void RemoveComponent(Entity& entity) { m_sceneRegistry.RemoveComponent<T>(entity); }

	//get the specified component from the specified entity
	template<typename T>
	T& GetComponent(Entity& entity) { return m_sceneRegistry.GetComponent<T>(entity); }

	//get whether or not the specified entit yhas the specified component
	template<typename T>
	bool HasComponent(Entity& entity) { return m_sceneRegistry.HasComponent<T>(entity); }

	//Initialization and Cleanup
	//virtual InitScene function to be overloaded by child classes to load a scene
	virtual void InitScene() {};
	//virtual unload function to be overloaded by child classes to clean up all fo the data in a scene
	virtual void UnloadScene();

	/*updte, called once a frame with the time that has passed since the last frame in milliseconds
	can be overlaoded to support custom update logic in individual child class scenes
	*/
	virtual void Update(const float deltaTime);

	/* render, called once a frame to render al lof the sprites and ojbects in a scene
	 can e overloaded to support custom rendering logic in individual child claass scenes
	 */
	virtual void Render();

	//frame end is called once after update, used to delete all of the entities that have been queed for deletion
	void FrameEnd();
	//camera controls
	void SetCameraPosition(const Vec2& newPosition) { m_cameraPosition = newPosition; }
	const Vec2& GetCameraPosition() const { return m_cameraPosition; }

protected:
	Registry m_sceneRegistry;
	sptr<LifeTimeSystem> m_lifetimeSystem;
	sptr<PhysicsSystem> m_physicsSystem;
	Vec2 m_cameraPosition;

};