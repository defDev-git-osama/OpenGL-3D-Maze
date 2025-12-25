#version 330 core

in vec3 vWorldPos;
in vec3 vNormal;
in vec2 vUV;

out vec4 FragColor;

uniform sampler2D uTex;

uniform vec3 uViewPos;
uniform vec3 uLightPos;
uniform vec3 uLightColor;

uniform vec3 uObjectColor;      // tint
uniform float uAmbientStrength; // e.g. 0.15
uniform float uShininess;       // e.g. 64

uniform vec2 uUVScale;

void main() {
    vec2 uv = vUV * uUVScale;
    vec3 albedo = texture(uTex, uv).rgb * uObjectColor;

    vec3 N = normalize(vNormal);
    vec3 L = normalize(uLightPos - vWorldPos);
    vec3 V = normalize(uViewPos - vWorldPos);

    // Ambient
    vec3 ambient = uAmbientStrength * albedo * uLightColor;

    // Diffuse
    float diff = max(dot(N, L), 0.0);
    vec3 diffuse = diff * albedo * uLightColor;

    // Specular (Blinn-Phong)
    vec3 H = normalize(L + V);
    float specPow = pow(max(dot(N, H), 0.0), uShininess);
    vec3 specular = specPow * uLightColor;

    vec3 color = ambient + diffuse + specular;
    FragColor = vec4(color, 1.0);
}
