LearnOpenGL Website:
https://learnopengl.com/Introduction
https://web.archive.org/web/20260102015347/https://learnopengl.com/Introduction

OpenGL:
OpenGL is a specification, developed and maintained by the Khronos Group.
The OpenGL implementation/ library comes with the graphics card driver.
OpenGL has a core profile and a compatibility profile.
The compatibility profile contains deprecated functionality for backwards compatibility.
OpenGL/ GLSL documentation: https://registry.khronos.org/OpenGL/index_gl.php
OpenGL function documentation: https://registry.khronos.org/OpenGL-Refpages/gl4/

GLFW:
GLFW is an API for creating windows, contexts and surfaces, reading input, handling events, etc. (which is not part of OpenGL)

GLAD:
GLAD is an open source library to find the location of OpenGL functions in the graphics card driver at runtime.

Double buffering:
Windowing applications (like the ones created with GLFW) use a double buffer for rendering.
Each window application manages their own color buffer in the GPU VRAM. It consists of a front- and back buffer.
The front buffer contains the final output image, while all the rendering commands draw to the back buffer.
At the end of the rendering loop these buffers are swapped.
The graphics card composes the final framebuffer (also a double buffer) that is shown on the screen
from all the application's framebuffers.
Double buffering reduces screen flickering/ artifacts/ screen tearing,
because a render loop might contain multiple render commands so the buffer is not created immediately.

Render Pipeline:
The OpenGL render pipeline can be divided into two large parts: the first transforms 3D coordinates
into 2D coordinates and the second part transforms the 2D coordinates into actual colored pixels.
Shaders are programs that run on the GPU to modify data in the render pipeline.
OpenGL shaders are written in the OpenGL Shading Language (GLSL)

Vertex input:
The input to the render pipeline is an array called vertex data.
Each vertex is defined by vertex attributes that can contain any data, e.g. a 3D position, a color value, etc.
The function glVertexAttribPointer is used to specify how to interpret the vertex data.
It configures what part of the input data belongs to which vertex attribute in the vertex shader.
OpenGL's draw commands also have a mode parameter that specifies what kind of primitive to render.
For example the data could be rendered e.g. as points (GL_POINTS), triangles (GL_TRIANGLES), line (GL_LINE_STRIP), etc.

The render pipeline has the following main stages:
1. Vertex shader: https://wikis.khronos.org/opengl/Vertex_Shader
The vertex shader is the first part of the pipeline. It takes a single vertex as input.
The main output of the vertex shader is made with the built-in variable gl_Position and contains the 3D vertex coordinates.

2. Geometry shader: https://wikis.khronos.org/opengl/Geometry_Shader
The geometry shader is optional and takes vertices that form a primitive as input.
It can transform vertices or add new vertices to create new primitives.

3. Primitive assembly: https://wikis.khronos.org/opengl/Primitive_Assembly
All the vertices from the vertex (or geometry) shader that form one or more primitives are assembled
into a sequence of base primitives.

4. Coordinate transformations:
The following steps are performed in this order (see: 5_coordinate_systems):
    Clipping
    Perspective divide
    Viewport transform
After perspective divide, the vertex positions are in normalized device coordinates (NDC)
that range between -1.0 and 1.0 on all 3 axes (x, y and z).
The (0,0) coordinate is in the center of the screen, the positive y-axis points up,
the positive x-axis points to the right and the positive z-axis points towards the viewer (right-handed coordinate system).

5. Rasterization:
The input to the rasterizer are screen space coordinates that were linearly mapped from the NDC coordinates.
The (0,0) coordinate is in the bottom-left corner.
The primitives are mapped to the corresponding pixels on the screen.
A fragment contains all data required for rendering a pixel.
All fragments that are outside the view are clipped.

6. Fragment shader: https://wikis.khronos.org/opengl/Fragment_Shader
The fragment shader calculates the final color of a pixel by using information about texture, lighting, etc.

7. Depth test, Stencil test, Alpha test: https://wikis.khronos.org/opengl/Per-Sample_Processing
This stage checks the depth, stencil and alpha value of the fragment.
The depth value determines if the current fragment is in front or behind other objects.
The alpha values (opacity) are checked and overlapping objects are blended together accordingly.

Shader program:
The vertex shader, geometry shader and fragment shader can be programmed by the developer to replace the default shader.
All other things in between are fixed-functionality and cannot be changed.
Before using a shader, its source code has to be compiled at run-time to create a shader object.
The compiled shaders have to be linked to a shader program object.
After activating it, its shaders will be used in render calls.

OpenGL buffers:
OpenGL uses different types of buffers to send data from the CPU to the GPU memory.
When creating a buffer, the buffer name is returned as an integer.
This buffer can be bound to a buffer binding point which defines the type of the buffer.
As long as a buffer is bound, any buffer calls made to the buffer binding point will modify the currently bound buffer.

Vertex buffer object (VBO):
VBOs can store a large amount of vertex data.

Element buffer object (EBO):
An EBO stores indices that OpenGL uses to decide in which order to draw the vertices.
This indexbuffer allows to reduce the number of vertices in the VBO.
For example drawing a rectangle requires drawing 2 triangles next to each other, requiring 6 vertices in the VBO.
When using an EBO, the overlapping vertices can be removed from the VBO, resulting in 4 vertices.

Vertex array object (VAO):
Binding and configuring the VBO and EBO technically has do be done every time before drawing an object.
All this configuration can be stored inside a VAO however, so it needs to be performed only once.
Before drawing the object the VAO can be bound again to use the configuration stored in it.
The VAO stores the following:
- VBO Binding
- Vertex Attribute Pointers (created with glVertexAttribPointer)
- EBO Binding
