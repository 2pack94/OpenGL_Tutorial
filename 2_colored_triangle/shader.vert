#version 330 core
// The position vertex attribute is at location 0
layout(location = 0) in vec3 aPos;
// The color vertex attribute is at location 1
layout(location = 1) in vec3 aColor;

// Output a color to the fragment shader
out vec3 triColor;

// Use this uniform value to move the triangle to the right
uniform float xOffset;

void main()
{
    gl_Position = vec4(aPos, 1.0) + vec4(xOffset, 0.0, 0.0, 0.0);
    // Set triColor to the input color from the vertex data
    triColor = aColor;
}
