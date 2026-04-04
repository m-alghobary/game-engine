#version 450 core 

in vec2 TexCoord;
in vec3 Normal;
in vec3 FragPos;

out vec4 FragColor;

uniform sampler2D uTexture;
uniform bool uHasTexture;
uniform vec3 uColor;
uniform vec2 uvScale;

// Lighting uniforms
uniform vec3 uLightPos;
uniform vec3 uLightColor;
uniform float uAmbientStrength;
uniform float uDiffuseStrength;

void main() {
    // 1. Ambient
    vec3 ambient = uAmbientStrength * uLightColor;
    
    // 2. Diffuse 
    vec3 norm = normalize(Normal);
    vec3 lightDir = normalize(uLightPos - FragPos);
    float diff = max(dot(norm, lightDir), 0.0);
    vec3 diffuse = uDiffuseStrength * diff * uLightColor;
    
    // Combined lighting
    vec3 lighting = ambient + diffuse;

    // Base color (Texture or Solid Color)
    vec4 baseColor = vec4(uColor, 1.0);
    if (uHasTexture) {
        baseColor *= texture(uTexture, TexCoord * uvScale);
    }

    FragColor = vec4(lighting * baseColor.rgb, baseColor.a);
}
