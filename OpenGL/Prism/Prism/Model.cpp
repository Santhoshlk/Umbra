#include "Model.h"
#include <iostream>
#include <filesystem>
#include "Renderer.h"
#include "ShaderProgram.h"



Model::Model(const std::string& filepath, const std::string& defaultPath)
{
    Assimp::Importer importer;
    const aiScene* scene = importer.ReadFile(filepath.c_str(), aiProcess_Triangulate   |aiProcess_GenSmoothNormals | aiProcess_PreTransformVertices);

    if (!scene)
    {
        std::cout << "The Model Importation failed with error message :" << importer.GetErrorString() << std::endl;
        return;
    }

    defaultfilepath = defaultPath;

    LoadNode(scene->mRootNode, scene);

    // the full path
    parentpath = std::filesystem::path(filepath.c_str()).parent_path().string();

    std::cout << "The Parent path:" << parentpath << std::endl;
    LoadMaterial(scene);

}



void Model::LoadNode(const aiNode* currentNode, const aiScene* scene)
{
    // go through mesh of this node and load them and go through every children
    for (size_t i = 0; i < currentNode->mNumMeshes; i++)
    {
        LoadMesh(scene->mMeshes[currentNode->mMeshes[i]], scene);
    }

    for (size_t i = 0; i < currentNode->mNumChildren; i++)
    {
        LoadNode(currentNode->mChildren[i], scene);
    }
}

void Model::LoadMesh(const aiMesh* CurrentMesh, const aiScene* scene)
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
        vertices.insert(vertices.end(), { CurrentMesh->mNormals[i].x,CurrentMesh->mNormals[i].y,CurrentMesh->mNormals[i].z });
    }

    // u need the ibo indices
    for (size_t i = 0; i < CurrentMesh->mNumFaces; i++)
    {
        aiFace currentFace = CurrentMesh->mFaces[i];

        for (size_t j = 0; j < currentFace.mNumIndices; j++)
        {
            indices.push_back(currentFace.mIndices[j]);
        }
    }

    auto Meshobj = std::make_unique<Mesh>();

    BufferLayout layout;
    layout.PushBuffers(0, 3, GL_FLOAT, false, 0);
    layout.PushBuffers(1, 2, GL_FLOAT, false, sizeof(float) * 3);
    layout.PushBuffers(2, 3, GL_FLOAT, false, sizeof(float) * 5);





    Meshobj->AddBuffer(vertices.data(), static_cast<unsigned int>(sizeof(float) * vertices.size()), layout);
    Meshobj->AddIndices(indices.data(), static_cast<unsigned int>(sizeof(unsigned int) * indices.size()));

    Meshes.push_back(std::move(Meshobj));
    MeshTextureId.push_back(CurrentMesh->mMaterialIndex);

}

void Model::LoadMaterial(const aiScene* scene)
{
    // texture have to match Material Index order
    Textures.resize(scene->mNumMaterials);

    for (size_t i = 0; i < scene->mNumMaterials; i++)
    {
        const aiMaterial* material = scene->mMaterials[i];
        Textures[i] = nullptr;

        if (material->GetTextureCount(aiTextureType_DIFFUSE) > 0)
        {
            // u have some textures
            aiString path;
            // untill first material only
            if (material->GetTexture(aiTextureType_DIFFUSE , 0, &path) == AI_SUCCESS)
            {
                std::filesystem::path currentfilepath = path.C_Str();
                std::string filename = currentfilepath.filename().string();
                std::string filepath = parentpath + '/' + filename;

                auto currentTexture = std::make_unique<Texture>(filepath);

                if (currentTexture->isLoaded())
                {
                    Textures[i] = std::move(currentTexture);
                }
                else
                {
                    std::cout << "The Texture did not load at the file path:" << filepath << std::endl;
                }
            }
            else
            {
                std::cout << "I was not able to get the texture from the material properly" << std::endl;
            }


        }
        else
        {
            // Write Case For Default Texture loading
            auto currentTexture = std::make_unique<Texture>(defaultfilepath);
            Textures[i] = std::move(currentTexture);
        }

    }


}


void Model::RenderModel(const Renderer* renderer, ShaderProgram* Shader)
{
    for (size_t i = 0; i < Meshes.size(); i++)
    {
        Shader->Bind();
        // Texture Bind and set id
        Textures[MeshTextureId[i]]->Bind(1);

        //Set slot
        Shader->SetUniform1i("u_slot", 1);

        //Render
        renderer->Draw(Meshes[i]->getVertexArray(), Meshes[i]->getIndexBuffer(), *Shader);

        // UnBind ur Texture
        Textures[MeshTextureId[i]]->UnBind();
    }
}


void Model::CleanModel()
{
    Meshes.clear();
    Textures.clear();
}

Model::~Model()
{

}