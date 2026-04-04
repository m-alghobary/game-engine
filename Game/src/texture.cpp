#include <iostream>
#include "texture.h"

#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

Texture::Texture(const char* filePath, GLenum wrap, GLenum filter, glm::vec2 scale)
    : scale(scale)
{
    stbi_set_flip_vertically_on_load(true);
    unsigned char* bytes = load_image(filePath);
    if (!bytes) {
        return;
    }

    glGenTextures(1, &this->id);
    glBindTexture(GL_TEXTURE_2D, this->id);

    // set the texture wrapping parameters
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, wrap);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, wrap);

    // set texture filtering parameters
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, filter);

    // load image data into the texture.
    glTexImage2D(GL_TEXTURE_2D, 0, this->format, this->width, this->height, 0, this->format, GL_UNSIGNED_BYTE, bytes);
    glGenerateMipmap(GL_TEXTURE_2D);

    stbi_image_free(bytes);
}

Texture::~Texture()
{
    glDeleteTextures(1, &this->id);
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

    GLenum format = GL_RGB;
    if (this->channels == 1) format = GL_RED;
    else if (this->channels == 3) format = GL_RGB;
    else if (this->channels == 4) format = GL_RGBA;

    this->format = format;

    return bytes;
}
