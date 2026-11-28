#ifndef MODEL_H
#define MODEL_H

#include <glad/glad.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

#include <mesh.h>
#include <shader.h>
#include <utils.h>

#include <string>
#include <fstream>
#include <sstream>
#include <iostream>
#include <map>
#include <vector>

// This class loads a model file with Assimp and can render it.

class Model
{
public:
    // model data
    std::vector<Texture> textures_loaded;
    std::vector<Mesh> meshes;
    // Directory path of the model file path
    std::string directory;
    bool srgb;
    bool srgb_specular;
    bool srgb_normal;
    bool srgb_height;

    // Constructor, expects a file path to a 3D model.
    Model(std::string const &path, bool _srgb = false, bool _srgb_specular = false, bool _srgb_normal = false, bool _srgb_height = false)
    {
        srgb = _srgb;
        srgb_specular = _srgb_specular;
        srgb_normal = _srgb_normal;
        srgb_height = _srgb_height;
        loadModel(path);
    }

    // Draw the model, and thus all its meshes.
    // num_instances is used for instanced rendering.
    void draw(Shader &shader, unsigned int num_instances = 0)
    {
        for (unsigned int i = 0; i < meshes.size(); i++)
            meshes[i].draw(shader, num_instances);
    }

    // Deallocate all resources
    void deallocate()
    {
        for (unsigned int i = 0; i < meshes.size(); i++)
            meshes[i].deallocate();
    }

private:
    // Load a model with supported Assimp extensions from file and store the resulting meshes in the meshes vector.
    void loadModel(std::string const &path)
    {
        // read file via Assimp
        Assimp::Importer importer;
        const aiScene *scene = importer.ReadFile(
            path, aiProcess_Triangulate | aiProcess_GenSmoothNormals | aiProcess_FlipUVs | aiProcess_CalcTangentSpace);
        // check for errors
        if (!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode)
        {
            std::cout << "ERROR::ASSIMP:: " << importer.GetErrorString() << std::endl;
            return;
        }
        directory = path.substr(0, path.find_last_of('/'));

        // Process Assimp's root node recursively
        processNode(scene->mRootNode, scene);
    }

    // Recursively processes a node.
    // Processes each individual mesh located at the node and repeats this process on its children nodes (if any).
    void processNode(aiNode *node, const aiScene *scene)
    {
        // Process each mesh located at the current node
        for (unsigned int i = 0; i < node->mNumMeshes; i++)
        {
            // The node object only contains indices to index scene->mMeshes.
            aiMesh *mesh = scene->mMeshes[node->mMeshes[i]];
            meshes.push_back(processMesh(mesh, scene));
        }
        // Recursively process each of the children nodes
        for (unsigned int i = 0; i < node->mNumChildren; i++)
        {
            processNode(node->mChildren[i], scene);
        }
    }

