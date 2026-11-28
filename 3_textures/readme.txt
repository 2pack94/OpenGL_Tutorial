Textures:
To map a texture to a shape, each vertex needs to have a 2D texture coordinate associated with it
that specifies what part of the texture image to sample from.
Fragment interpolation then does the rest for the other fragments.
Texture coordinates start at (0,0) for the bottom left corner of a texture image
to (1,1) for the top right corner of a texture image.

Texture wrapping:
Texture wrapping occurs when texture coordinates are outside of the range from [0,0] to [1,1].
Texture wrapping modes: https://registry.khronos.org/OpenGL-Refpages/gl4/html/glTexParameter.xhtml
    GL_REPEAT: The default behavior for textures. Repeats the texture image.
    GL_CLAMP_TO_BORDER: Coordinates outside the range are now given a user-specified border color.
    etc.

Texture Filtering:
Texture filtering is the method used to determine the color for a texture mapped pixel,
using the colors of texture pixels (texels) that are nearby the current texture coordinate.
Texture Filtering modes: https://registry.khronos.org/OpenGL-Refpages/gl4/html/glTexParameter.xhtml
    GL_NEAREST: Nearest neighbor or point filtering. Selects the texel that center is closest to the texture coordinate.
    GL_LINEAR: (bi)linear filtering. Uses an interpolated value from the texture coordinate's neighboring texels.
The texture filtering mode can be set independently for the texture magnifying and minifying function.
The texture minifying function is used e.g. when the object is far away and
the texture magnifying function is used e.g. when the object close to the camera (depending on the texture resolution).

Mipmaps:
A Mipmap is a collection of texture images where each subsequent texture is twice as small compared to the previous one.
A collection of mipmapped textures for a texture image can be created with glGenerateMipmap.
OpenGL will automatically choose the mipmap texture that best suits the distance to the object.
This avoids the problem of having to find the texture color from a high resolution texture
for a fragment of an object that only consists of a few fragments on the screen.
This reduces aliasing and increases render speed.
The texture minifying function can be set to use 1 of the 4 mipmap modes: https://registry.khronos.org/OpenGL-Refpages/gl4/html/glTexParameter.xhtml

Texture loading:
For texture loading the single header file library stb_image.h is used. It can load the most popular file formats.
https://github.com/nothings/stb/blob/master/stb_image.h

Texture units:
A texture unit specifies the location of a texture which can then be accessed in the fragment shader.
The texture unit GL_TEXTURE0 is always activated by default.
Texture units allow to use more than 1 texture in the fragment shader.

Texture orientation:
OpenGL expects the 0.0 y-coordinate to be on the bottom of the image,
but images usually have the 0.0 y-coordinate at the top.
So when importing, the texture needs to be flipped on the y-axis.
This can be done with the function call: stbi_set_flip_vertically_on_load(true)
