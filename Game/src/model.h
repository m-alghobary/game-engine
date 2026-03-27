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

	// Prevent copying
	Model(const Model&) = delete;
	Model& operator=(const Model&) = delete;

	void bind();
	GLuint get_vao() const { return _va; }

	std::vector<float> vertices;
	std::vector<float> textCoords;
private:
	float parse_value(std::string item);

	GLuint _va = 0;
	GLuint _pos_vbo = 0;
	GLuint _tex_coord_tbo = 0;
};
