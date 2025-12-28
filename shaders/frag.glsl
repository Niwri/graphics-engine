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

uniform vec3 Ka;
uniform sampler2D ourTexture;
uniform float colorMix; // 0.0 = only color, 1.0 = only texture

uniform PointLight pointLights[MAX_LIGHTS];
uniform int numPointLights;

uniform vec3 Kd;
uniform vec3 Ks;
uniform float p;

uniform vec3 viewPos;


void main()
{
    vec4 texColor = texture(ourTexture, TexCoord);
    vec4 vertColor = vec4(Ka, 1.0);
    vec4 currColor = mix(vertColor, texColor, colorMix);
    vec3 diffColor = vec3(mix(vec4(Kd, 1.0), texColor, colorMix));

    // In LearnOpenGL, ambient light is taken as a small percentage of the summation of all lights.
    // Will instead consider ambient light as simply a dim white light. 

    vec3 objColor = vec3(currColor);
    vec3 result = vec3(0.1f, 0.1f, 0.1f) * objColor;

    for (int i = 0; i < numPointLights; ++i) {
        vec3 lightDir = normalize(pointLights[i].position - FragPos);

        // Diffusion
        float diff = max(dot(normal, lightDir), 0.0);

        // Specular
        vec3 h = normalize(viewPos - FragPos + lightDir);
        float spec = pow(max(dot(normal, h), 0), p);

        // Sum
        result += pointLights[i].color * pointLights[i].intensity * (Kd * diff + Ks * spec);
    }
    
    FragColor = vec4(result, currColor.a);
}