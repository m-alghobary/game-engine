#pragma once

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <optional>
#include <unordered_map>

class Shader
{
public:
	Shader(const char* vtFilePath, const char* fgFilePath);
	~Shader();
	
	void activate();
	void set_uniform_1i(std::string name, int value);
	void set_uniform_1f(std::string name, float value);
	void set_uniform_2f(std::string name, float value1, float value2);
	void set_uniform_4m(std::string name, glm::mat4 mat);

	GLuint id;
	bool is_active = false;
	std::unordered_map<std::string, GLuint> uniforms;
private:
	GLuint create_program(const char* vtFilePath, const char* fgFilePath);
	GLuint compile_shader(const char* filePath, GLenum type);
	std::optional<std::string> load_source(const char* path);
	void init_uniforms();
};
