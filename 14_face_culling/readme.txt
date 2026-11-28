Face culling only renders the faces that are facing the viewer and discards all the faces that are back-facing.
It is enabled with glEnable(GL_CULL_FACE).
Face culling is performed after primitive assembly and before rasterization.
To make use of face culling, the vertex data must consist of triangle primitives with counter-clockwise winding order.
The vertex order of each triangle must be defined in counter-clockwise order
as if the viewer is directly facing this triangle.
This has the effect that the triangles that are back-facing from the viewer's point of view after primitive assembly,
now have a clockwise winding order. So their vertices can be discarded.
This can save performance on rendering fragments, because half (or more) of the faces of a closed object are culled.
For mostly front-facing geometry like Terrain, Billboards or Skyboxes, face culling does not bring much performance increase.

glCullFace: https://registry.khronos.org/OpenGL-Refpages/gl4/html/glCullFace.xhtml
Specify whether front- or back-facing faces are candidates for culling. The initial value is GL_BACK.

glFrontFace: https://registry.khronos.org/OpenGL-Refpages/gl4/html/glFrontFace.xhtml
Specifies the orientation of front-facing polygons. The initial value is GL_CCW (counter-clockwise).
