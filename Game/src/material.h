#pragma once
#include "shader.h"
#include "texture.h"
#include <glm/glm.hpp>

class Material {
public:
    Material(Shader* shader, Texture* texture = nullptr, glm::vec3 color = glm::vec3(1.0f)) 
        : shader(shader), texture(texture), color(color) {}

    // Apply the material's properties to the OpenGL state
    void apply() const {
        if (!shader) return;
        
        shader->activate();
        shader->set_uniform_3f("uColor", color.r, color.g, color.b);
        
        if (texture) {
            shader->set_uniform_1i("uHasTexture", 1);
            shader->set_texture_unit("uTexture", texture->id, 0);
            shader->set_uniform_2f("uvScale", texture->scale.x, texture->scale.y);
        } else {
            shader->set_uniform_1i("uHasTexture", 0);
        }

        // Default lighting parameters
        shader->set_uniform_1f("uAmbientStrength", 0.2f);
        shader->set_uniform_1f("uDiffuseStrength", 0.8f);
    }

    Shader* shader;
    Texture* texture;
    glm::vec3 color;
};
