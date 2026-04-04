#include <sstream>
#include <fstream>
#include <iostream>
#include <memory>
#include <optional>
#include <glad/glad.h>
#include <string>

#include "shader.h"
#include "file.h"

GLuint Shader::_last_active_id = 0;

Shader::Shader(const char* vtFilePath, const char* fgFilePath)
{
	this->id = create_program(vtFilePath, fgFilePath);
	init_uniforms();
}

Shader::~Shader()
{
    if (_last_active_id == this->id) _last_active_id = 0;
	glDeleteProgram(this->id);
}

void Shader::activate()
{
    if (_last_active_id != this->id) {
	    glUseProgram(this->id);
        _last_active_id = this->id;
    }
	if (!this->_is_active) this->_is_active = true;
}

void Shader::set_uniform_1i(const std::string& name, int value)
{
	if (_last_active_id != this->id) activate();

	auto it = this->_uniforms.find(name);
	if (it != this->_uniforms.end()) {
		glUniform1i(it->second, value);
	}
}

void Shader::set_uniform_1f(const std::string& name, float value)
{
	if (_last_active_id != this->id) activate();

	auto it = this->_uniforms.find(name);
	if (it != this->_uniforms.end()) {
		glUniform1f(it->second, value);
	}
}

void Shader::set_uniform_2f(const std::string& name, float value1, float value2)
{
	if (_last_active_id != this->id) activate();

	auto it = this->_uniforms.find(name);
	if (it != this->_uniforms.end()) {
		glUniform2f(it->second, value1, value2);
	}
}

void Shader::set_uniform_3f(const std::string& name, float value1, float value2, float value3)
{
	if (_last_active_id != this->id) activate();

	auto it = this->_uniforms.find(name);
	if (it != this->_uniforms.end()) {
		glUniform3f(it->second, value1, value2, value3);
	}
}

void Shader::set_uniform_3f(const std::string& name, const glm::vec3& value)
{
    this->set_uniform_3f(name, value.x, value.y, value.z);
}

void Shader::set_uniform_4m(const std::string& name, const glm::mat4& mat)
{
	if (_last_active_id != this->id) activate();

	auto it = this->_uniforms.find(name);
	if (it != this->_uniforms.end()) {
		glUniformMatrix4fv(it->second, 1, GL_FALSE, &mat[0][0]);
	}
}

void Shader::set_texture_unit(const std::string& name, GLuint texture, GLuint unit)
{
	if (_last_active_id != this->id) activate();

	this->set_uniform_1i(name, unit);
	glActiveTexture(GL_TEXTURE0 + unit);
	glBindTexture(GL_TEXTURE_2D, texture);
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
	std::optional<std::string> result = File(filePath).read();
	if (!result.has_value()) {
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

void Shader::init_uniforms()
{
	GLint uniformCount;
	glGetProgramiv(this->id, GL_ACTIVE_UNIFORMS, &uniformCount);

	for (int i = 0; i < uniformCount; i++) {
		GLsizei length = -1, size = -1;
		GLenum type = 0;

		char name[256];
		glGetActiveUniform(this->id, (GLuint)i, sizeof(name) - 1, &length, &size, &type, name);

		GLuint location = glGetUniformLocation(this->id, name);
		this->_uniforms[name] = location;
	}
}
