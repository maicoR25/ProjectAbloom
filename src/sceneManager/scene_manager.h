#pragma once

#include <string>
#include "scene.h"
#include "scene_loader.h"

class SceneManager {
public:

	EngineContext* engineContext;

	Scene* getActiveScene() {
		return activeScene;
	}
	
	void setEngineContext(EngineContext* context);

	Scene* loadSceneFromFile(std::string const& path);

private: 
	Scene* activeScene = nullptr;

	std::vector<std::unique_ptr<Scene>> sceneList;
};