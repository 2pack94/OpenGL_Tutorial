Aliasing is the effect of seeing individual pixels at edges, making the edge look jagged.

Supersampling anti-aliasing (SSAA):
SSAA is a technique that temporarily uses a higher resolution render buffer.
Then when the full scene is rendered, the resolution is downsampled back to the normal resolution.
This technique is not used anymore, because it costs too much performance.

Multisample anti-aliasing or (MSAA):
Without AA, the rasterizer uses the center of a pixel as the sample point to determine if a pixel is inside the primitive.
With MSAA, each pixel is split up into multiple subsamples.
The fragment shader still only runs once per pixel for each primitive.
Color, depth and stencil values are stored per subsample.
How much the fragment color influences the color in the color buffer,
depends on how many subsamples of the pixel are inside the primitive.

Enable MSAA in OpenGL:
To use MSAA, a multisample framebuffer is needed.
In GLFW, a framebuffer with 4 subsamples per pixel can be enabled with: glfwWindowHint(GLFW_SAMPLES, 4);
In OpenGL, multisampling support is enabled by default and is manually enabled with: glEnable(GL_MULTISAMPLE);

Enable MSAA for off-screen framebuffer:
To create a multisampled framebuffer, all of its attachments must be multisampled buffers too.
A multisampled texture can be created with the glTexImage2DMultisample function,
using the GL_TEXTURE_2D_MULTISAPLE texture target.
A multisampled renderbuffer object can be created with the glRenderbufferStorageMultisample function.

Render multisampled off-screen framebuffer:
A multisampled texture cannot directly be sampled from in a shader (e.g. to render it to a quad).
A multisampled framebuffer is downsampled with glBlitFramebuffer.
This function copies a block of pixels from one framebuffer object to another, while removing the subsamples.
To render to a quad, the following steps need to be done:
1. Render scene to multisampled framebuffer.
2. Bind the multisampled framebuffer to the GL_READ_FRAMEBUFFER target.
3. Bind a framebuffer with the non-multisampled target texture color attachment to the GL_DRAW_FRAMEBUFFER target.
4. Use glBlitFramebuffer to copy the whole color buffer attached to the framebuffer bound to GL_READ_FRAMEBUFFER
to the color buffer attached to the framebuffer bound to GL_DRAW_FRAMEBUFFER.
5. Bind the default framebuffer.
6. Bind the non-multisampled texture.
7. Draw the quad.
