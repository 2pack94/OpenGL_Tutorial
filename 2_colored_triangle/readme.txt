Shader input and output:
To send data from one shader to another, an output has to be declared in the sending shader
and a similar input in the receiving shader.
When the types and the names are equal on both sides OpenGL will link those variables together.

GLSL vectors: https://registry.khronos.org/OpenGL/specs/gl/GLSLangSpec.4.60.html#vector-components
Vector components can be selected by following the variable name with a period (.) and then the component name.
Supported component names are:
    x, y, z, w: Useful when accessing vectors that represent points or normals
    r, g, b, a: Useful when accessing vectors that represent colors
    s, t, p, q: Useful when accessing vectors that represent texture coordinates
Example Usage:
vec4 firstVec = vec4(0.5, 0.7, 0.1, 0.0);
vec3 secondVec = firstVec.zyw;
vec4 thirdVec = vec4(firstVec.xyz, 1.0);

Uniforms: https://registry.khronos.org/OpenGL/specs/gl/GLSLangSpec.4.60.html#uniform-variables
Uniforms are another way to pass data from the application on the CPU to the shaders on the GPU.
Uniforms are defined per shader program and can be accessed from any shader.
They are defined with the family of glUniform functions in the application and with the uniform keyword in the shader.

GLSL built-in Variables: https://wikis.khronos.org/opengl/Built-in_Variable_(GLSL)
Different input or output built-in variables are available at different shader stages.
Built-in variables start with "gl_".

Fragment interpolation:
The rasterizer converts vertices to pixels.
It determines the position of each fragment based on where it resides on the primitive.
Based on that position, it interpolates the input values for the fragment shader.
For example on a line where the upper point has a green color and the lower point a blue color.
If the fragment shader processes a fragment that resides at 70% of the line,
its resulting color input attribute would be 30% blue and 70% green.
