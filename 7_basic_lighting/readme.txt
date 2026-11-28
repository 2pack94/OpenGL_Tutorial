Color:
An object's color is the amount of each color component it reflects from a light source.
In mathematical terms this corresponds to multiplying the light color with object color.

Phong lighting model:
The Phong lighting model is an approximation of the physics of light to calculate the illumination of objects.
It consists of 3 components that are combined to create the Phong reflection: ambient, diffuse and specular lighting.

Ambient lighting:
Ambient lighting adds a small constant light color to the final color of the object's fragments
to simulate some scattered light even when there's no direct light source.

Diffuse lighting:
Diffuse lighting gives the object more brightness the closer its fragments are aligned to the light rays from a light source.
The greater the angle between the fragment's surface normal vector and the light vector,
the less of an impact the light has on the fragment's color.
The dot product is used to calculate cos(angle).
The light vector points from the fragment to the light source.
The normal vector is a unit vector that is perpendicular to the surface of a vertex.
To get the surface of a vertex, its surrounding vertices have to be considered.
The normal vectors can then be stored within the vertex data as a vertex attribute.

Specular lighting:
Specular lighting is based on the reflective properties of surfaces.
A reflection vector is calculated by reflecting the (inverse) light vector around the normal vector.
Then the cos(angle) between the reflection vector and the view vector is calculated.
The view vector points from the fragment to the viewer. The reflection vector points away from the fragment.
The smaller the angle, the greater the impact of the specular light.
cos(angle) is raised to the power of a shininess value.
The higher the shininess value of an object, the more it properly reflects the light instead of scattering it
and thus the smaller the highlight becomes.

The lighting calculations are done per fragment in the fragment shader.
The calculations will be performed in view space. (It would also be possible to do this in world space)
The light source position(s), fragment position and normal vector have to be transformed to view space.
The viewer position in view space is known to be at (0,0,0).
Transforming a position vector to view space is done by multiplying the vector with the model and the view matrix.
However this will not work for normal vectors.
To convert a normal vector to view space, it must be multiplied by a normal matrix.
Create normal matrix:
- Multiply view and model matrix
- Take the inverse transpose of this matrix.
This fixes an issue that the normal vector will not be orthogonal to the surface any more when a non-uniform scale is applied
(i.e. when the model matrix does not use the same scaling factor for every axis).
- Convert to 3x3 matrix. This takes the upper-left 3x3 part of the matrix to remove the translation part.
