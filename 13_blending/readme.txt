Blending:
Blending is a technique to implement transparency.
It is enabled with glEnable(GL_BLEND).
The standard blending equation looks like this:
color_vec_result = color_vec_source * source_factor + color_vec_dest * dest_factor
with:
color_vec_source: Source color vector. This is the color output of the fragment shader.
color_vec_dest: Destination color vector. This is the color vector that is currently stored in the color buffer.
source_factor = alpha_source
dest_factor = 1 - alpha_source
For example when a colored window with an alpha value of 0.6 is in front of another object,
the final color will be 60% the color of the window and 40% of the color of the background object.

glBlendFunc: https://registry.khronos.org/OpenGL-Refpages/gl4/html/glBlendFunc.xhtml
Set the source and destination color factor.
For a standard transparency implementation use: glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

glBlendEquation: https://registry.khronos.org/OpenGL-Refpages/gl4/html/glBlendEquation.xhtml
With this function, the blend equation can be changed.
The default is GL_FUNC_ADD, which adds source and destination color components. It usually does not need to be changed.

Render order:
Blending does not affect depth testing.
That means if a transparent object is rendered before an object that is placed behind it,
the fragments of the object in the back will not pass the depth test and will not be rendered.
To solve this, the following order should be used:
1. Draw all opaque objects
2. Sort all transparent objects
3. Draw all transparent objects in sorted order. The furthest object from the camera should be drawn first.
This is not a perfect solution, because sorting objects by their distance to the camera does not take rotations or scaling
into account. For a more accurate result, order-independent transparency techniques can be used.

Discarding Fragments:
Instead of blending, transparency can also be implemented by discarding fragments with the GLSL discard command.
It can be used for textures that consist of texels that have alpha values of either 1 or 0.
Fragments with an alpha value below a threshold, could be discarded for example.
