#version 330 core
#define MAX_LIGHTS 8

struct PointLight {
    vec3 position;
    vec3 direction;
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

uniform PointLight pointtLights[MAX_LIGHTS];
uniform int numPointLights;

void main()
{
    vec4 texColor = texture(ourTexture, TexCoord);
    vec4 vertColor = vec4(color, 1.0);
    vec4 currColor = mix(vertColor, texColor, colorMix);

    vec3 result = vec3(0.0);
    for (int i = 0; i < numLights; ++i) {
        vec3 lightDir = vec3(0.0);
        if(lights[i].isDirectional == false) {
            lightDir = normalize(lights[i].position - FragPos);
        } else {
            lightDir = lights[i].direction;
        }
        float diff = max(dot(normal, lightDir), 0.0);
        result += lights[i].color * diff * lights[i].intensity;
    }

    FragColor = currColor;

    if(numLights > 0) {
        FragColor *= vec4(result, 1);
    }
}