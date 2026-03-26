#include <iostream>
#include "texture.h"

#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

Texture::Texture(const char* filePath, GLenum wrap, GLenum filter)
{
    unsigned char* bytes = load_image(filePath);
    if (!bytes) {
        return;
    }

    GLuint texture;
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);

    this->id = texture;

    // set the texture wrapping parameters
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, wrap);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, wrap);

    // set texture filtering parameters
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, filter);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, filter);

    // load image data into the texture.
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, this->width, this->height, 0, GL_RGB, GL_UNSIGNED_BYTE, bytes);
    glGenerateMipmap(GL_TEXTURE_2D);

    stbi_image_free(bytes);
}

Texture::~Texture()
{
    glDeleteTextures(1, &this->id);
}

void Texture::bind_to_shader(Shader* shader, const char* name, GLuint unit)
{
    shader->set_uniform_1i(name, unit);
    glActiveTexture(GL_TEXTURE0 + unit);
    glBindTexture(GL_TEXTURE_2D, this->id);
}

unsigned char* Texture::load_image(const char* filePath)
{
    int width, height, channels;
    unsigned char* bytes = stbi_load(filePath, &width, &height, &channels, 0);
    if (!bytes) {
        std::cerr << "ERROR::TEXTURE::load_image:\n Faild to load image file: " << filePath << std::endl;
	    return nullptr;
    }

    this->width = width;
    this->height = height;
    this->channels = channels;

    return bytes;
}
