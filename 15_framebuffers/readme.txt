Framebuffer:
A framebuffer consists of a color buffer, depth buffer and a stencil buffer.
An application can have multiple framebuffers.
And instead of rendering a framebuffer directly to the screen, it can be used as off-screen framebuffer.
This enables to apply post-processing effects like Bloom, Motion blur, etc. before rendering to the screen.
Having multiple framebuffers can be used to implement mirrors, screens that display a camera output, etc.
A framebuffer object (FBO) can be created with glGenFramebuffers.

glBindFramebuffer: https://registry.khronos.org/OpenGL-Refpages/gl4/html/glBindFramebuffer.xhtml
Bind a framebuffer. All subsequent read and write framebuffer operations will affect the currently bound framebuffer.

Framebuffer attachments:
An attachment can be made with textures or renderbuffer objects (RBO).
For a framebuffer to be complete, it needs at least one texture attachment.
Every attachment must also be complete (reserved memory).
Every buffer must have the same number of samples (see 20_anti_aliasing).

glFramebufferTexture2D: https://registry.khronos.org/OpenGL-Refpages/gl4/html/glFramebufferTexture.xhtml
Attach a texture to a framebuffer attachment point.
Attachment points are: GL_COLOR_ATTACHMENTi, GL_DEPTH_ATTACHMENT, GL_STENCIL_ATTACHMENT, GL_DEPTH_STENCIL_ATTACHMENT
    GL_COLOR_ATTACHMENTi: i is the number of color buffer attachment
    GL_DEPTH_STENCIL_ATTACHMENT: A texture's format can be configured to contain combined depth and stencil values
After rendering to a framebuffer with a texture used as color attachment,
this texture can be mapped to a shape which can then be rendered to the screen.

Renderbuffer objects:
A renderbuffer object can be used as a framebuffer attachment.
They are faster than textures, but they cannot be read/ sampled from.
They are ideally used for stencil and depth attachments, if they are only used for testing and not for sampling.
A renderbuffer object can be created with glGenRenderbuffers and bound with glBindRenderbuffer.

glRenderbufferStorage: https://registry.khronos.org/OpenGL-Refpages/gl4/html/glRenderbufferStorage.xhtml
Create the storage for the Renderbuffer object.
internalformat must be a color-renderable, depth-renderable, or stencil-renderable format:
    https://registry.khronos.org/OpenGL-Refpages/gl4/html/glTexImage2D.xhtml

glFramebufferRenderbuffer: https://registry.khronos.org/OpenGL-Refpages/gl4/html/glFramebufferRenderbuffer.xhtml
Attach a renderbuffer object to a framebuffer attachment point.
The attachment points are the same as in glFramebufferTexture2D.

Kernel effects:
A kernel (or convolution matrix) is centered on the current pixel.
Surrounding pixel values are multiplied by its kernel values and added together to form a single value.
Most kernels are a 3x3 matrix and it's kernel values add up to 1.
That means for every pixel, its 8 surrounding pixels are used to calculate a new pixel value.
If the kernel values don't add up to 1, it means the resulting image gets brighter or darker than the original.
Kernel effects can be used to implement Blur, edge-detection, Sharpness, etc.
