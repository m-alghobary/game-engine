#pragma once

#include <unordered_map>
#include <string>
#include <memory>
#include "shader.h"
#include "texture.h"
#include "model.h"

class ResourceManager {
public:
    // We make everything static so we can access it from anywhere
    // without passing a pointer around.

    static Shader* load_shader(const std::string& name, const char* vPath, const char* fPath);
    static Shader* get_shader(const std::string& name);

    static Texture* load_texture(const std::string& name, const char* path, glm::vec2 scale = glm::vec2(1.0f));
    static Texture* get_texture(const std::string& name);

    static Model* load_model(const std::string& name, const char* path);
    static Model* get_model(const std::string& name);

    // Clean up all resources
    static void clear();

private:
    // Private constructor: this class is only for static access
    ResourceManager() {}

    static std::unordered_map<std::string, std::unique_ptr<Shader>> _shaders;
    static std::unordered_map<std::string, std::unique_ptr<Texture>> _textures;
    static std::unordered_map<std::string, std::unique_ptr<Model>> _models;
};
