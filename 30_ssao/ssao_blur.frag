#version 330 core
out float FragColor;

in vec2 TexCoord;

uniform sampler2D textureSsao;

// Blur the SSAO texture by averaging the samples around the current fragment.
// Use the same amount of samples as there are texels in the noise texture that contains the random tangent vectors.

void main()
{
    vec2 texelSize = 1.0 / vec2(textureSize(textureSsao, 0));
    const int blurWidth = 4;
    const int blurWidthHalf = blurWidth / 2;
    int numSamples = 0;
    float result = 0.0;
    for (int x = -blurWidthHalf; x < blurWidthHalf; x++)
    {
        for (int y = -blurWidthHalf; y < blurWidthHalf; y++)
        {
            vec2 offset = vec2(float(x), float(y)) * texelSize;
            result += texture(textureSsao, TexCoord + offset).r;
            numSamples++;
        }
    }
    FragColor = result / numSamples;
}
