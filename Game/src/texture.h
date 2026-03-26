#pragma once

#include <glad/glad.h>
#include "shader.h"

class Texture
{
public:
	Texture(const char* filePath, GLenum wrap, GLenum filter);
	~Texture();

	void bind_to_shader(Shader* shader, const char* name, GLuint unit);

	GLuint id = 0;
	GLuint width = 0;
	GLuint height = 0;
	GLuint channels = 0;
private:
	unsigned char* load_image(const char* filePath);
};