    // Convert a Assimp Mesh object to a mesh.h Mesh object
    Mesh processMesh(aiMesh *mesh, const aiScene *scene)
    {
        // Mesh data to fill
        std::vector<Vertex> vertices;
        std::vector<unsigned int> indices;
        std::vector<Texture> textures;

        // Walk through each of the mesh's vertices
        for (unsigned int i = 0; i < mesh->mNumVertices; i++)
        {
            Vertex vertex;
            // positions
            vertex.Position.x = mesh->mVertices[i].x;
            vertex.Position.y = mesh->mVertices[i].y;
            vertex.Position.z = mesh->mVertices[i].z;
            // normals
            if (mesh->HasNormals())
            {
                vertex.Normal.x = mesh->mNormals[i].x;
                vertex.Normal.y = mesh->mNormals[i].y;
                vertex.Normal.z = mesh->mNormals[i].z;
            }
            // texture coordinates
            if (mesh->mTextureCoords[0])
            {
                // Note: A vertex can contain up to 8 different texture coordinates.
                // Here the assumption is made that the model only uses 1 texture coordinate per vertex.
                vertex.TexCoord.x = mesh->mTextureCoords[0][i].x;
                vertex.TexCoord.y = mesh->mTextureCoords[0][i].y;
                // tangent
                vertex.Tangent.x = mesh->mTangents[i].x;
                vertex.Tangent.y = mesh->mTangents[i].y;
                vertex.Tangent.z = mesh->mTangents[i].z;
                // bitangent
                vertex.Bitangent.x = mesh->mBitangents[i].x;
                vertex.Bitangent.y = mesh->mBitangents[i].y;
                vertex.Bitangent.z = mesh->mBitangents[i].z;
            }
            else
                vertex.TexCoord = glm::vec2(0.0f, 0.0f);

            vertices.push_back(vertex);
        }
        // Walk through each of the mesh's faces (triangles) and retrieve the corresponding vertex indices.
        for (unsigned int i = 0; i < mesh->mNumFaces; i++)
        {
            aiFace face = mesh->mFaces[i];
            // Retrieve all indices of the face and store them in the indices vector
            for (unsigned int j = 0; j < face.mNumIndices; j++)
                indices.push_back(face.mIndices[j]);
        }
        // process materials
        aiMaterial *material = scene->mMaterials[mesh->mMaterialIndex];

        // 1. diffuse maps
        std::vector<Texture> diffuseMaps = loadMaterialTextures(material, aiTextureType_DIFFUSE, "textureDiffuse");
        textures.insert(textures.end(), diffuseMaps.begin(), diffuseMaps.end());
        // 2. specular maps
        std::vector<Texture> specularMaps = loadMaterialTextures(material, aiTextureType_SPECULAR, "textureSpecular");
        textures.insert(textures.end(), specularMaps.begin(), specularMaps.end());
        // 3. normal maps
        std::vector<Texture> normalMaps = loadMaterialTextures(material, aiTextureType_HEIGHT, "textureNormal");
        textures.insert(textures.end(), normalMaps.begin(), normalMaps.end());
        // 4. height maps
        std::vector<Texture> heightMaps = loadMaterialTextures(material, aiTextureType_AMBIENT, "textureHeight");
        textures.insert(textures.end(), heightMaps.begin(), heightMaps.end());

        return Mesh(vertices, indices, textures);
    }

    // Checks all material textures of a given type and loads the textures if they're not loaded yet.
    std::vector<Texture> loadMaterialTextures(aiMaterial *material, aiTextureType type, std::string type_name)
    {
        std::vector<Texture> textures;
        for (unsigned int i = 0; i < material->GetTextureCount(type); i++)
        {
            // Path to the texture file.
            // For .obj model files, the texture paths are defined in the .mtl companion file and are relative to the model file.
            aiString texture_file;
            material->GetTexture(type, i, &texture_file);
            // Variable to check if the texture was loaded before and if so, don't load again.
            // This optimization is used because different meshes of the model could use the same texture.
            bool skip = false;
            for (unsigned int j = 0; j < textures_loaded.size(); j++)
            {
                if (std::strcmp(textures_loaded[j].path.data(), texture_file.C_Str()) == 0)
                {
                    textures.push_back(textures_loaded[j]);
                    skip = true;
                    break;
                }
            }
            // If texture hasn't been loaded already
            if (!skip)
            {
                Texture texture;
                bool _srgb = false;
                if (type == aiTextureType_DIFFUSE)
                    _srgb = srgb;
                else if (type == aiTextureType_SPECULAR)
                    _srgb = srgb_specular;
                else if (type == aiTextureType_HEIGHT)
                    _srgb = srgb_normal;
                else if (type == aiTextureType_AMBIENT)
                    _srgb = srgb_height;
                texture.id = loadTexture((this->directory + "/" + std::string(texture_file.C_Str())).c_str(), _srgb);
                texture.type = type_name;
                texture.path = texture_file.C_Str();
                textures.push_back(texture);
                textures_loaded.push_back(texture);
            }
        }
        return textures;
    }
};

#endif // MODEL_H
