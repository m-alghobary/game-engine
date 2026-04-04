#pragma once

#include <unordered_map>
#include <string>
#include <memory>
#include <glad/glad.h>
#include "shader.h"
#include "texture.h"
#include "model.h"

class ResourceManager {
public:
	static Shader* load_shader(const std::string& name, const char* vPath, const char* fPath);
	static Shader* get_shader(const std::string& name);

	static Texture* load_texture(const std::string& name, const char* path, glm::vec2 scale = glm::vec2(1.0f), GLenum wrap = GL_REPEAT, GLenum filter = GL_LINEAR);
	static Texture* get_texture(const std::string& name);

	static Model* load_model(const std::string& name, const char* path);
	static Model* get_model(const std::string& name);

	static void clear();

private:
	ResourceManager() {}

	static std::unordered_map<std::string, std::unique_ptr<Shader>> _shaders;
	static std::unordered_map<std::string, std::unique_ptr<Texture>> _textures;
	static std::unordered_map<std::string, std::unique_ptr<Model>> _models;
};
