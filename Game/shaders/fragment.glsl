#version 450 core 

in vec2 TexCoord;

uniform sampler2D boxTexture;

out vec4 FragColor;

void main() {
    FragColor = texture(boxTexture, TexCoord);
}
