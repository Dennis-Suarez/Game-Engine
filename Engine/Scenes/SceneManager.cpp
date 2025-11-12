#include "SceneManager.h"

std::unordered_map<std::string, sptr<Scene>> SceneManager::s_scenes = std::unordered_map<std::string, sptr<Scene>>();
std::vector<sptr<Scene>> SceneManager::s_activeScenes = std::vector<sptr<Scene>>();

void SceneManager::AddScene(const std::string& name, sptr<Scene> scene)
{
	if (s_scenes.find(name) == s_scenes.end()) {
		s_scenes[name] = scene;
	}
}

void SceneManager::LoadScene(const std::string& name)
{
	UnloadAllScenes();
	LoadSceneAdditive(name);
}

void SceneManager::LoadSceneAdditive(const std::string& name)
{
	if (s_scenes.find(name) == s_scenes.end()) return;

	
	sptr<Scene> scene = s_scenes[name];
	scene->InitScene();
	s_activeScenes.push_back(scene);
		

}

void SceneManager::UnloadAllScenes()
{
	std::vector<sptr<Scene>>::iterator it = s_activeScenes.begin();
	while (it != s_activeScenes.end()) {
		(*it)->UnloadScene();
		it = s_activeScenes.erase(it);
	}

}

void SceneManager::UnloadScene(const std::string& name)
{
	if (s_scenes.find(name) == s_scenes.end()) return;	

	sptr<Scene> scene = s_scenes[name];
	
	scene->UnloadScene();
	std::vector<sptr<Scene>>::iterator it = std::find(s_activeScenes.begin(), s_activeScenes.end(), scene);
	if (it != s_activeScenes.end())s_activeScenes.erase(it);
	
}

void SceneManager::Update(const float& deltaTime)
{
	for (auto scene : s_activeScenes) {
		scene->Update(deltaTime);
	}
	for (auto scene : s_activeScenes)
	{
		scene->FrameEnd();
	}
	
}

void SceneManager::Render()
{
	for (auto scene : s_activeScenes) {
		scene->Render();
	}
}

void SceneManager::Shutdown()
{
	UnloadAllScenes();
	s_activeScenes.clear();
	s_scenes.clear();
}
