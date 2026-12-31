#include <vector>
#include <memory>
#include <unordered_map>
#include "scene_object.h"
#include "scene.h"

std::string sceneName = "scene";

void Scene::addObject(std::unique_ptr<SceneObject> object) {
	SceneObject* objPtr = object.get();
	Material* materialPtr = object->getMaterial().get();

	renderBatches[materialPtr].push_back(objPtr);
	sceneObjects.push_back(std::move(object));
}

void Scene::drawScene() {
	for (auto& [currentMaterial, sceneObject] : renderBatches) {
		currentMaterial->bind();

		for (SceneObject* obj : sceneObject) {
			obj->Draw();
		}
	}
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