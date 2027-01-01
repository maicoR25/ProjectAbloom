#pragma once

#include <memory>
#include <string>

class Texture {
public:
	void TextureFromFile(std::string const& path, std::string const& type);

	void bind(unsigned int slot);

private:
	unsigned int id;
	std::string type;
	std::string path;
};