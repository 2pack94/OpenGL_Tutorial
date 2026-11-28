Depth testing ##############
Depth buffer (Z-buffer):
A window application can request to create a depth buffer inside the GPU. GLFW does this automatically.
A depth buffer contains depth (z) values for every fragment.
If the current fragment is behind the fragment in the depth buffer the fragment is rejected,
otherwise it will be written to the color buffer and overwrite the z value in the depth buffer.
Depth testing is enabled with glEnable(GL_DEPTH_TEST).
Before rendering each frame, the depth buffer should be cleared with glClear(GL_DEPTH_BUFFER_BIT).

Early depth testing:
Modern GPUs use early depth testing that allows the depth test to run before the fragment shader after rasterization.
Whenever it is clear that a fragment is behind other objects, the fragment can be discarded.
Early depth testing replaces the depth testing after the fragment shader.
In some cases early depth testing will be disabled. E.g. when writing to gl_FragDepth or using discard in the fragment shader.

(Temporarily) disable writing into the depth buffer:
glDepthMask(GL_FALSE);

Set the depth comparison function with glDepthFunc: https://registry.khronos.org/OpenGL-Refpages/gl4/html/glDepthFunc.xhtml

Depth value precision:
The depth buffer contains depth values between 0.0 and 1.0 which are compared with the z value of gl_FragCoord.
The perspective projection matrix transforms z values from view space to clip space in a non-linear fashion.
Small view space z values are mapped to a larger range in clip space than lager ones.
That means that the depth precision is high for points near the camera's near plane and small for points further away.

z-fighting:
If 2 planes are very close to each other or are even exactly coplanar, the depth buffer will not be able to determine which
of the planes are closer to the camera (depending on the depth buffer precision in bits).
z-fighting is more noticeable on objects that are far away from the camera.
It can be prevented by not placing objects directly on top of each other by offsetting them slightly.
It can be reduced by e.g. setting the near plane further away or by increasing the depth buffer bit precision.

Stencil testing ##############
Stencil buffer:
A window application can request to create a stencil buffer inside the GPU. GLFW does this automatically.
A stencil buffer usually contains 8 bits per stencil value.
Stencil testing is performed after the fragment shader and before depth testing.
Stencil testing is enabled with glEnable(GL_STENCIL_TEST).
Before rendering each frame, the stencil buffer should be cleared with glClear(GL_STENCIL_BUFFER_BIT).

glStencilMask: https://registry.khronos.org/OpenGL-Refpages/gl4/html/glStencilMask.xhtml
Set a bitmask that is ANDed with any stencil value before it is written to the buffer.
By using a bitmask of 0x00 or 0xFF, this can be used to enable and disable writing to the stencil buffer.

glStencilFunc: https://registry.khronos.org/OpenGL-Refpages/gl4/html/glStencilFunc.xhtml
Set a stencil test function that determines whether a fragment passes or is discarded.

glStencilOp: https://registry.khronos.org/OpenGL-Refpages/gl4/html/glStencilOp.xhtml
Set a function that updates the stencil buffer for each of the 3 different conditions:
    sfail: action to take if the stencil test fails.
    dpfail: action to take if the stencil test passes, but the depth test fails.
    dppass: action to take if both the stencil and the depth test pass.

Object outlining:
Object outlining can be implemented by using the stencil buffer.
First one or more objects are drawn normally while also setting all stencil values for their fragments to 1.
Then a slightly upscaled version of the objects is drawn, using a fragment shader that outputs the outline color.
The stencil function must be set so only fragments are drawn where the stencil buffer does not have a stencil value of 1.
This has the effect of drawing a border around the objects.
