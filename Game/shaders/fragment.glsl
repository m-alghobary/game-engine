#version 450 core
out vec4 FragColor;

in vec2 TexCoord;
in vec3 Normal;
in vec3 FragPos;

uniform sampler2D uTexture;
uniform bool uHasTexture;
uniform vec3 uColor;
uniform vec2 uvScale;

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

// --- MATH HELPERS ---

vec2 hash22(vec2 p) {
    p = vec2(dot(p, vec2(127.1, 311.7)), dot(p, vec2(269.5, 183.3)));
    return fract(sin(p) * 43758.5453123);
}

float hash(vec2 p) {
    p = fract(p * vec2(123.34, 456.21));
    p += dot(p, p + 45.32);
    return fract(p.x * p.y);
}

float noise(vec2 p) {
    vec2 i = floor(p);
    vec2 f = fract(p);
    float a = hash(i);
    float b = hash(i + vec2(1.0, 0.0));
    float c = hash(i + vec2(0.0, 1.0));
    float d = hash(i + vec2(1.0, 1.0));
    vec2 u = f * f * (3.0 - 2.0 * f);
    return mix(a, b, u.x) + (c - a) * u.y * (1.0 - u.x) + (d - b) * u.x * u.y;
}

vec2 rotateUV(vec2 uv, float angle) {
    float s = sin(angle);
    float c = cos(angle);
    mat2 r = mat2(c, -s, s, c);
    return r * uv;
}

// --- STOCHASTIC SAMPLING ---
// This shuffles the texture across the world to hide all patterns
vec4 getStochasticTexture(sampler2D tex, vec2 uv, vec2 worldPos) {
    // Layer 1: Normal
    vec2 uv1 = uv;
    
    // Layer 2: Shuffled (Small scale, large rotation)
    vec2 seed2 = floor(worldPos * 0.13); // Change shuffle every 7.6 units
    vec2 offset2 = hash22(seed2);
    vec2 uv2 = rotateUV(uv * 0.71, offset2.x * 6.28) + offset2;
    
    // Layer 3: Shuffled (Large scale, reverse rotation)
    vec2 seed3 = floor(worldPos * 0.07 + 50.0);
    vec2 offset3 = hash22(seed3);
    vec2 uv3 = rotateUV(uv * 1.33, offset3.y * -6.28) + offset3;
    
    // Use noise to blend between the 3 shuffled layers
    float n1 = noise(worldPos * 0.15);
    float n2 = noise(worldPos * 0.25 + 13.0);
    
    vec3 weights = vec3(n1, n2, 1.0 - (n1 + n2) * 0.5);
    weights = max(weights, 0.05); // Ensure no layer is fully invisible
    weights /= (weights.x + weights.y + weights.z); // Normalize
    
    return texture(tex, uv1) * weights.x + 
           texture(tex, uv2) * weights.y + 
           texture(tex, uv3) * weights.z;
}

void main() {
    // Lighting
    vec3 norm = normalize(Normal);
    vec3 lightDir = normalize(uLightPos - FragPos);
    vec3 viewDir = normalize(uViewPos - FragPos);
    vec3 reflectDir = reflect(-lightDir, norm);

    float ambientComp = uAmbientIntensity * uAmbientStrength;
    float diff = max(dot(norm, lightDir), 0.0);
    float diffuseComp = uDiffuseIntensity * uDiffuseStrength * diff;
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), uShininess);
    float specularComp = uSpecularIntensity * uSpecularStrength * spec;

    vec3 lighting = (ambientComp + diffuseComp + specularComp) * uLightColor;
    
    // Texture Sampling
    vec4 texColor;
    if (uHasTexture) {
        if (uvScale.x > 1.0) {
            // APPLY ULTIMATE ANTI-TILING
            texColor = getStochasticTexture(uTexture, TexCoord, FragPos.xz);
            
            // Apply a final macro-darkening to make it look like terrain
            float m = noise(FragPos.xz * 0.05);
            texColor.rgb *= (0.7 + 0.5 * m);
        } else {
            texColor = texture(uTexture, TexCoord);
        }
    } else {
        texColor = vec4(1.0);
    }

    FragColor = vec4(lighting * uColor * texColor.rgb, texColor.a);
}
