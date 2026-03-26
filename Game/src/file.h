#pragma once

#include <string>
#include <optional>

class File
{
public:
	File(const char* path);
	~File();

	std::optional<std::string> read();
private:
	std::string _filePath;
};
