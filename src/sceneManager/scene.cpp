#include <vector>
#include <memory>
#include <unordered_map>
#include "scene_object.h"
#include "scene.h"

std::string sceneName = "scene";

void Scene::addObject(std::unique_ptr<SceneObject> object) {
	SceneObject* objPtr = object.get();

	sceneObjects.push_back(std::move(object));
}

const std::vector<std::unique_ptr<SceneObject>>& Scene::getObjects() {
	return sceneObjects;
}

SceneObject* Scene::getObjectByID(unsigned int objectID) {
	for (auto& obj : sceneObjects) {
		if (objectID == obj->id) {
			return obj.get();
		}
	}
	return nullptr;
}