Coordinate Systems:
There are 5 different coordinate systems:
    Local space (or object space)
    World space
    View space (or camera space)
    Clip space
    Screen space

Local space:
This is the coordinate system that the vertices of a model use when it gets exported from a modelling software like Blender.

World space:
World space coordinates are relative to the origin of the (game) world.
The coordinates of an object are transformed from local to world space with the model matrix.
It translates, scales and rotates the object to fit in a place in the world.

View space:
The view space is the space as seen from the camera's point of view.
The necessary transformations are stored in a view matrix that transforms world coordinates to view coordinates
that are relative to the camera's position and direction.
The view matrix moves the entire scene around, inverse to where the camera moves.
For example, moving the camera backwards is the same as moving the entire scene forward.

Clip space:
The projection matrix creates a frustum and each coordinate inside it will end up on the screen.
If a part of a primitive e.g. a triangle is outside the clipping volume, OpenGL will reconstruct the triangle
as one or more triangles to fit inside the clipping range.
The vertex shader's output are clip space coordinates in the range -w to w.
After primitive assembly, everything outside this range will be clipped.
After clipping, perspective divide is performed.
The x, y, z component of the position vectors will be divided by its w component.
After this step the coordinates are in normalized device coordinates (NDC) range between [-1.0, 1.0].

Screen space:
In a step called viewport transform, the NDC are linearly mapped to screen space coordinates
defined by the settings of glViewport.
The screen space coordinates can be accessed in the fragment shader via the variable gl_FragCoord.
Range:
x range: 0.5 .. viewportWidth − 0.5
y range: 0.5 .. viewportHeight − 0.5
z range: 0.0 .. 1.0

The projection matrix can be either an orthographic projection matrix or a perspective projection matrix.

Orthographic projection matrix:
The frustum of the orthographic projection matrix is a cuboid defined by a width, a height and a near and far plane.
The matrix can be created with the function glm::ortho.
This matrix will not modify the w component of a vector.
So when the w component is set to 1.0, perspective divide will have no effect.
This direct projection produces unrealistic results since it doesn't take perspective into account.

Perspective projection matrix:
Perspective makes it so that objects that are farther away appear smaller.
The frustum of the perspective projection matrix is defined by a field of view (fov) value,
an aspect ratio which is calculated by dividing the viewport's width by its height and a near and far plane of the frustum.
The matrix can be created with the function glm::perspective.
The matrix manipulates the view space coordinates as follows:
    x, y get scaled based on FOV and aspect ratio
    z gets transformed into a non-linear depth value
        At the near plane: z_clip = -w_clip
        At the far plane: z_clip = w_clip
    w gets higher the further away a vertex coordinate is from the camera
For a standard perspective projection, w behaves like this: w = -z_view
The w value will be 0 for a point at the camera and will be negative for points behind the camera.
These coordinates are clipped by the near plane however, so a division by 0 will not happen.

The vertex shader will transform a vertex coordinate to a clip space coordinate as follows:
V_clip = M_projection * M_view * M_model * V_local
The resulting vertex is then be assigned to gl_Position.
Note that the order of matrix multiplications matters.
The vector is first multiplied with the model matrix, then the view matrix and then the projection matrix.

Perspective-correct fragment interpolation:
Each fragment shader vec4 input value is interpolated perspective-correct by default.
For a primitive (e.g. triangle), the rasterizer interpolates a fragment shader vec4 input value like this:
    For each vec4 component c in {x, y, z, w}:
        interpolate(c / w)
        interpolate(1 / w)
        reconstruct: c = (c/w) / (1/w)
That means vec4 input values are interpolated as if perspective divide was performed (like for gl_Position).
The effect of perspective divide is then reverted by the reconstruction step.
