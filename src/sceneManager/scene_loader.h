#pragma once

#include <string>
#include <memory>
#include "scene.h"
#include "../engine_context.h"


static constexpr int SCENE_VERSION = 1;

/*
* Loads a scene from a JSON file and returns a unique pointer to the Scene object.
* 
*/
std::unique_ptr<Scene> loadScene(std::string const& path, AssetManager& assetManager);


bool versionValidation(float fileVersion);

