#pragma once

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <optional>
#include <unordered_map>
#include <string>

class Shader
{
public:
	Shader(const char* vtFilePath, const char* fgFilePath);
	~Shader();

	// Prevent copying
	Shader(const Shader&) = delete;
	Shader& operator=(const Shader&) = delete;

	void activate();
	
	// Uniform setters
	void set_uniform_1i(const std::string& name, int value);
	void set_uniform_1f(const std::string& name, float value);
	void set_uniform_2f(const std::string& name, float value1, float value2);
	void set_uniform_3f(const std::string& name, float value1, float value2, float value3);
	void set_uniform_3f(const std::string& name, const glm::vec3& value); // Helper overload
	void set_uniform_4m(const std::string& name, const glm::mat4& mat);

	void set_texture_unit(const std::string& name, GLuint texture, GLuint unit);

	GLuint id;

private:
	GLuint create_program(const char* vtFilePath, const char* fgFilePath);
	GLuint compile_shader(const char* filePath, GLenum type);
	void init_uniforms();

	bool _is_active = false;
	std::unordered_map<std::string, GLuint> _uniforms;

    // Track state globally to avoid redundant state changes
    static GLuint _last_active_id;
};
