#version 330 core
out vec4 FragColor;

in vec2 TexCoord;

uniform sampler2D tex;

void main()
{
    vec3 result = texture(tex, TexCoord).rgb;
    FragColor = vec4(result, 1.0);
}
