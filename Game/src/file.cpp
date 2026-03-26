#include <sstream>
#include <fstream>
#include <iostream>
#include <memory>

#include "file.h"

File::File(const char* path)
{
	this->_filePath = path;
}

File::~File()
{
}

std::optional<std::string> File::read()
{
	std::ifstream file(this->_filePath, std::ios::in | std::ios::binary | std::ios::ate);

	if (!file.is_open())
	{
		std::cerr << "ERROR::FILE::read: Could not open the file: (" << this->_filePath << ")" << std::endl;
		return std::nullopt;
	}

	// get the file size.
	std::streamsize size = file.tellg();
	file.seekg(0, std::ios::beg);

	std::string contents;
	if (size > 0) {
		contents.resize(static_cast<std::size_t>(size));
		if (!file.read(&contents[0], size)) {
			return std::nullopt;
		}
	}

	return contents;
}
