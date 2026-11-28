#version 330 core
out vec4 FragColor;

in vec2 TexCoord;

uniform sampler2D texture1;
uniform int postProcessingMode;

// Shader that implements different post-processing effects depending on the kernel used.

// Specifies the distance to the current texel that should be used when sampling surrounding texels for the kernel effect.
const float offset = 1.0 / 600.0;

void main()
{
    vec2 offsets[9] = vec2[](
        vec2(-offset,  offset), // top-left
        vec2( 0.0f,    offset), // top-center
        vec2( offset,  offset), // top-right
        vec2(-offset,  0.0f),   // center-left
        vec2( 0.0f,    0.0f),   // center-center
        vec2( offset,  0.0f),   // center-right
        vec2(-offset, -offset), // bottom-left
        vec2( 0.0f,   -offset), // bottom-center
        vec2( offset, -offset)  // bottom-right
    );
    float kernel[9];
    if (postProcessingMode == 3)
    {
        // Sharpening kernel
        kernel = float[](
            -1, -1, -1,
            -1,  9, -1,
            -1, -1, -1
        );
    }
    else if (postProcessingMode == 4)
    {
        // Blur kernel
        kernel = float[](
            1.0 / 16, 2.0 / 16, 1.0 / 16,
            2.0 / 16, 4.0 / 16, 2.0 / 16,
            1.0 / 16, 2.0 / 16, 1.0 / 16
        );
    }
    else if (postProcessingMode == 5)
    {
        // Edge detection kernel
        kernel = float[](
            1,  1, 1,
            1, -8, 1,
            1,  1, 1
        );
    }

    vec3 texSample[9];
    for (int i = 0; i < offsets.length(); i++)
        texSample[i] = texture(texture1, TexCoord + offsets[i]).rgb;

    vec3 result = vec3(0.0);
    for (int i = 0; i < texSample.length(); i++)
        result += texSample[i] * kernel[i];
    FragColor = vec4(result, 1.0);
}
