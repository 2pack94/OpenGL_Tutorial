#version 330 core
layout(triangles) in;
layout(triangle_strip, max_vertices=18) out;

uniform mat4 lightSpace[6];

out vec4 FragPos;

void main()
{
    // Loop over cubemap faces
    for (int face = 0; face < 6; face++)
    {
        // Built-in variable that specifies to which face to render
        gl_Layer = face;
        // Loop over triangle vertices
        for (int i = 0; i < 3; i++)
        {
            // Output FragPos in world space per vertex
            FragPos = gl_in[i].gl_Position;
            gl_Position = lightSpace[face] * FragPos;
            EmitVertex();
        }
        EndPrimitive();
    }
}
