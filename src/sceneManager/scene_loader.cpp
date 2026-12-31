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
		0.5f,                       // specular
		0.5f                        // roughness
	};

	
	if (data["objects"].is_array())
		std::cout << " \nobjects is an array" ;
	for (size_t i = 0; i < data["objects"].size(); i++) {
		std::string objectName = data["objects"][i]["name"].get<std::string>();
		std::string objectModelName = data["objects"][i]["model"].get<std::string>();

		std::shared_ptr objectModel = std::make_shared<Model>(modelFilePath + objectModelName);
		
		std::string objectShaderpath;
		
		std::shared_ptr<Shader> objectShader = std::make_shared<Shader>("assets/shaders/cubeVertexShader.vert", "assets/shaders/lightingShader.frag");

		std::shared_ptr<Material> objMaterial = Material::createMaterial(objectShader, &defaultMaterialProperties);

		std::unique_ptr newObject = std::make_unique<SceneObject>(objectName, objectModel, objMaterial);
		assetManager.loadMaterial(std::move(objMaterial));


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
