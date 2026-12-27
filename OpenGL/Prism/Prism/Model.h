#pragma once


#include <vector>
#include <string>
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

#include "Mesh.h"
#include <memory>
#include "Texture.h"


class Model
{
   

    std::vector<std::unique_ptr<Mesh>> Meshes;
    std::vector<std::unique_ptr<Texture>>Textures;
    std::vector<unsigned int> MeshTextureId;

    void LoadNode(const aiNode* currentNode,const aiScene* scene);
    void LoadMesh( const aiMesh* Mesh, const aiScene* scene);
    void LoadMaterial();

public:

    Model() = default;

    Model(const std::string& filepath);


    void LoadMesh();
    void RenderMesh();
    void CleanMesh();

    ~Model();

};

