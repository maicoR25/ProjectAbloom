#pragma once

#include <glm/glm.hpp>
#include "../sceneManager/scene.h"
	
struct CameraData {
	glm::mat4 projection;
	glm::mat4 view;
	glm::vec3 cameraPosition;
};

class Renderer {
public:
	void initRenderer(int width, int height);

	//void createUBO();

	unsigned int createCameraUBO();

	void bindCameraUBOData(unsigned int cameraUBO, CameraData cameraData);

	void clearFrame(glm::vec4 color);

	void drawScene(Scene* scene);
private:
	std::unordered_map<Material*, std::vector<SceneObject*>> renderBatches;
};