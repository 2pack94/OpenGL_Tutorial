#version 420 core
layout(location = 0) in vec3 aPos;

// Uniform block with a std140 layout and a block binding index of 0.
layout(std140, binding = 0) uniform Matrices
{
    mat4 view;
    mat4 projection;
};
uniform mat4 model;

void main()
{
    gl_Position = projection * view * model * vec4(aPos, 1.0);
}
