High dynamic range (HDR):
HDR allows for a much larger range of color values than the low dynamic range (LDR) of [0,1].
In a HDR rendering pipeline, light intensities can be set to represent real world intensities.
The shader lighting calculations can exceed the range [0,1].
Before rendering to a LDR monitor, the HDR color values have to be converted back to LDR color values.
The process of converting HDR values to LDR values is called tone mapping.
Explanation/ comparison of common tone mapping algorithms: https://64.github.io/tonemapping/
To use the full brightness range of an HDR monitor, instead of tone mapping to the range [0,1],
display HDR mapping should be used (depending on the monitor's HDR grading).

Floating point framebuffer:
A floating point framebuffer can store floating point values outside the range of [0,1].
A floating point color buffer can be created with the function glTexImage2D, using an internal format parameter of
GL_RGB16F, GL_RGBA16F, GL_RGB32F, or GL_RGBA32F and a type parameter of GL_FLOAT.
A HDR rendering pipe can look like this:
1. Render scene into floating point framebuffer.
2. Render floating point color buffer to 2D screen quad:
    Use the default (sRGB) framebuffer
    Use a shader that tone maps HDR colors to the framebuffer's [0,1] color range

Reinhard tone mapping:
Reinhard tone mapping is the most simple tone mapping algorithm that evenly balances out all brightness values onto LDR.
Formula:
    color_ldr = color_hdr / (1 + color_hdr)
This formula can be directly applied to the RGB color values. However it was designed to be applied to the luminance.
Luminance (cd/m^2) indicates how much luminous power (lm = cd*sr) could be detected by the human eye looking at a
particular surface from a particular angle of view.
An RGB color value can be converted to luminance like this:
    L = 0.2126 R + 0.7152 G + 0.0722 B
The color weighting factors are based on the eye's color sensitivity.
After inputting the luminance into the Reinhard tone mapping formula, the new LDR luminance can then be used to
scale the HDR RGB color value to get the final LDR color:
    color_ldr = color_hdr * luminance_ldr / luminance_hdr

Exposure:
Most tone mapping algorithms have an exposure parameter to configure the lighting for
different lighting conditions (e.g. day and night).
There are automatic exposure adjustment techniques that determine the brightness of the scene in the previous frame
and (slowly) adapt the exposure parameter such that the scene gets brighter in dark areas or darker in bright areas
mimicking the human eye.
Reinhard tone mapping formula for the luminance using an exposure parameter:
    L_e = L * exposure
    L_mapped = L_e / (1 + L_e)
