#pragma once

#include <vector>
#include <optional>
#include <string>
#include <glad/glad.h>

class Model
{
public:
	Model(const char* filePath);
	~Model();

	void bind();

	GLuint va = 0;
	std::vector<float> vertices;
	std::vector<float> textCoords;
private:
	float parse_value(std::string item);
};
