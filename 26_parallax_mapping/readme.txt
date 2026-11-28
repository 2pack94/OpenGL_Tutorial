Parallax mapping: https://vis.uni-jena.de/Lecture/ComputerGraphics2/Lec11_a_ParallaxMapping.pdf
Parallax mapping is a form of displacement mapping.
The idea is to alter the texture coordinates in such a way that it looks like a fragment
is higher or lower than it actually is, based on the view direction and a height map.
With parallax mapping it makes more sense to use the inverse of the height map,
as it's easier to fake depth than height on flat surfaces.
A parallax map contains grayscale colors where white means a maximum depth of 1.0.
The parallax mapping calculations are done in tangent space.
Because tangent space is local to the triangle surface, it makes the texture coordinate calculations easier.

Parallax mapping explanation:
The normalized view vector V points from the fragment position A to the view position.
The parallax map is sampled at point A with the original texture coordinates to get the depth value D(A).
If D(A) != 0.0, it means that the intersection point of the inverted vector V and the imaginary surface
defined by the parallax map, is further away from point A along the inverted vector V at point B.
The x,y coordinates of point B are the texture coordinates that are the result of the parallax mapping.
A vector's x,y coordinates can directly be used as texture coordinates in tangent space,
because the the x,y components are aligned to the surface's tangent and bitangent vectors
which are pointing in the same direction as the surface's texture coordinates.
These displaced texture coordinates are then used to sample from all other textures for that fragment
(diffuse map, normal map, etc.).
This creates the illusion of depth on a flat surface.
Getting the coordinates of point B is not easy however and requires approximation.

Simple parallax mapping:
The vector P points from point A in the direction of inverted vector V and has a length of D(A).
Its x,y component is then used as the texture coordinate offset from point A (original texture coordinates)
to get the displaced texture coordinates.
This is a very crude approximation of point B and will look unrealistic when the depth changes rapidly over a surface.

Parallax mapping improvements:
Usually a length between 0 and 1 for vector P is too much, so a parallax scaling factor is used to control the strength
of the parallax effect.
Vector P may also be divided by the z component of the normalized vector V, to offset the texture coordinates
at a larger scale when looking at the surface from an angle compared to when looking at it from the top.
(Note: a small z component means greater x,y components in a normalized vector)
This gives more realistic results at angles.
If the displaced texture coordinates are outside the range of [0,1], the fragment should be discarded
if the texture should not repeat. This gives better results at the edges of the surface.

Steep parallax mapping:
In steep parallax mapping the depth range is divided into multiple layers of the same depth.
Vector P is divided by the number of depth layers.
The depth layers are traversed from top to bottom (low depth to high depth).
At the same time the texture coordinates are shifted along vector P to sample from the depth map.
If the layer's depth is higher than the sampled parallax map value, it means that this point is below
the displaced geometric surface. The iteration can be stopped at this point.
As an optimization, the number of depth layers can be lowered when looking straight at a surface and increased when
looking at an angle.
Although this technique is a better approximation of point B, clear distinctions between layers can easily be seen.
More accurate results are achieved by relief parallax mapping and parallax occlusion mapping,
where relief parallax mapping gives the most accurate results, but is also more performance heavy.

Parallax occlusion mapping:
Parallax occlusion mapping uses a linear interpolation between the two depth layer's texture coordinates
surrounding the intersected point.
The weight of the linear interpolation is based on how far the sampled depth is from the layer's depth of both layers.
