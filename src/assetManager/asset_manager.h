#pragma once

#include <memory>
#include <vector>
#include <string>

#include "../headers/model.h"
#include "material.h"

#define MATERIAL_VERSION 1

class AssetManager {
public:
	//struct Material {
	//	std::vector<std::shared_ptr<Shader>> materialShaders;
	//};


	///**
	// * Loads a model from the specified path and stores it in the AssetManager.
	// */
	//std::shared_ptr<Model> loadModel(const std::string& path);

	/**
	  * Loads a material from the specified path and stores it in the AssetManager.
	  */
	std::shared_ptr<Material> loadMaterial(std::string const& path);

	///**
	// * Retrieves a previously loaded model from the AssetManager.
	// */
	//std::shared_ptr<Model> getModel(const std::string& path);

	///**
	// * Retrieves a previously loaded material from the AssetManager.
	// */
	//std::shared_ptr<Material> getMaterial(const std::string& path);

	///**
	// * Destroys a previously loaded model from the AssetManager.
	// */

	//void destroyModel(const std::string& path);

	///**
	// * Destroys a previously loaded material from the AssetManager.
	// */
	//void destroyMaterial(const std::string& path);

private:

	std::vector<std::shared_ptr<Model>> loadedModels;
	std::vector<std::shared_ptr<Material>> loadedMaterials;
};
