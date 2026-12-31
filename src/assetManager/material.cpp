#include "material.h"

std::shared_ptr<Material> Material::createMaterial(std::shared_ptr<Shader> shader, std::shared_ptr<MaterialProperties> properties) {
	//if (!shader || !properties) {
	//	return nullptr;
	//}
	std::shared_ptr<Material> newMaterial = std::make_shared<Material>();
	newMaterial->shader = shader;
	newMaterial->properties = properties;
	return newMaterial;
}

void Material::bind() {
	shader->use();

	// Set material properties in the shader
	if (properties != nullptr) {
		shader->setVec3("objectColor", properties->color);
		shader->setVec3("lightColor", 1.0f, 1.0f, 1.0f);
		shader->setVec3("material.ambient", properties->ambient);
		shader->setVec3("material.diffuse", properties->diffuse);
		shader->setVec3("material.specular", properties->specular);
		shader->setFloat("material.shininess", properties->shininess);
		shader->setVec3("light.ambient", 0.2f, 0.2f, 0.2f);
		shader->setVec3("light.diffuse", 0.5f, 0.5f, 0.5f); // darken diffuse light a bit
		shader->setVec3("light.specular", 1.0f, 1.0f, 1.0f);
		shader->setVec3("light.position", 1.0f, 2.0f, 1.0f);
	}
}