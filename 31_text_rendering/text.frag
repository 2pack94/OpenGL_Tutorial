#version 330 core
out vec4 FragColor;

in vec2 TexCoord;

uniform sampler2D glyphTexture;
uniform vec3 textColor;

void main()
{
    // The fragment will be transparent for the glyph's background and non-transparent for the glyph's pixels.
    vec4 fragGlyph = vec4(1.0, 1.0, 1.0, texture(glyphTexture, TexCoord).r);
    FragColor = vec4(textColor, 1.0) * fragGlyph;
}
