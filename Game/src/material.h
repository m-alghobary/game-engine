#pragma once
#include "shader.h"
#include "texture.h"

class Material {
public:
    Material(Shader* shader, Texture* texture) 
        : shader(shader), texture(texture) {}

    void apply() const {
        if (shader) {
            shader->activate();
            if (texture) {
                // For now, we assume the shader uses "boxTexture" as the uniform name
                shader->set_texture_unit("boxTexture", texture->id, 0);
            }
        }
    }

    Shader* shader;
    Texture* texture;
};
