#pragma once

#include <memory>
#include <vector>
#include <glm/glm.hpp>

#include "../headers/shader.h"
#include "texture.h"
#include <unordered_map>

struct MaterialProperties {
	glm::vec3 color = { 1.0f, 1.0f, 1.0f };
	glm::vec3 ambient = { 1.0f, 1.0f, 1.0f };
	glm::vec3 diffuse = { 1.0f, 1.0f, 1.0f };
	glm::vec3 specular = { 1.0f, 1.0f, 1.0f };
	float shininess = 32.0f;
};


class Material {
public:
	
	Material(std::shared_ptr<Shader> shader, std::shared_ptr<MaterialProperties> properties);
	
	std::shared_ptr<Shader> getShader() const {
		return shader;
	}

	std::shared_ptr<MaterialProperties> getProperties() const {
		return properties;
	}

	void addTexture(const std::string& type, std::shared_ptr<Texture> texture) {
		textures[type] = std::move(texture);
	}

	void bind();

private:
	std::shared_ptr<Shader> shader = nullptr;
	std::shared_ptr<MaterialProperties> properties;
	std::unordered_map<std::string, std::shared_ptr<Texture>> textures;
};