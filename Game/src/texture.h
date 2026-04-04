#pragma once

#include <glad/glad.h>
#include "shader.h"

class Texture
{
public:
	Texture(const char* filePath, GLenum wrap, GLenum filter, glm::vec2 scale = glm::vec2(1.0));
	~Texture();

	// Prevent copying
	Texture(const Texture&) = delete;
	Texture& operator=(const Texture&) = delete;

	GLuint id = 0;
	GLuint width = 0;
	GLuint height = 0;
	GLuint channels = 0;
	GLenum format = 0;
	glm::vec2 scale;
private:
	unsigned char* load_image(const char* filePath);
};