#include "resource_manager.h"
#include <iostream>

#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

// Initialize the static maps
std::unordered_map<std::string, std::unique_ptr<Shader>> ResourceManager::_shaders;
std::unordered_map<std::string, std::unique_ptr<Texture>> ResourceManager::_textures;
std::unordered_map<std::string, std::unique_ptr<Model>> ResourceManager::_models;

Shader* ResourceManager::load_shader(const std::string& name, const char* vPath, const char* fPath) {
    auto it = _shaders.find(name);
    if (it != _shaders.end()) return it->second.get();

    _shaders[name] = std::make_unique<Shader>(vPath, fPath);
    return _shaders[name].get();
}

Shader* ResourceManager::get_shader(const std::string& name) {
    auto it = _shaders.find(name);
    if (it != _shaders.end()) return it->second.get();

    std::cerr << "ResourceManager Error: Shader '" << name << "' not found!\n";
    return nullptr;
}

Texture* ResourceManager::load_texture(const std::string& name, const char* path, glm::vec2 scale, GLenum wrap, GLenum filter) {
    auto it = _textures.find(name);
    if (it != _textures.end()) return it->second.get();

    stbi_set_flip_vertically_on_load(true);
    _textures[name] = std::make_unique<Texture>(path, wrap, filter, scale);
    return _textures[name].get();
}

Texture* ResourceManager::get_texture(const std::string& name) {
    auto it = _textures.find(name);
    if (it != _textures.end()) return it->second.get();

    std::cerr << "ResourceManager Error: Texture '" << name << "' not found!\n";
    return nullptr;
}

Model* ResourceManager::load_model(const std::string& name, const char* path) {
    auto it = _models.find(name);
    if (it != _models.end()) return it->second.get();

    _models[name] = std::make_unique<Model>(path);
    return _models[name].get();
}

Model* ResourceManager::get_model(const std::string& name) {
    auto it = _models.find(name);
    if (it != _models.end()) return it->second.get();

    std::cerr << "ResourceManager Error: Model '" << name << "' not found!\n";
    return nullptr;
}

void ResourceManager::clear() {
    _shaders.clear();
    _textures.clear();
    _models.clear();
}
