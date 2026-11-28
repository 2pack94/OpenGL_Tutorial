#version 330 core
out vec4 FragColor;

in vec2 TexCoord;

uniform sampler2D texture1;
uniform int postProcessingMode;

// Shader that inverts all colors
void main()
{
    FragColor = texture(texture1, TexCoord);
    FragColor = vec4(1.0 - FragColor.rgb, 1.0);
}
