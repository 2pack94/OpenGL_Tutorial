Forward rendering/ forward shading:
In forward rendering the lighting is calculated for each object individually in a single pass.
For each rendered fragment of each object the fragment shader iterates over each light source.
This technique is memory efficient, but the performance does not scale well for many lights.

Deferred rendering/ deferred shading:
In deferred rendering the lighting is delayed until after the geometry has been processed and depth-tested.
Geometry Pass (Pass 1):
    The scene is rendered and geometrical information from the objects are stored in a collection of textures called the G-buffer.
    The fragment shader uses Multiple Render Targets (MRT) to create textures with the following data:
    position vectors, color vectors (albedo), normal vectors, and/or specular values
Lighting Pass (Pass 2):
    The G-buffer is used to calculate the lighting in a screen quad fragment shader.
This approach ensures that for each pixel, the lighting is only calculated once.
The disadvantage is a higher GPU memory consumption to store the G-buffer.
With deferred rendering alone, it is not possible to use blending or MSAA.

Combining deferred rendering with forward rendering:
The depth buffer from the geometry pass can be copied to the current framebuffer.
With this framebuffer a forward rendering stage can still be performed after the deferred rendering stage.
Here, transparent objects that require blending can be rendered.
Also objects that require special shaders, e.g. a skybox that should not be affected by lighting can be rendered here.

Light volumes:
A light volume is the volume that defines which fragments the light can influence according to its attenuation.
For a point light, the light volume is a sphere around the light source.
The sphere's radius is calculated as the distance where the light brightness falls below a brightness threshold:
I_thres = I_max * F_att
I_max: Light source's brightest color component. Either R, G or B.
I_thres: Light threshold value
F_att: Light attenuation dependent on the distance d (see 10_light_casters)
This formula must be solved for d:
d_thres = (-K_l + sqrt(K_l^2 - 4 * K_q * (K_c - I_max / I_thres))) / (2 * K_q)
All fragments that are further away than d_thres from the light source, should not be lit by this light source.
This optimization reduces the required lighting calculations.

Light volumes if-statement implementation:
Using an if-statement with the threshold value in the fragment shader may not yield the expected optimization results.
This is because the GPU executes fragment shaders in groups.
All fragments in a group execute the same instruction at the same time.
So if some fragments in the group branch into the if-statement and some don't, the GPU still has to execute both paths,
filtering out fragments from the execution that don't apply to the current branch.

Light volumes stencil implementation:
To get more optimization from light volumes the following method can be used:
Do a stencil pass after the geometry pass and before the lighting pass.
1. Stencil pass:
Render an actual sphere mesh with a radius of the threshold distance around the light source.
The depth buffer should be initialized with the values from the geometry pass.
Depth testing should be enabled and depth writing should be disabled.
Face culling should be disabled.
Set up the stencil test as follows by using glStencilOpSeparate:
    If the depth test failed (sphere fragment is behind geometry):
        If sphere back face is hit: increment stencil value
        If sphere front face is hit: decrement stencil value
This counts how many times the ray enters/exits the sphere behind visible geometry.
If the stencil value is not equal to 0, this means that the pixel is inside the light volume.
2. Lighting pass:
The sphere is rendered again in the lighting pass (instead of rendering a screen quad).
Front face culling should be used to only render the sphere back face.
Face culling is needed, so the lighting is not calculated twice per fragment.
Front face culling is needed, in case the camera is inside the light sphere.
The depth test should be set to pass if the depth is greater or equal than the depth buffer value.
That means the depth test passes when the sphere back face is behind other geometry.
The fragment shader shall only run if the stencil value is not equal to 0.
This ensures that only pixels inside the light volume are lit.
To combine the results of multiple lights, additive blending should be enabled in the lighting pass.

Deferred lighting and tile-based deferred shading:
Techniques that are modifications to deferred rendering. They increase the efficiency and also allow the use of MSAA.
