#version 330 core
// The vertex position (vec2) and the texture coordinates (vec2) are both combined into one vec4 vertex attribute.
layout(location = 0) in vec4 vertex;

out vec2 TexCoord;

uniform mat4 projection;

void main()
{
    // Perform orthographic perspective projection.
    gl_Position = projection * vec4(vertex.xy, 0.0, 1.0);
    TexCoord = vertex.zw;
}
