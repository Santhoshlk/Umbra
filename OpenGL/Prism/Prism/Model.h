#pragma once


#include <vector>
#include <string>
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>


#include "Mesh.h"
#include <memory>
#include "Texture.h"

class ShaderProgram;
class Renderer;

class Model
{
    std::string  parentpath;
    std::string defaultfilepath;

    std::vector<std::unique_ptr<Mesh>> Meshes;
    std::vector<std::unique_ptr<Texture>>Textures;
    std::vector<unsigned int> MeshTextureId;

    void LoadNode(const aiNode* currentNode, const aiScene* scene);
    void LoadMesh(const aiMesh* Mesh, const aiScene* scene);
    void LoadMaterial(const aiScene* scene);

public:

    Model() = default;

    Model(const std::string& filepath,const std::string& defaultPath = R"("D:\Rendering\OpenGL\Prism\Prism\assets\Default\white.png")");



    void RenderModel(const Renderer* renderer, ShaderProgram* Shader);
    void CleanModel();

    ~Model();

};