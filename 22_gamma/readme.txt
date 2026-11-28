https://blog.johnnovak.net/2016/09/21/what-every-coder-should-know-about-gamma/

Physical vs perceptual linearity:
The human eye is more susceptible to changes in dark colors.
Doubling the emitted photons of a light source is not perceived as twice the brightness.
Cameras or Scanners produce intensity data that is physically linear.
That means the sensor's received light intensity maps linearly to the pixel values.
Storing an image in this physically linear scale is not optimal, because the human eye requires more precision/ shades
in the darker areas as in the brighter areas.
To optimally use the available 8-bit per color channel and to minimize the perceived error in brightness transitions,
the spacing between pixel values should be perceptually linear instead of physically linear.
A pixel value of 0.5 should be perceived as half as bright as a pixel value of 1.

Gamma encoding/ decoding:
To apply a perceptually linear scale, the pixel values must be gamma encoded or gamma compressed.
The reverse is called gamma decoding or gamma expansion.
The gamma transfer functions for encoding and decoding look like this:
    V_encoded = V_linear^(1 / gamma)
    V_linear = V_encoded^gamma
Computer systems use a standard gamma value of 2.2, which approximately matches the sensitivity curve of human vision.
For gamma encoding, the RGB color values between 0 and 1 are non-linearly increased according to the gamma transfer function.

sRGB encoding/ decoding:
sRGB is the standard color space for monitors, digital cameras, printers, images, etc.
The sRGB specification defines what gamma to use for encoding and decoding sRGB images.
sRGB gamma is very close to a standard gamma of 2.2, but it has a short linear segment in the very dark range.
Alpha is not encoded and always stays linear.

Monitor output:
Monitors use a standard gamma of 2.2.
That means a sRGB encoded image can directly be placed into the GPU framebuffer and the monitor will do the gamma decoding.
So what the monitor displays will follow a physically linear scale again, like when viewing a real world object.
For example with a gamma of 2.2, a pixel value of 0.5 produces 22% of the monitor's maximum brightness.

Processing sRGB encoded images:
Doing image processing calculations on sRGB encoded images/ textures will produce wrong results.
Calculations must be done with linearly encoded light intensities.
So before using a sRGB encoded image/ texture in an application, it must be sRGB decoded.
In the fragment shader, calculations like lighting, blending, etc. are done in linear space.
After all calculations are finished, the color values must be encoded to sRGB again before storing them in the framebuffer.
Only textures that represent color, e.g. the diffuse map should be sRGB decoded.
Textures that represent data (specular intensity maps, normal maps etc.) should usually not be sRGB decoded,
except if the texture was (wrongly) exported from the modelling software with an sRGB color profile.
Command line tool to extract color profile etc.: https://exiftool.org/

Using sRGB in OpenGL:
To enable sRGB support for a texture, the internalformat of the function glTexImage2D can be used to GL_SRGB, GL_SRGB_ALPHA, etc.
Values sampled from the texture in the shader are then automatically sRGB decoded.
glEnable(GL_FRAMEBUFFER_SRGB) is used to enable sRGB encoding before writing to the framebuffer.
The framebuffer color attachment must also have a sRGB internal format.
So when a texture is used as color attachment, it must be loaded with GL_SRGB_ALPHA for example.
This has the effect that when writing to the color attachment, the values are sRGB encoded.

OpenGL sRGB blending:
Before blending, the destination framebuffer value is decoded from sRGB to linear space to be blended with
the fragment shader output value in linear space.
The result is then encoded back to sRGB.

OpenGL manual sRGB implementation:
For the easiest implementation it must be ensured that encoding framebuffer values to sRGB is done after all calculations
like blending.
So its best to apply sRGB encoding as the last step in a post-processing stage
by rendering an off-screen framebuffer to a screen quad.

Light attenuation:
To achieve similar brightness levels in a sRGB-enabled scene compared to a scene without sRGB support (gamma-incorrect),
the light source attenuation must be increased.
This is because a sRGB-enabled scene is much brighter in general.
Note that tweaking light or texture brightness in a gamma-incorrect scene will never result in
the same visual output than a sRGB-enabled scene.
The light calculations in a gamma-incorrect scene will be wrong and can produce unwanted visual effects.
