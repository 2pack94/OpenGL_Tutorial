#version 330 core
out vec4 FragColor;

in vec2 TexCoord;

uniform sampler2D textureSsao;

void main()
{
    float ssao = texture(textureSsao, TexCoord).r;
    FragColor = vec4(vec3(ssao), 1.0);
}
