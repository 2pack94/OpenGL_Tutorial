Cubemap:
A cubemap is a texture that contains 6 individual 2D textures that each form one side of a cube.
Cubemaps are used for skyboxes, environment maps, point light shadow calculations, etc.

Loading a cubemap:
A cubemap is loaded by calling glBindTexture with the GL_TEXTURE_CUBE_MAP target
and then calling glTexImage2D 6 times, each time with one of the cubemap texture targets:
    right:  GL_TEXTURE_CUBE_MAP_POSITIVE_X
    left:   GL_TEXTURE_CUBE_MAP_NEGATIVE_X
    top:    GL_TEXTURE_CUBE_MAP_POSITIVE_Y
    bottom: GL_TEXTURE_CUBE_MAP_NEGATIVE_Y
    front:  GL_TEXTURE_CUBE_MAP_POSITIVE_Z
    back:   GL_TEXTURE_CUBE_MAP_NEGATIVE_Z
These constants are defined as incrementing numbers in this order, so glTexImage2D can easily be called in a loop.

Sampling from a cubemap:
A cubemap texture is made available in the fragment shader with a uniform of type samplerCube.
A direction vector is used to sample from a cubemap.
This direction vector can be constructed from the vertex coordinates of a cube that is centered at (0,0,0).
A vertex position vector becomes a direction vector representing a 3D texture coordinate through fragment interpolation.

Cubemap face orientations:
For the side faces +X, -X, +Z, -Z, the y-axis points downwards, which is different from how OpenGL treats 2D textures.
The top face (+Y) y-axis points towards the front face (+Z) and the bottom face (-Y) y-axis points towards the back face (-Z).

Displaying a Skybox:
To ensure that the skybox stays centered at (0,0,0) in view space,
the translation section (4th column vector) from the view matrix must be removed.
For the best performance, the skybox should be rendered last, so early depth testing can discard fragments that are occluded.
In order for the skybox fragments to have the maximum depth, the z component of the vertex coordinates
must be set to w after perspective projection. After perspective divide, this results in a NDC z value of 1.0.
The depth buffer values are initialized with depth values of 1.0.
To make sure that values of 1.0 pass the depth test, the depth test function must be set to GL_LEQUAL (less or equal).

Environment mapping:
Environment mapping techniques are mostly used to give objects reflective or refractive properties.
Environment cubemaps are used to give objects something to reflect/ refract.
In the simplest case this is just the skybox. To make it more realistic, objects can have their own environment cubemap
that also contains all static objects/ terrain around the object.
There is also dynamic environment mapping which creates a cubemap of the objects surroundings on every frame
to also include moving objects.
However this is very performance intensive, because the scene has to be rendered 6 times to create one cubemap.

Reflecting objects can use a reflection map (texture) to determine the reflectivity of each fragment.
In the object's fragment shader the reflect function can be used to reflect the view vector
around the fragment's normal vector to create a reflected vector that can be used to sample from the environment cubemap.

In the fragment shader of refractive objects the refract function and the refractive index can be used to create the
refracted vector to sample from the environment cubemap.
For more realistic results, the view vector should be refracted when it enters the object and when it leaves the object.
