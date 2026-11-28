Assimp: https://assimp.org/
When exporting a model from a 3D modelling tool like Blender all the vertex coordinates, vertex normals,
and texture coordinates are automatically generated and put into the model file.
Assimp (Open Asset Import Library) is a popular model importing library.
It supports many different file formats.

How to use Assimp: https://the-asset-importer-lib-documentation.readthedocs.io/en/latest/usage/use_the_lib.html#

A model file can be loaded like this with Assimp:
Assimp::Importer importer;
const aiScene *scene = importer.ReadFile(path, aiProcess_Triangulate | ...);
In the second parameter of ReadFile post-processing flags can be specified:
    https://github.com/assimp/assimp/blob/master/include/assimp/postprocess.h

Important Assimp objects with their most important members:
Scene object:
    - mRootNode: Reference to the root node of the scene.
    - mMeshes[]: Array that contains Mesh objects.
    - mMaterials[]: Array that contains Material objects.
Root node and Child node object:
    - mChildren[]: Array of child nodes.
    - mMeshes[]: Array of indices that index the Scene object's mMeshes array.
Mesh object:
    - mVertices[]: Array of vertex positions.
    - mNormals[]: Array of normal vectors.
    - mTextureCoords[]: Array of texture coordinates.
    - mFaces[]: Array of Face objects.
    - mMaterialIndex: Index to index the the Scene object's mMaterials array.
Material object:
    Contains functions to retrieve the material properties of an object (e.g colors and/ or texture maps).
Face object:
    - mIndices[]: Array of indices of the vertices that form a primitive. Useful for indexed rendering.
