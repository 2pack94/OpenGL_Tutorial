#version 330 core
// Note that TexCoord gets interpolated like all fragment shader input values.
in vec2 TexCoord;

out vec4 FragColor;

// Texture objects can be passed to the shader via uniform sampler2D
uniform sampler2D texture1;
uniform sampler2D texture2;

void main()
{
    // The texture function samples the corresponding color value using the configured texture parameters.
    // The mix function linearly interpolates between the 2 input values based on the third parameter.
    // 0.2 means 80% of the first input color is used.
    FragColor = mix(texture(texture1, TexCoord), texture(texture2, TexCoord), 0.2);
}
