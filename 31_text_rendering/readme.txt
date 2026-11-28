Bitmap fonts:
All characters of a font are placed in a single large texture called bitmap font.
The character symbols of a font are called glyphs.
A character is rendered by rendering the section of the bitmap font that contains the glyph to a 2D quad.
The bitmap font background must be transparent and blending must be enabled.
Advantages:
Bitmap fonts are easy to implement and because they are pre-rasterized, they are efficient.
Disadvantages:
For each font a new bitmap font has to be created.
The system is limited to a single resolution. Zooming/ rotating will show pixelated edges.
A bitmap font usually contains only a small character set.

FreeType: https://freetype.org/
FreeType is a library that is able to load fonts, render them to bitmaps,
and provide support for several font-related operations.
The FreeType library can load TrueType fonts.
A TrueType font is a collection of character glyphs defined by mathematical equations (combinations of splines).
This allows to render characters in various sizes without any loss of quality.
A font is called face in FreeType. The font size can be set with FT_Set_Pixel_Sizes.
With FT_Load_Char a character glyph is loaded.
When using the flag FT_LOAD_RENDER, an 8-bit grayscale bitmap image is created.
It is an alpha coverage map, which means the bitmap pixel values can be directly set as the fragment's alpha component.
The bitmaps can be used to generate textures which can be rendered to 2D quads.
The quads can be positioned in relation to each other using the loaded metrics.
The default byte-alignment for the texture width in OpenGL is 4.
Because the bitmaps can have any width, the byte-alignment should be set to 1 with:
glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

Most important metrics:
width: The width of the bitmap in pixels.
height: The height of the bitmap in pixels.
bearingX/ bearingY: The offset from the vertical/ horizontal baseline to the left/ top of the glyph in pixels.
advance: The horizontal offset from the baseline to the baseline of the next glyph in 1/64 pixels.

Text-rendering methods:
Generating a texture for each glyph might not be optimal performance-wise.
Another approach would be to dynamically generate a bitmap font texture with character glyphs loaded with FreeType.
The problem with font bitmaps is that the glyphs will be pixelated when scaling or rotating.
Instead of storing rasterized pixel colors, a technique called signed distance field (SDF) fonts can be used.
Here the distance to the closest glyph outline is stored per pixel.
