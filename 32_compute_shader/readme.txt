Compute shader: https://wikis.khronos.org/opengl/Compute_Shader
The compute shader stage is not part of the graphics pipeline and can be used for
general purpose computing tasks on the GPU (GPGPU-Programming).
Data can be passed to the compute shader via texture access, image loads or shader storage buffers (SSBOs).
The data computed in the compute shader can be written to an image or shader storage buffer.

Compute space:
The space the compute shader is operating on is defined by work groups.
The work group space is three-dimensional (x, y, z).
Each work group has the same local size which is also three-dimensional.
The amount of compute shader invocations is the product of work group dimensions times the product of the local size.
Work groups are executed completely independently and in unspecified order.
Individual shader invocations within a work group are executed as a unit with shared memory and synchronization mechanisms.

Work group performance:
The local size defines the number of threads inside a work group.
Nvidia GPUs execute threads in warps which is usually 32 threads.
Threads in a warp are accessing shared contiguous memory, which is fast.
To fully utilize the warps, the local size (product of each dimension) should ideally be a multiple of 32.
The local size is often chosen based on the data layout.
If the local size gets too big, this can have the following disadvantages:
- More threads must be synchronized, which increases overhead
- Fewer work groups may be able to run in parallel
- Less efficient load balancing, which increases the risk of idle GPU cores.

Implementation in OpenGL:
The local size can be set inside the shader:
layout(local_size_x = <X>, local_size_y = <Y>, local_size_z = <Z>) in;
The compute shader can be launched with glDispatchCompute: https://registry.khronos.org/OpenGL-Refpages/gl4/html/glDispatchCompute.xhtml
The parameters define the number of work groups in each dimension.

GLSL Built-in variables:
uvec3 gl_NumWorkGroups: Contains the number of work groups passed to the dispatch function.
uvec3 gl_WorkGroupID: Current work group for this shader invocation.
uvec3 gl_LocalInvocationID: Current invocation of the shader within the work group.
uvec3 gl_GlobalInvocationID: Uniquely identifies this particular invocation of the compute shader among all invocations
    of this compute dispatch call. It gets calculated like this:
    gl_WorkGroupID * gl_WorkGroupSize + gl_LocalInvocationID;
uint gl_LocalInvocationIndex: 1D version of gl_LocalInvocationID. It gets calculated like this:
    gl_LocalInvocationID.z * gl_WorkGroupSize.x * gl_WorkGroupSize.y +
    gl_LocalInvocationID.y * gl_WorkGroupSize.x +
    gl_LocalInvocationID.x;

Explicit uniform location:
layout(location = 0) uniform float varName;
Using an explicit uniform location is optional.
This makes it possible to hardcode the location in the host program instead of using glGetUniformLocation,
to save processing time.

Image load/ store: https://wikis.khronos.org/opengl/Image_Load_Store
The uniform image2D allows to bind a 2D image to a shader.
image2D has the following differences to sampler2D:
- Can be used for read and/ or write (imageLoad/ imageStore)
- Raw data access without filtering or mipmap levels
- Uses absolute integer texel coordinates instead of normalized coordinates
- Needs manual synchronization
These properties make it ideal to be used in a compute shader.
When declaring a uniform image2D, a format qualifier (if not writeonly) and a binding qualifier need to be used, e.g.:
layout(rgba32f, binding = 0) uniform image2D imageName;
To bind the image, use glBindImageTexture: https://registry.khronos.org/OpenGL-Refpages/gl4/html/glBindImageTexture.xhtml

Synchronization: https://wikis.khronos.org/opengl/Memory_Model#Incoherent_memory_access
Writes to an image via imageStore are incoherent memory accesses.
That means that subsequent reads from that memory are not automatically guaranteed to see these changes.
To wait until all writes to the image have finished, the following function can be called:
glMemoryBarrier(GL_SHADER_IMAGE_ACCESS_BARRIER_BIT)

Other compute shader applications:
Particle or cloth simulations manipulate geometry. This is usually implemented with shader storage buffers.
