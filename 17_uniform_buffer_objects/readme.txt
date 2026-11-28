GLSL Interface blocks: https://wikis.khronos.org/opengl/Interface_Block_(GLSL)
Interface blocks are useful to group shader variables together.

Uniform buffer objects (UBO): https://wikis.khronos.org/opengl/Uniform_Buffer_Object
Uniform buffer objects allow to declare a set of global uniform variables that are the same in every shader program.

Uniform block layout: https://registry.khronos.org/OpenGL/specs/gl/GLSLangSpec.4.60.html#uniform-and-shader-storage-block-layout-qualifiers
The layout defines the size (in bytes) and the offset (from the start of the block) of each uniform variable in the block.
This is important to be able to fill the buffer with data, using function like glBufferData or glBufferSubData.
shared layout:
    The offsets are defined by the hardware and consistently shared between multiple shader programs.
    Offset information can be queried with the function glGetUniformIndices.
std140 layout:
    Offsets are standardized governed by a set of rules.
The uniform block layout can be set like this:
    layout(std140) uniform BlockName

UBO linking:
To link a UBO to a uniform block in a shader, both need to link to the same binding index.
The uniform block binding index can be set directly in the shader like this:
    layout(binding = 3) uniform BlockName
The function glBindBufferBase or glBindBufferRange can be used to link the UBO to a binding index:
https://registry.khronos.org/OpenGL-Refpages/gl4/html/glBindBufferBase.xhtml
https://registry.khronos.org/OpenGL-Refpages/gl4/html/glBindBufferRange.xhtml
With the function glBindBufferRange, only a part of an UBO can be linked to a binding index.
Instead of setting the uniform block binding index in the shader,
the functions glUniformBlockBinding and glGetUniformBlockIndex can be used.
