#version 330 core
layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aNormalVec;
layout(location = 2) in vec2 aTexCoord;

out vec3 FragPos;
out vec3 FragPosWorld;
out vec3 NormalVec;
out vec2 TexCoord;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;
uniform mat3 normal;
uniform bool reverseNormals;

void main()
{
    FragPosWorld = vec3(model * vec4(aPos, 1.0));
    FragPos = vec3(view * vec4(FragPosWorld, 1.0));
    NormalVec = normalize(normal * aNormalVec);
    if (reverseNormals)
        NormalVec = -NormalVec;
    TexCoord = aTexCoord;

    gl_Position = projection * vec4(FragPos, 1.0);
}
