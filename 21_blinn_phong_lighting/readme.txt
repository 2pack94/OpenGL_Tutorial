Phong lighting model specular reflection problem:
If the angle between view vector and reflection vector gets higher than 90 degrees their dot product becomes negative
and will be clamped to 0, resulting in a cutoff of the specular reflection contribution.
This has a visual impact if the viewer looks at a surface with a small shininess value (e.g. 1.0).
A small shininess value means that the specular reflection should still have an impact
even for large angles between view vector and reflection vector.

Blinn-Phong lighting model:
In this lighting model the cos(angle) between a halfway vector and the surface normal vector
is raised to the power of the shininess value, to calculate the specular reflection contribution.
The halfway vector is a unit vector halfway between the view direction and the light direction.
It's calculated by adding the view vector and the light direction vector and normalizing the result.
The angle will not exceed 90 degrees (except if the light or the viewer are below the surface).
Because the angle is often smaller than the angle used in the Phong lighting model,
the shininess value should be set between 2 and 4 times the Phong shininess exponent to get similar visual results.
The Blinn-Phong lighting model creates more elongated highlights, making it look a bit more realistic.
