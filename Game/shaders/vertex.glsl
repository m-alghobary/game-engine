#version 450 core 

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec2 aTexCoord;
layout (location = 2) in vec3 aNormal;

out vec2 TexCoord;
out vec3 Normal;
out vec3 FragPos;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main() {
    // Calculate world position
    FragPos = vec3(model * vec4(aPos, 1.0));
    
    // Normal in world space (assuming no non-uniform scaling)
    Normal = mat3(transpose(inverse(model))) * aNormal;

    gl_Position = projection * view * vec4(FragPos, 1.0);
    
    // We no longer flip Y here because it's handled during image loading
    TexCoord = aTexCoord;
}