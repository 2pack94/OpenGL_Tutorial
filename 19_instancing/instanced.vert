#version 330 core
layout(location = 0) in vec3 aPos;
layout(location = 2) in vec2 aTexCoord;
// This vertex attribute will be updated per instance instead of per vertex.
// Note that a mat4 vertex attribute takes up 4 vertex attribute locations (in this case 3, 4, 5, 6).
layout(location = 3) in mat4 aInstanceMatrix;

out vec2 TexCoord;

uniform mat4 view;
uniform mat4 projection;

void main()
{
    TexCoord = aTexCoord;
    gl_Position = projection * view * aInstanceMatrix * vec4(aPos, 1.0);
}
