#version 330 core
out vec4 FragColor;

in vec3 FragPos;

uniform samplerCube depthMap;
uniform vec3 lightPos;

void main()
{
    vec3 lightToFrag = FragPos - lightPos;
    float depth = texture(depthMap, lightToFrag).r;
    FragColor = vec4(vec3(depth), 1.0);
}
