#pragma once

#include <memory>
#include <vector>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "../headers/shader.h"

struct MaterialProperties {
	glm::vec3 color = { 1.0f, 1.0f, 1.0f };
	glm::vec3 ambient = { 1.0f, 1.0f, 1.0f };
	glm::vec3 diffuse = { 1.0f, 1.0f, 1.0f };
	glm::vec3 specular = { 1.0f, 1.0f, 1.0f };
	float shininess = 32.0f;
};


class Material {
public:
	
	static std::shared_ptr<Material> createMaterial(std::shared_ptr<Shader> shader, std::shared_ptr<MaterialProperties> properties);
	
	std::shared_ptr<Shader> getShader() const {
		return shader;
	}

	void bind();

private:
	std::shared_ptr<Shader> shader = nullptr;
	std::shared_ptr<MaterialProperties> properties;
};