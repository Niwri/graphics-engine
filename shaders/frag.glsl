#version 330 core
out vec4 FragColor;

in vec3 ourColor;
in vec2 TexCoord;
uniform sampler2D ourTexture;
uniform float colorMix; // 0.0 = only color, 1.0 = only texture

void main()
{
    vec4 texColor = texture(ourTexture, TexCoord);
    vec4 vertColor = vec4(ourColor, 1.0);
    FragColor = mix(vertColor, texColor, colorMix);
}