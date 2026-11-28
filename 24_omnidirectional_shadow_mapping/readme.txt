Omnidirectional shadow mapping:
Omnidirectional shadow mapping is used for point lights that light the scene in every direction.
Instead of a single texture, a cubemap is used as the shadow map.
Each direction of the light's surrounding scene gets rendered to 1 of the 6 cubemap faces.
The generated depth cubemap is then passed to the lighting fragment shader that samples the cubemap
with a direction vector to obtain the closest depth at that fragment from the light's perspective.

Create depth cubemap:
One approach to create the cubemap is to render the scene 6 times with a different view matrix,
each time switching the depth buffer target of the framebuffer to a different cubemap face.
Another approach is to directly attach the cubemap as a framebuffer's depth attachment with glFramebufferTexture.
With the help of the geometry shader, the scene is rendered to every cubemap face in a single render pass.
For each cubemap face, a light space transformation matrix has to be created.
Every cubemap face needs a different view matrix, each looking from the light source towards the cubemap face.
For all cubemap faces the same perspective projection matrix is used.
With a FOV of 90 degrees and an aspect ratio of 1:1, all cubemap faces align correctly to each other at the edges.
Vertex shader:
Transform vertices to world space.
Geometry shader:
The built-in variable gl_Layer is used to specify which cubemap face a primitive is emitted to.
All world space vertices are transformed to the 6 different light spaces.
Fragment shader:
If leaving the fragment shader empty, depth values are written to the cubemap face will be nonlinear,
because of the perspective projection.
To make later shadow rendering calculations easier, the distance between the fragment and light position
(in world space) divided by the light perspective projection matrix' far plane value is written to gl_FragDepth.
This will produce a linear depth value in the range [0,1] for a fragment in the frustum.

Render shadows:
After running the shadow cubemap shader, the scene can be rendered normally from viewer POV.
In the fragment shader, the world space fragment and light position is needed to calculate a light to fragment
direction vector that is used to sample from the depth cubemap.
The sampled depth value that represents the closest depth from the lights perspective in this direction,
must first be multiplied by the light's far plane value to convert it to a world space distance.
This distance is then compared to the light to fragment vector length.
If the distance is smaller, the fragment is in shadow.

PCF:
To produce smoother shadows, the depth cubemap is sampled multiple times,
each time with a different offset to the sampling vector.
Using 3 for-loops that increment x, y, z offset values is not a good solution.
This would create a lot of samples where most of them are redundant, because they sample in almost the same direction.

Grid sampling PCF (Fixed-Size PCF):
A loop is performed over an array of offset directions that are all roughly separable.
The array values can be multiplied by an offset radius value that becomes larger
for larger distances between fragment and light source.
Grid sampling produces comparable results to the previous method with less samples.
The shadow border can produce noticeable patters, because of the fixed sampling pattern however.

Disk Sampling PCF (Random Sampling PCF):
This technique uses a randomized pattern of samples, often generated via a Poisson disc distribution,
within a circular region around the fragment's coordinate.
This helps against noticeable shadow border patterns.
