#include "asset_manager.h"

#include "material.h"

#include <memory>
#include <nlohmann-json/json.hpp>

using json = nlohmann::json;

const std::string assetsFilePath = "assets/";

std::shared_ptr<Material> AssetManager::loadMaterial(std::string const& path) {
	std::shared_ptr<MaterialProperties>materialProperties = std::make_shared<MaterialProperties>();
	std::ifstream file(path);
	json data;
	try {
		data = json::parse(file);
	} catch (const std::exception&) {
		std::cout << "Error: Failed to parse material file: " << path << std::endl;
		return nullptr;
	}

	if (data["version"] != MATERIAL_VERSION) {
		std::cout << "Error: Material version mismatch in file: " << path << std::endl;
		return nullptr;
	}

	std::string vertexShaderName = data["shaders"]["vertex"].get<std::string>();
	std::string fragmentShaderName = data["shaders"]["fragment"].get<std::string>();

	std::shared_ptr<Shader> shader = std::make_shared<Shader>(
		(assetsFilePath + vertexShaderName).c_str(),
		(assetsFilePath + fragmentShaderName).c_str()
	);

	std::shared_ptr<Material> material = std::make_shared<Material>(shader, materialProperties);

	if (data.contains("textures") && data["textures"].is_object()) {
		for (auto& [textureType, texturePath] : data["textures"].items()) {
			std::shared_ptr<Texture> texture = loadTexture(assetsFilePath + texturePath.get<std::string>(), textureType );
			if (texture) {
				material->addTexture(textureType, texture);
			}
		}
	}

	if (data.contains("properties") && data["properties"].is_object()) {
		materialProperties->color = glm::vec3(
			data["properties"]["objectColor"][0],
			data["properties"]["objectColor"][1],
			data["properties"]["objectColor"][2]
		);
		materialProperties->ambient = glm::vec3(
			data["properties"]["ambient"][0],
			data["properties"]["ambient"][1],
			data["properties"]["ambient"][2]
		);
		materialProperties->diffuse = glm::vec3(
			data["properties"]["diffuse"][0],
			data["properties"]["diffuse"][1],
			data["properties"]["diffuse"][2]
		);
		materialProperties->specular = glm::vec3(
			data["properties"]["specular"][0],
			data["properties"]["specular"][1],
			data["properties"]["specular"][2]
		);
		materialProperties->shininess = data["properties"]["shininess"].get<float>();
	}

	loadedMaterials.push_back(material);
	return material;
}

std::shared_ptr<Texture> AssetManager::loadTexture(std::string const& path, std::string const& type) {
	std::shared_ptr<Texture> texture = std::make_shared<Texture>();
	texture->TextureFromFile(path, type);
	return texture;
}

