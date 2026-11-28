#version 330 core
out vec4 FragColor;

in vec2 TexCoord;

uniform sampler2D texture1;
uniform int postProcessingMode;

// Shader that displays everything in grayscale.
// The color weighting factors are based on the eye's color sensitivity.
void main()
{
    FragColor = texture(texture1, TexCoord);
    float average = 0.2126 * FragColor.r + 0.7152 * FragColor.g + 0.0722 * FragColor.b;
    FragColor = vec4(vec3(average), 1.0);
}
