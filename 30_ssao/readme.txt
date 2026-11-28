Ambient Occlusion:
Ambient Occlusion is an approximation of indirect lighting that tries to darken
holes and surfaces that are close to each other.

Screen space ambient occlusion (SSAO):
SSAO calculates an occlusion factor based on the fragment's surrounding depth values.
The occlusion factor is then used to reduce the fragment's ambient lighting component.
Because the scene's position vectors and normal vectors are required for the SSAO calculations,
SSAO is best implemented in combination with deferred rendering to have access to the G-buffer.
The SSAO texture that contains the occlusion factors is created between the geometry and lighting pass,
so it can be used in the lighting pass.
The occlusion factor is calculated by taking multiple depth samples in a hemisphere sample kernel centered around the
fragment position and oriented above the surface.
The sample position depth in view space is compared with the depth sampled from the position G-buffer view space z-value
at the projected sample position vector.
The position G-buffer samples with a higher depth value than the sample position vectors contribute to the occlusion factor.
Note that the camera looks along the negative z-axis in view space,
so a higher depth value means the scene geometry is closer to the camera than the sample position vector.

Normal-oriented hemisphere sample kernel:
The sample kernel is created once and contains sample vectors in tangent space.
The kernel is oriented along the normal vector pointing in the positive z direction (pointing away from the surface).
The sample vector x and y component is varies between -1.0 and 1.0 and the z component is varied between 0.0 and 1.0.
This creates the hemisphere shape.
To place a greater weight on geometry near the fragment position, the kernel sample vectors are
distributed closer to the origin.
For low sample counts an artifact called banding becomes visible.
This effect can also be reduced by randomly rotating the kernel around the z-axis for each fragment.
To create the rotations, a noise texture is created that contains random tangent vectors that are used for the TBN matrices
that transform the sample vectors from tangent space to view space.
To save memory, the texture size should be smaller than the screen resolution (e.g. 4x4)
and the wrapping mode should be set to GL_REPEAT.

SSAO shader:
The SSAO shader creates the SSAO texture with one color component that gets darker the higher the occlusion factor.
Each kernel sample vector is transformed from tangent space to view space using the TBN matrix.
The sample vector is added to the fragment position and scaled by a kernel radius value to get the sample position vector.
The sample position vector is projected to the position G-buffer texture with
perspective projection, perspective divide and mapping the values to range [0,1].
The result is used to sample the position G-buffer texture to get the view space depth value of the geometry.
A range check is performed to exclude geometry with a too large depth difference to the current fragment.
A range factor is used that gets smoothly interpolated to smaller values for depth differences
that are greater than the kernel radius.
Smooth interpolation is needed, to avoid creating a visible hard cut-off for the occlusion.
Before the depth comparison, a bias value can be optionally added to the sample position vector depth.
It can be used as parameter to visually tweak the SSAO effect and it may solve acne effects for complex geometry.

SSAO blur shader:
The random kernel rotations create a noticeable noise pattern in the SSAO texture.
To fix this, a separate FBO is used to blur the SSAO texture.
The blur is performed by averaging the samples around the current fragment.
The number of samples can be the same as there are texels in the noise texture that contains the random tangent vectors.
