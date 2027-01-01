#include "texture.h"
#include "stb_image.h"


#include <iostream>
#include <memory>
#include <vector>
#include <glad/glad.h>
#include <GLFW/glfw3.h>

/* Helper function for loadMaterialTextures
 * Takes a file path for a texture image, constructs a path string for stbi, and stbi reads the file.
 * If stbi recognizes the file as an image and is able to read it properly, it will continue to load
 * the file into opengl, otherwise an error will be returned
*/
void Texture::TextureFromFile(std::string const& path, std::string const& type) {
	int width, height, nrChannels;
	unsigned char* data = stbi_load(path.c_str(), &width, &height, &nrChannels, 0);
	if (data) {
		std::cout << "Successfully loaded texture: " << path << std::endl;
		GLenum format{};
		if (nrChannels == 1)
			format = GL_RED;
		else if (nrChannels == 2)
			format = GL_RG;
		else if (nrChannels == 3)
			format = GL_RGB;
		else if (nrChannels == 4)
			format = GL_RGBA;

		glGenTextures(1, &this->id);
		glBindTexture(GL_TEXTURE_2D, id);
		glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
		glGenerateMipmap(GL_TEXTURE_2D);

		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

		stbi_image_free(data);
	}
	else {
		std::cout << "Texture failed to load at path: " << path << std::endl;
		stbi_image_free(data);
	}

	this->path = path;
}

void Texture::bind(unsigned int slot) {
	glActiveTexture(GL_TEXTURE0 + slot);
	glBindTexture(GL_TEXTURE_2D, id);
}


//void Texture::bind(std::vector<Texture> textures) {
//	unsigned int diffuseNr = 1;
//	unsigned int specularNr = 1;
//	for (unsigned int i = 0; i < textures.size(); i++) {
//		glActiveTexture(GL_TEXTURE0 + i);
//
//		std::string number;
//		std::string name = textures[i].type;
//		if (name == "texture_diffuse") {
//			number = std::to_string(diffuseNr++);
//		}
//		else if (name == "texture_specular") {
//			number = std::to_string(specularNr++);
//		}
//
//		shader.setInt(("material." + name + number).c_str(), i);
//		glBindTexture(GL_TEXTURE_2D, textures[i].id);
//	}
//	glActiveTexture(GL_TEXTURE0);
//
//	// Process Materials
//	if (mesh->mMaterialIndex >= 0) {
//		aiMaterial* material = scene->mMaterials[mesh->mMaterialIndex];
//		std::vector<Texture> diffuseMaps = loadMaterialTextures(material, aiTextureType_DIFFUSE, "texture_diffuse");
//		textures.insert(textures.end(), diffuseMaps.begin(), diffuseMaps.end());
//		std::vector<Texture> specularMaps = loadMaterialTextures(material, aiTextureType_SPECULAR, "texture_specular");
//		textures.insert(textures.end(), specularMaps.begin(), specularMaps.end());
//		// 3. normal maps
//		std::vector<Texture> normalMaps = loadMaterialTextures(material, aiTextureType_HEIGHT, "texture_normal");
//		textures.insert(textures.end(), normalMaps.begin(), normalMaps.end());
//		// 4. height maps
//		std::vector<Texture> heightMaps = loadMaterialTextures(material, aiTextureType_AMBIENT, "texture_height");
//		textures.insert(textures.end(), heightMaps.begin(), heightMaps.end());
//	}
//}


// Helper functions to load textures/maps

	// Iterates through every texture in a material and adds each one into a textures vector
//std::vector<Texture> loadMaterialTextures(aiMaterial* mat, aiTextureType type, std::string typeName) {
//	std::vector<Texture> textures;
//	for (unsigned int i = 0; i < mat->GetTextureCount(type); i++) {
//		aiString str;
//		mat->GetTexture(type, i, &str);
//		bool skip = false;
//		for (unsigned int j = 0; j < textures_loaded.size(); j++) {
//			if (std::strcmp(textures_loaded[j].path.data(), str.C_Str()) == 0) {
//				textures.push_back(textures_loaded[j]);
//				skip = true;
//				break;
//			}
//		}
//		if (!skip) {
//			Texture texture;
//			texture.id = TextureFromFile(str.C_Str(), directory);
//			texture.type = typeName;
//			texture.path = str.C_Str();
//			textures.push_back(texture);
//			textures_loaded.push_back(texture);
//
//		}
//	}
//	return textures;
//}

