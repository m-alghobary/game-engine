#version 450 core
out vec4 FragColor;

in vec2 TexCoord;
in vec3 Normal;
in vec3 FragPos;

uniform sampler2D uTexture;
uniform bool uHasTexture;
uniform vec3 uColor;

// Light Source Properties
uniform vec3 uLightPos;
uniform vec3 uLightColor;
uniform float uAmbientIntensity;
uniform float uDiffuseIntensity;
uniform float uSpecularIntensity;

// Camera Position
uniform vec3 uViewPos;

// Material Response Properties
uniform float uAmbientStrength;
uniform float uDiffuseStrength;
uniform float uSpecularStrength;
uniform float uShininess;

void main() {
    // 1. Ambient
    float ambientComp = uAmbientIntensity * uAmbientStrength;
    vec3 ambient = ambientComp * uLightColor;

    // 2. Diffuse 
    vec3 norm = normalize(Normal);
    vec3 lightDir = normalize(uLightPos - FragPos);
    float diff = max(dot(norm, lightDir), 0.0);
    float diffuseComp = uDiffuseIntensity * uDiffuseStrength * diff;
    vec3 diffuse = diffuseComp * uLightColor;

    // 3. Specular (Phong)
    vec3 viewDir = normalize(uViewPos - FragPos);
    vec3 reflectDir = reflect(-lightDir, norm);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), uShininess);
    float specularComp = uSpecularIntensity * uSpecularStrength * spec;
    vec3 specular = specularComp * uLightColor;

    // Combined result
    vec3 lighting = (ambient + diffuse + specular);
    
    vec4 texColor = uHasTexture ? texture(uTexture, TexCoord) : vec4(1.0);
    FragColor = vec4(lighting * uColor * texColor.rgb, texColor.a);
}
