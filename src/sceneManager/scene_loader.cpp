#include <string>
#include <iostream>
#include <fstream>
#include <memory>
#include <vector>
#include <nlohmann-json/json.hpp>
#include "../headers/model.h"
#include "scene.h"
#include "scene_loader.h"
#include "scene_object.h"
#include "../assetManager/asset_manager.h"
using json = nlohmann::json;

const std::string modelFilePath = "assets/models/";
const std::string materialFilePath = "assets/materials/";

std::unique_ptr<Scene> loadScene(std::string const& path, AssetManager& assetManager) {
	std::unique_ptr<Scene> scene = std::make_unique<Scene>();
	std::ifstream f(path);
	json data;
	try
	{
		data = json::parse(f);
	}
	catch (const std::exception&)
	{
		std::cout << "Error: Failed to parse scene file: " << path << std::endl;
		return NULL;
	}

	MaterialProperties defaultMaterialProperties = {
		glm::vec3(1.0f, 1.0f, 1.0f), // albedo
		glm::vec3(1.0f, 1.0f, 1.0f), // ambient
		glm::vec3(1.0f, 1.0f, 1.0f), // diffuse
		glm::vec3(1.0f, 1.0f, 1.0f), // specular
		32.0f                        // shininess
	};

	
	if (data["objects"].is_array())
		std::cout << " \nobjects is an array" ;
	for (size_t i = 0; i < data["objects"].size(); i++) {
		std::string objectName = data["objects"][i]["name"].get<std::string>();
		std::string objectModelName = data["objects"][i]["model"].get<std::string>();
		std::string objectMaterialName = data["objects"][i]["material"].get<std::string>();

		std::shared_ptr objectModel = std::make_shared<Model>(modelFilePath + objectModelName);
		
		std::shared_ptr<Material> objMaterial = assetManager.loadMaterial(materialFilePath + objectMaterialName);

		std::unique_ptr newObject = std::make_unique<SceneObject>(objectName, objectModel, objMaterial);

		glm::vec3 position = glm::vec3(
			data["objects"][i]["transform"]["position"][0],
			data["objects"][i]["transform"]["position"][1],
			data["objects"][i]["transform"]["position"][2]
		);
		std::cout << "Position: " << position.x << ", " << position.y << ", " << position.z << std::endl;

		newObject->transform.position = position;

		scene->addObject(std::move(newObject));
	}

	//Shader cubeShader("assets/shaders/cubeVertexShader.vert", "assets/shaders/lightingShader.frag");
	//Shader modelShader("assets/shaders/modelVertexShader.vert", "assets/shaders/modelFragmentShader.frag");
	
	return scene;
}
