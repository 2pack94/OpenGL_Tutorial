Geometry shader: https://wikis.khronos.org/opengl/Geometry_Shader
The geometry shader takes vertices that form a primitive as input.
The input vertex coordinates are in clip space.

Input #########
layout(input_primitive​) in;

Geometry shader input primitives and their corresponding OpenGL primitives:
points              | GL_POINTS                                           | 1 vertex
lines               | GL_LINES, GL_LINE_STRIP, GL_LINE_LOOP               | 2 vertices
lines_adjacency     | GL_LINES_ADJACENCY, GL_LINE_STRIP_ADJACENCY         | 4 vertices
triangles           | GL_TRIANGLES, GL_TRIANGLE_STRIP, GL_TRIANGLE_FAN    | 3 vertices
triangles_adjacency | GL_TRIANGLES_ADJACENCY, GL_TRIANGLE_STRIP_ADJACENCY | 6 vertices

Input variables:
Every input variable that comes from the vertex shader becomes an array where each element
corresponds to 1 vertex from the input primitive.
It is often convenient to use an output interface block for the vertex shader output variables.
It will become an input interface block array in the geometry shader.

Built-in input variables:
in gl_PerVertex
{
    vec4 gl_Position;
    float gl_PointSize;
    float gl_ClipDistance[];
} gl_in[];

Output #########
layout(output_primitive​, max_vertices = vert_count​) out;

Output primitives:
points
line_strip: Draws N - 1 line segments from N vertices
triangle_strip: Draws N - 2 triangles from N vertices

Output variables:
After writing all output variables for a vertex, EmitVertex() is called.
To end a primitive and start a new one, EndPrimitive() is called.

Built-in output variables:
out gl_PerVertex
{
    vec4 gl_Position;
    float gl_PointSize;
    float gl_ClipDistance[];
};
This interface block is defined without an instance name, so prefixing the names is not required.
