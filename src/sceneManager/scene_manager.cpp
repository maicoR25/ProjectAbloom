#include "scene_manager.h" 
#include "scene_loader.h"

void SceneManager::setEngineContext(EngineContext* context) {
	if (context == NULL) {
		std::cout << "Error: Engine pointer null!" << std::endl;
		return;
	}
	engineContext = context;
}

Scene* SceneManager::loadSceneFromFile(std::string const& path) {
	std::unique_ptr<Scene> scene(loadScene(path));
	Scene* sceneptr = scene.get();
	sceneList.push_back(std::move(scene));
	return sceneptr;
}