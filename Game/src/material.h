#pragma once
#include "shader.h"
#include "texture.h"
#include <glm/glm.hpp>

class Material {
public:
    Material(Shader* shader, 
             Texture* texture = nullptr, 
             glm::vec3 color = glm::vec3(1.0f),
             float ambient = 0.2f,
             float diffuse = 0.8f,
             float specular = 0.5f,
             float shininess = 32.0f) 
        : shader(shader), 
          texture(texture), 
          color(color), 
          ambient(ambient), 
          diffuse(diffuse), 
          specular(specular), 
          shininess(shininess) {}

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

        // Lighting parameters
        shader->set_uniform_1f("uAmbientStrength", ambient);
        shader->set_uniform_1f("uDiffuseStrength", diffuse);
        shader->set_uniform_1f("uSpecularStrength", specular);
        shader->set_uniform_1f("uShininess", shininess);
    }

    Shader* shader;
    Texture* texture;
    glm::vec3 color;
    
    float ambient;
    float diffuse;
    float specular;
    float shininess;
};
