#include "scene_manager.h" 
#include "scene_loader.h"

void SceneManager::setEngineContext(EngineContext* context) {
	engineContext = context;
}

Scene* SceneManager::loadSceneFromFile(std::string const& path) {
	AssetManager* assetManager = engineContext->assetManager;
	std::unique_ptr<Scene> scene(loadScene(path, *assetManager));
	Scene* sceneptr = scene.get();
	sceneList.push_back(std::move(scene));
	activeScene = sceneptr;
	return sceneptr;
} 