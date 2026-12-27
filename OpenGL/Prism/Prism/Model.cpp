#include "Model.h"
#include <iostream>



Model::Model(const std::string& filepath)
{
    Assimp::Importer importer;
  const aiScene* scene =  importer.ReadFile(filepath.c_str(),aiProcess_Triangulate | aiProcess_FlipUVs | aiProcess_GenSmoothNormals);

    if (!scene)
    {
        std::cout << "The Model Importation failed with error message :" << importer.GetErrorString() << std::endl;
        return;
    }

    LoadNode(scene->mRootNode, scene);

    // TO DO : Load Material Tommorow



}

void Model::LoadNode( const aiNode* currentNode, const aiScene* scene)
{
    // go through mesh of this node and load them and go through every children
    for (size_t i = 0;i<currentNode->mNumMeshes;i++)
    {
        LoadMesh(scene->mMeshes[currentNode->mMeshes[i]],scene);
    }

    for (size_t i = 0;i<currentNode->mNumChildren;i++)
    {
        LoadNode(currentNode->mChildren[i], scene);
    }
}

void Model::LoadMesh( const aiMesh* CurrentMesh, const aiScene* scene)
{
    std::vector<float> vertices;
    std::vector<unsigned int> indices;

    for (size_t i = 0; i < CurrentMesh->mNumVertices; i++)
    {
        vertices.insert(vertices.end(), { CurrentMesh->mVertices[i].x,CurrentMesh->mVertices[i].y ,CurrentMesh->mVertices[i].z });

        if (CurrentMesh->mTextureCoords[0])
        {
            // the u have valid text coords
            vertices.insert(vertices.end(), { CurrentMesh->mTextureCoords[0][i].x ,CurrentMesh->mTextureCoords[0][i].y });
        }
        else
        {
            vertices.insert(vertices.end(), { 0.f,0.f });
        }
        vertices.insert(vertices.end(),{ CurrentMesh->mNormals[i].x,CurrentMesh->mNormals[i].y,CurrentMesh->mNormals[i].z });
    }

    // u need the ibo indices
    for (size_t i =0;i<CurrentMesh->mNumFaces;i++)
    {
        aiFace currentFace = CurrentMesh->mFaces[i];

        for (size_t j = 0;j<currentFace.mNumIndices;j++)
        {
            indices.push_back(currentFace.mIndices[j]);
        }
    }

    auto Meshobj = std::make_unique<Mesh>();

    BufferLayout layout;
    layout.PushBuffers(0,3,GL_FLOAT,false,0);
    layout.PushBuffers(1, 2, GL_FLOAT, false,sizeof(float)*3);
    layout.PushBuffers(2, 3, GL_FLOAT, false, sizeof(float) * 5);





    Meshobj->AddBuffer(vertices.data(),static_cast<unsigned int>(sizeof(float)*vertices.size()),layout);
    Meshobj->AddIndices(indices.data(), static_cast<unsigned int>( sizeof(unsigned int)* indices.size()));

    Meshes.push_back(std::move(Meshobj));


}

void Model::LoadMaterial()
{
}

void Model::LoadMesh()
{
}

void Model::RenderMesh()
{
}

void Model::CleanMesh()
{
}

Model::~Model()
{
}
