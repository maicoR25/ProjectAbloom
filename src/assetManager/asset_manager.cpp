#include "asset_manager.h"

#include "material.h"

#include <memory>

std::shared_ptr<Material> AssetManager::loadMaterial(std::shared_ptr<Material> material) {
	loadedMaterials.push_back(material);
	return material;
}

