Bloom:
Bloom is a post-processing effect that makes bright regions of the scene appear to glow or bleed light.
This gives the viewer the illusion these light sources or regions are very bright.
First the scene is rendered as usual and both the scene's color buffer and an image of the scene with
only its bright regions visible are extracted.
This extracted bright color image is then blurred and the result is added on top of the original scene image.
It's best to use HDR with Bloom, because the brightness threshold can then be specified outside the range of [0,1].

Extracting bright color:
Multiple Render Targets (MRT) allow to specify more than one fragment shader output.
So the default and bright colors image can be extracted in a single render pass.
Multiple color buffers can be attached to a framebuffer object by using GL_COLOR_ATTACHMENTi
(where i is the attachment number) in the function glFramebufferTexture2D.
The function glDrawBuffers must be used to enable rendering to multiple color buffers.
In the fragment shader, multiple output layout qualifiers can be used:
layout(location = output_index) out vec4 outColor;
With this, it can be controlled to which color buffer a fragment is written to.
The bright color threshold is implemented by comparing the fragment luminance to a threshold value.

Gaussian blur:
Gaussian blur uses weights defined by the Gaussian curve (also known as a bell-shaped curve or normal distribution)
to blur the current fragment.
Using these weights gives more natural looking results.
Instead of using a kernel with a (x,x) matrix that contains values from a 2 dimensional Gaussian curve equation,
two-pass Gaussian blur is used.
First all fragments are blurred horizontally. The resulting texture is then blurred vertically.
Instead of sampling x * x times for each fragment, with two-pass Gaussian blur only x + x samples per fragment are required.
The result is exactly the same compared to using a kernel, because the 2D Gaussian function is separable
into the product of two 1D Gaussian functions: G(x,y) = G_x​(x) * G_y​(y)

Ping-Pong framebuffers:
To implement multiple blur passes, ping-pong framebuffers are used.
The scene texture is first blurred into the first framebuffer.
The first framebuffer's color buffer is then blurred into the second framebuffer.
Multiple iterations of this two-pass blur can be used to make the bloom effect stronger.

Final fragment shader:
The normal scene color buffer and the last written ping-pong color buffer are the input textures of the
final fragment shader that renders to a screen quad.
Both textures are additively blended. The result is then tone mapped to get the final result.
