Shadow mapping:
Shadow mapping is a popular technique to implement shadows.
The idea behind shadow mapping is that everything that can be seen from the light's perspective is lit
and everything else is in shadow.
First the scene from the light's point of view is rendered to a framebuffer with a texture as its depth attachment.
This texture that stores the depth values is called depth map or shadow map.
The scene is then rendered normally from viewer POV.
In the fragment shader the fragment position that was transformed to light space is used to sample from the depth map.
The sampled depth is then compared with the calculated light space fragment's depth.
If the sampled depth is smaller, that means there is another object in front of the light source
and the current fragment must be in shadow.

Create depth map:
For directional lights or spot lights, directional shadow mapping can be used.
For directional light with parallel light rays, an orthographic projection matrix is used.
For a spot light, a perspective projection matrix is used.
The projection matrix frustum defines the volume for which shadows shall be calculated in the scene.
The light's view matrix can be created with glm::lookAt.
For directional light, the target point can be the center of the scene and
the inverse light direction vector can be used as the view point.
When creating the framebuffer, the color buffer should be disabled with:
    glDrawBuffer(GL_NONE);
    glReadBuffer(GL_NONE);
In the vertex shader the transformation to light space can be done by multiplying with model matrix,
light's view- and projection matrix.
The fragment shader should be completely empty, which will result in a filled depth buffer (filled shadow map).
These depth values represent the closest depth for each fragment from the lights perspective.

Render shadows:
After running the shadow map shader, the scene can be rendered normally from viewer POV.
In the vertex shader an output variable should be created with the vertex position in the light's clip space.
This calculation should be the same as in the shadow map shader.
During fragment interpolation, the w component of the vertex position vector in light clip space is used to perform a
perspective-correct interpolation in light space.
(This is not important for a light that is using orthographic projection however).
In the fragment shader, perspective divide must be performed manually to transform from clip space coordinates to NDC.
(Perspective divide is only performed automatically for gl_Position).
The NDC range [-1, 1] must now be mapped to the range [0, 1].
The xy coordinate is used to sample from the depth map and the z value is compared with the sampled depth value.
If the fragment is in shadow, only the diffuse and specular lighting should be affected and not the ambient lighting.

Shadow acne:
Shadow acne is an effect where fragments incorrectly think they're in shadow, because of floating point precision errors
during depth testing with the depth map.
It is visible as dark stripes or speckles on surfaces that should not be in shadow.
The effect gets worse the greater the angle between surface normal vector and light vector.
Because in this case a larger depth change in light space is mapped to a smaller area in the depth map.
The reason for shadow acne is that the path in the render pipeline and the mathematical steps are not exactly the same during
shadow-map rendering and during light space fragment depth reconstruction in the lighting shader.
Other reasons are floating-point rounding, limited resolution of the depth map and
the depth buffer nonlinearity if the light uses perspective projection.

Shadow bias:
A shadow bias is used to fix shadow acne.
A small bias value is subtracted from the light space fragment z value before the depth test.
This adds a small region above the surface where the depth test passes.
If the bias is too high, an effect called peter panning emerges,
where the shadow of an object placed on the ground looks like it's detached from it.
A higher bias is needed if the shadow map resolution is low.
A higher bias is also needed for surfaces with a large angle between surface normal vector and light vector.
A slope-scaled bias value can be used to get the optimal bias value.

Shadow outside of light frustum:
All fragments outside of the light frustum shall be considered as not in shadow.
For that the wrap mode of the depth map texture should be set to GL_CLAMP_TO_BORDER.
GL_TEXTURE_BORDER_COLOR should then be set to vec4(1.0).
This has the effect that when sampling outside of the depth map, the border color is returned
which corresponds to the maximum depth value of 1.0.
If a fragment is beyond the far plane of the light frustum with a depth value > 1.0,
it should not be considered in shadow.

Percentage-closer filtering (PCF):
PCF is a technique to make the shadow edges appear smoother.
Usually the depth map resolution is low enough that multiple neighboring fragments sample from the same depth map texel.
This makes the shadow edges look blocky.
When using PCF, for each fragment also the surrounding texels are sampled from the depth map.
The resulting shadow value for this fragment is the average of all shadow values.
