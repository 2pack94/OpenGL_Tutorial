#version 330 core
out vec4 FragColor;

in vec2 TexCoord;

uniform sampler2D hdrBuffer;
uniform bool enableHdr;
uniform float exposure;

// Convert an RGB color value to a luminance scalar value.
float luminance(vec3 color)
{
    return color.r * 0.2126 + color.g * 0.7152 + color.b * 0.0722;
}

// Change the luminance of colorIn to luminanceOut
vec3 changeLuminance(vec3 colorIn, float luminanceOut)
{
    float luminanceIn = luminance(colorIn);
    return colorIn * (luminanceOut / luminanceIn);
}

void main()
{
    vec3 hdrColor = texture(hdrBuffer, TexCoord).rgb;
    if (enableHdr)
    {
        // Reinhard tone mapping applied to luminance
        float luminanceHdr = luminance(hdrColor) * exposure;
        float luminanceLdr = (luminanceHdr) / (1.0 + luminanceHdr);
        vec3 result = changeLuminance(hdrColor, luminanceLdr);
        FragColor = vec4(result, 1.0);
    }
    else
    {
        // Clamp HDR color values.
        FragColor = vec4(hdrColor, 1.0);
    }
}
