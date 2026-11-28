Normal map/ bump map:
A normal map is an image that stores normal vectors as color values.
The normal vector range of [-1,1] is mapped to a RGB color component range of [0,1] like this:
vec3 rgb_normal = normal * 0.5 + 0.5;
A normal map has the same size as the corresponding diffuse map texture.
The normal map can then be sampled to have a per texel normal vector that can be used in the lighting calculations.
This produces much more detailed lighting then only having a normal vector per vertex.

Tangent space:
Normal vectors in a normal map are expressed in tangent space where normals always point roughly in the positive z direction.
Tangent space is local to the surface of a triangle, so the normals are relative to this local reference frame.
The matrix to transform tangent space to another coordinate system is called TBN matrix,
named after the Tangent, Bitangent and Normal vector.
The up vector is the surface normal vector. The right and forward vector are the tangent and bitangent vector respectively.
The tangents and bitangents can be calculated from a triangle's vertices and its texture coordinates.
The T, B and N vector must be multiplied with the normal matrix in the vertex shader to transform them
from model space to the target coordinate space.
The TBN matrix can then be constructed like this:
      (Tx, Bx, Nx)
TBN = (Ty, By, Ny)
      (Tz, Bz, Nz)

There are 2 methods to use the TBN matrix:
1. Use the TBN matrix in the fragment shader to transform the sampled normal from tangent space to world/ view space.
2. Use the inverse TBN matrix in the vertex shader to transform all other relevant lighting variables
(light position, fragment position, etc.) to tangent space.
The lighting can then be calculated in the fragment shader in tangent space.
The TBN matrix is an orthogonal matrix. That means it's columns and rows are orthogonal normal (orthonormal) vectors.
The transpose for this matrix is equal to it's inverse. So the cheaper transpose operation can be used.
With this method, the matrix multiplications are done in the vertex shader which runs much less often than the fragment shader.

Normal map colors/ orientation:
The normal map stores colors so that R,G,B represent the x,y,z component (in this order) of normal vectors in tangent space.
In an image, the x,y,z axis point to the right, down, to the viewer respectively.
That's why normal maps are mostly blue.
In OpenGL, the y-axis points upwards and the normal map texture must be loaded with stbi_set_flip_vertically_on_load(true).
This means the normal vector's y-component must also be inverted after sampling the normal map.

Normals, tangents and bitangents in Assimp:
Post-processing flags for ReadFile function:
    aiProcess_GenSmoothNormals: If normals are not already present in the model file,
        generate per-vertex normals by averaging the normals of adjacent faces.
    aiProcess_CalcTangentSpace: Calculates smooth tangents and bitangents for every vertex.
A normal map for a .obj file can be loaded by using aiTextureType_HEIGHT as the type in the material GetTexture function.

Orthogonality:
Usually when importing a model, the T, B, N vectors are orthonormal vectors.
This is not always guaranteed however.
It is best practice to re-orthogonalize the T, B, N vectors in the vertex shader.
The Gram-Schmidt process can be used to re-orthogonalize the vector T onto the vector N:
    T = normalize(T - dot(T, N) * N)
N is assumed to already be normalized in the formula.
The projection of T onto N is subtracted from T and the result is normalized.
Vector B can then be calculated with the cross product of the N and T vector:
    B = cross(N, T)
