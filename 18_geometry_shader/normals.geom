#version 330 core
layout(triangles) in;
layout(line_strip, max_vertices = 6) out;

// Note: The input vertex position and the input normal vector is in view space.
// This shader displays the model's normal vectors.

in VS_OUT {
    vec3 normalVec;
} gs_in[];

uniform mat4 projection;

// Emit 2 vertices that form a line that represent the normal vector of the vertex.
void GenerateLine(int index)
{
    const float magnitude = 0.05;
    gl_Position = projection * gl_in[index].gl_Position;
    EmitVertex();
    gl_Position = projection * (gl_in[index].gl_Position + vec4(gs_in[index].normalVec, 0.0) * magnitude);
    EmitVertex();
    EndPrimitive();
}

void main()
{
    // Draw a line that represents the normal vector for each vertex in the triangle primitive
    GenerateLine(0);
    GenerateLine(1);
    GenerateLine(2);
}
