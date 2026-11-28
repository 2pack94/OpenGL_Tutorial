#version 330 core
out vec4 FragColor;

in vec2 TexCoord;

uniform sampler2D image;
uniform bool horizontalBlur;

// weights extracted from a gaussian curve
const float weights[] = float[] (0.2270270270, 0.1945945946, 0.1216216216, 0.0540540541, 0.0162162162);

// Two-pass Gaussian blur
void main()
{
    // Get texel size to be used as texture offset.
    vec2 tex_offset = 1.0 / textureSize(image, 0);
    vec3 result = texture(image, TexCoord).rgb * weights[0];
    if (horizontalBlur)
    {
        for (int i = 1; i < weights.length(); i++)
        {
            result += texture(image, TexCoord + vec2(tex_offset.x * i, 0.0)).rgb * weights[i];
            result += texture(image, TexCoord - vec2(tex_offset.x * i, 0.0)).rgb * weights[i];
        }
    }
    else // vertical blur
    {
        for (int i = 1; i < weights.length(); i++)
        {
            result += texture(image, TexCoord + vec2(0.0, tex_offset.y * i)).rgb * weights[i];
            result += texture(image, TexCoord - vec2(0.0, tex_offset.y * i)).rgb * weights[i];
        }
    }
    FragColor = vec4(result, 1.0);
}
