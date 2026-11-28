#version 330 core
layout(points) in;
layout(triangle_strip, max_vertices = 5) out;

// Geometry shader that takes 1 vertex position and color and outputs 3 triangles that represent a house.
// The houses are always facing the viewer, because only the position was multiplied with view and projection matrix,
// instead of multiplying with view and projection matrix after adding the offset.

in VS_OUT {
    vec3 color;
} gs_in[];

out vec3 fragColor;

void main() {
    vec4 position = gl_in[0].gl_Position;
    fragColor = gs_in[0].color;
    // 1: bottom-left
    gl_Position = position + vec4(-0.2, -0.2, 0.0, 0.0);
    EmitVertex();
    // 2: bottom-right
    gl_Position = position + vec4(0.2, -0.2, 0.0, 0.0);
    EmitVertex();
    // 3: top-left (first triangle: 123)
    gl_Position = position + vec4(-0.2, 0.2, 0.0, 0.0);
    EmitVertex();
    // 4: top-right (second triangle: 234)
    gl_Position = position + vec4(0.2, 0.2, 0.0, 0.0);
    EmitVertex();
    // 5: top (third triangle: 345)
    gl_Position = position + vec4(0.0, 0.4, 0.0, 0.0);
    // Give the last vertex a white color
    fragColor = vec3(1.0, 1.0, 1.0);
    EmitVertex();
    EndPrimitive();
}
