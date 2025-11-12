#pragma once
#include "Scene.h"

class SceneManager {
public:
	static void AddScene(const std::string& name, sptr<Scene> scene);
	static void LoadScene(const std::string& name);
	static void LoadSceneAdditive(const std::string& name);
	static void UnloadAllScenes();
	static void UnloadScene(const std::string& name);
	static void Update(const float& deltaTime);
	static void Render();
	static void Shutdown();

private:
	static std::unordered_map<std::string, sptr<Scene>> s_scenes;
	static std::vector<sptr<Scene>> s_activeScenes;

};