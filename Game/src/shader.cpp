#include <sstream>
#include <fstream>
#include <iostream>
#include <memory>
#include <optional>
#include <glad/glad.h>
#include <string>

#include "shader.h"

Shader::Shader(const char* vtFilePath, const char* fgFilePath)
{
	id = create_program(vtFilePath, fgFilePath);
	init_uniforms();
}

Shader::~Shader()
{
	glDeleteProgram(id);
}

void Shader::activate()
{
	glUseProgram(id);
	if (!is_active) is_active = true;
}

void Shader::set_uniform_1i(std::string name, int value)
{
	if (!is_active) activate();

	GLuint location = uniforms.at(name);
	glUniform1i(location, value);
}

void Shader::set_uniform_1f(std::string name, float value)
{
	if (!is_active) activate();

	GLuint location = uniforms.at(name);
	glUniform1f(location, value);
}

void Shader::set_uniform_2f(std::string name, float value1, float value2)
{
	if (!is_active) activate();

	GLuint location = uniforms.at(name);
	glUniform2f(location, value1, value2);
}

void Shader::set_uniform_4m(std::string name, glm::mat4 mat)
{
	if (!is_active) activate();

	GLuint location = uniforms.at(name);
	glUniformMatrix4fv(location, 1, GL_FALSE, &mat[0][0]);
}

GLuint Shader::create_program(const char* vtFilePath, const char* fgFilePath)
{
	GLuint vtShader = compile_shader(vtFilePath, GL_VERTEX_SHADER);
	if (vtShader == 0) return 0;

	GLuint fgShader = compile_shader(fgFilePath, GL_FRAGMENT_SHADER);
	if (fgShader == 0) return 0;
	
	GLuint programId = glCreateProgram();
	glAttachShader(programId, vtShader);
	glAttachShader(programId, fgShader);
	glLinkProgram(programId);

	int success;
	glGetProgramiv(programId, GL_LINK_STATUS, &success);
	if (!success)
	{
		char infoLog[512];
		glGetProgramInfoLog(programId, 512, NULL, infoLog);
		std::cerr << "ERROR::SHADER::create_program:\n" << infoLog << std::endl;

		glDetachShader(programId, vtShader);
		glDetachShader(programId, fgShader);
		glDeleteShader(vtShader);
		glDeleteShader(fgShader);
		return 0;
	}

	glDeleteShader(vtShader);
	glDeleteShader(fgShader);

	return programId;
}

GLuint Shader::compile_shader(const char* filePath, GLenum type)
{
	std::optional<std::string> result = load_source(filePath);
	if (!result.has_value()) {
		std::cerr << "ERROR::SHADER::compile_shader: Could not open the file: (" << filePath << ")" << std::endl;
		return 0;
	}

	GLuint shaderId = glCreateShader(type);
	const char* source = result->c_str();
	glShaderSource(shaderId, 1, &source, nullptr);
	glCompileShader(shaderId);

	// check for shader compile errors
	int success;
	glGetShaderiv(shaderId, GL_COMPILE_STATUS, &success);
	if (!success)
	{
		char infoLog[512];
		glGetShaderInfoLog(shaderId, 512, NULL, infoLog);
		std::cerr << "ERROR::SHADER::compile_shader:\n" << infoLog << std::endl;
	}

	return shaderId;
}

std::optional<std::string> Shader::load_source(const char* path)
{
	std::ifstream file(path, std::ios::in | std::ios::binary | std::ios::ate);

	if (!file.is_open())
	{
		std::cerr << "ERROR::SHADER::laod_source: Could not open the file: ("<< path << ")" << std::endl;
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

void Shader::init_uniforms()
{
	GLint uniformCount;
	glGetProgramiv(id, GL_ACTIVE_UNIFORMS, &uniformCount);

	for (int i = 0; i < uniformCount; i++) {
		GLsizei length = -1, size = -1;
		GLenum type = 0;

		char name[256];
		glGetActiveUniform(id, (GLuint)i, sizeof(name) - 1, &length, &size, &type, name);

		GLuint location = glGetUniformLocation(id, name);
		uniforms[name] = location;
	}
}
