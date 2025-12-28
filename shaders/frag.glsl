#version 330 core
#define MAX_LIGHTS 8

struct PointLight {
    vec3 position;
    vec3 color;
    float intensity;
};


out vec4 FragColor;

in vec3 normal;
in vec2 TexCoord;
in vec3 FragPos;

uniform vec3 color;
uniform sampler2D ourTexture;
uniform float colorMix; // 0.0 = only color, 1.0 = only texture

uniform PointLight pointLights[MAX_LIGHTS];
uniform int numPointLights;

void main()
{
    vec4 texColor = texture(ourTexture, TexCoord);
    vec4 vertColor = vec4(color, 1.0);
    vec4 currColor = mix(vertColor, texColor, colorMix);

    vec3 result = vec3(0.0);


    for (int i = 0; i < numPointLights; ++i) {
        vec3 lightDir = vec3(0.0);
        lightDir = normalize(pointLights[i].position - FragPos);
        float diff = max(dot(normal, lightDir), 0.0);
        result += pointLights[i].color * diff * pointLights[i].intensity;
    }

    if(numPointLights > 0) {
        currColor *= vec4(result, 1);
    }

    FragColor = currColor;
}