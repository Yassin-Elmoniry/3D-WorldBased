#pragma once

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>
#include <stb_image.h>

#include <string>
#include <vector>
#include <iostream>

#include "mesh.h"

// TextureFromFile: ye2ra el sora (PNG/JPG) be stb_image, yerfa3ha 3al GPU, w yerga3 raqamha (textureID).
// law raga3 0 = el sora ma et2ret-sh (el path 3'alat) -> el object hayetle3 eswed.
inline unsigned int TextureFromFile(const std::string& path)
{
    int width, height, channels;
    unsigned char* data = stbi_load(path.c_str(), &width, &height, &channels, 0);
    if (!data) {
        std::cout << "Texture failed to load: " << path << "\n";
        return 0;
    }

    GLenum format = GL_RGB;
    if (channels == 1) format = GL_RED;
    if (channels == 4) format = GL_RGBA;

    unsigned int id;
    glGenTextures(1, &id);
    glBindTexture(GL_TEXTURE_2D, id);
    glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
    glGenerateMipmap(GL_TEXTURE_2D);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    stbi_image_free(data);
    return id;
}

// Model = object wa7ed kamel (TV, lamp, table...). kol object gedeed = satr Model wa7ed fe main.cpp.
class Model {
public:
    // Constructor: awel 7aga ye7ammel el sora, ba3deen el model file.
    // main.cpp beynadeeh keda: Model tv("model file", "sora");
    // joinParts (el talet, ekhtiyari): law true, Assimp y7ot kol 7etta fe makanha el sa7 gowa el file
    // (zay el kotob 3ala rofoof el maktaba). law mesh mektoob = false = zay ma kan.
    Model(const std::string& path, const std::string& texturePath, bool joinParts = false)
    {
        texture = TextureFromFile(texturePath);
        loadModel(path, joinParts);
    }

    // Draw: yersem kol el meshes bta3et el model (el TV = 1 mesh). main.cpp beynadeeh kol frame.
    void Draw() const
    {
        for (const Mesh& mesh : meshes)
            mesh.Draw();
    }

    // meshes: kol 7etat el model. public 3ashan main.cpp ye2dar yersem 7etta wa7da (zay plants.meshes[9]).
    std::vector<Mesh> meshes;
private:
    unsigned int      texture = 0;

    // loadModel: Assimp ye2ra el file (FBX / OBJ / glTF), w law fe moshkela yetba3 el error.
    // ba3deen yebda2 men awel goz2 fel file (root node).
    void loadModel(const std::string& path, bool joinParts)
    {
        unsigned int flags = aiProcess_Triangulate | aiProcess_GenNormals | aiProcess_FlipUVs;
        if (joinParts)
            flags = flags | aiProcess_PreTransformVertices;                                    // y7ot kol 7etta fe makanha
        Assimp::Importer importer;
        const aiScene* scene = importer.ReadFile(path, flags);

        if (!scene || (scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE) || !scene->mRootNode) {
            std::cout << "Assimp error: " << importer.GetErrorString() << "\n";
            return;
        }

        processNode(scene->mRootNode, scene);
        std::cout << "Loaded " << path << " (" << meshes.size() << " meshes)\n";
    }

    // processNode: yelef 3ala kol goz2 fel file w wlado, w y7awel kol mesh le Mesh bta3na.
    void processNode(aiNode* node, const aiScene* scene)
    {
        for (unsigned int i = 0; i < node->mNumMeshes; i++) {
            aiMesh* mesh = scene->mMeshes[node->mMeshes[i]];
            meshes.push_back(processMesh(mesh));
        }
        for (unsigned int i = 0; i < node->mNumChildren; i++)
            processNode(node->mChildren[i], scene);
    }

    // processMesh: yensa5 kol rokn (makan, ettegah, no2ta fel sora) w el indices (3 lekol triangle),
    // w ye3mel Mesh -> el Mesh yeb3at kol 7aga lel GPU.
    Mesh processMesh(aiMesh* mesh)
    {
        std::vector<Vertex>       vertices;
        std::vector<unsigned int> indices;

        for (unsigned int i = 0; i < mesh->mNumVertices; i++) {
            Vertex v;
            v.Position = glm::vec3(mesh->mVertices[i].x, mesh->mVertices[i].y, mesh->mVertices[i].z);
            v.Normal   = glm::vec3(mesh->mNormals[i].x, mesh->mNormals[i].y, mesh->mNormals[i].z);

            if (mesh->mTextureCoords[0])
                v.TexCoords = glm::vec2(mesh->mTextureCoords[0][i].x, mesh->mTextureCoords[0][i].y);
            else
                v.TexCoords = glm::vec2(0.0f, 0.0f);

            vertices.push_back(v);
        }

        for (unsigned int i = 0; i < mesh->mNumFaces; i++) {
            aiFace face = mesh->mFaces[i];
            for (unsigned int j = 0; j < face.mNumIndices; j++)
                indices.push_back(face.mIndices[j]);
        }

        return Mesh(vertices, indices, texture);
    }
};
