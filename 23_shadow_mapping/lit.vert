#version 330 core
layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aNormalVec;
layout(location = 2) in vec2 aTexCoord;

out vec3 FragPos;
out vec3 NormalVec;
out vec2 TexCoord;
out vec4 FragPosLightSpace;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;
uniform mat3 normal;
uniform mat4 lightSpace;

void main()
{
    FragPos = vec3(view * model * vec4(aPos, 1.0));
    NormalVec = normalize(normal * aNormalVec);
    TexCoord = aTexCoord;

    // Transform vertex position to light clip space
    FragPosLightSpace = lightSpace * model * vec4(aPos, 1.0);

    gl_Position = projection * vec4(FragPos, 1.0);
}
