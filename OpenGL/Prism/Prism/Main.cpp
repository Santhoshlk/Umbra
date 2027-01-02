#include <iostream>
#include <string>
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <array>
#include <numbers>


#include "Texture.h"
#include "Mesh.h" 
#include "ShaderProgram.h"
#include "Renderer.h"
#include "Camera.h"
#include "DirectionalLight.h"
#include "Material.h"
#include "PointLight.h"
#include "SpotLight.h"
#include <assimp/Importer.hpp>
#include "Model.h"

//**External Linked Libs Start**//

//~Begin Interface glm
#include "Logger.h"
#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"
//~End Interface glm

//~Begin Interface ImGui


//**External Linked Libs End**//

///Define Max Number of Directional Lights Below 
constexpr unsigned int MAX_DIRECTIONAL_LIGHTS = 5;
///Define Max Number of Point Lights Below 
static const unsigned int MAX_POINT_LIGHTS = 5;
///Define Max Number of SpotLights Below 
static const unsigned int MAX_SPOT_LIGHTS = 8;
///




static int width = 1500, height = 750;

const float degtoradians = std::numbers::pi_v<float>/180.f;

GLFWwindow* mainwindow = nullptr;

int bufferwidth, bufferheight;


float now = 0.f, deltatime = 0.f, lasttime =0.f;


std::vector<std::unique_ptr<Mesh>> meshobjs;
std::vector<std::unique_ptr<ShaderProgram>> Shaders;



glm::mat4 perspeciveProjection(float anglefov,float width,float height,float znear, float zfar)
{
    glm::mat4 arr(0.f);

     
    float Halfangle = anglefov / 2.f;
   float f = 1.f/ std::tanf(Halfangle);

   float aspectratio = height / width;

   // here opengl uses right hand thumb rule so birds eye is -z so math changes to thisSS

   arr[0][0] =  f* aspectratio;
   arr[1][1] = f;

   float l = (zfar + znear) / (zfar - znear);
   arr[2][2] = -l;
   arr[3][2] = -2.f * znear * zfar / (zfar - znear);
   arr[2][3] = -1.f;

   return arr;
}

#pragma region populateAverageNormals
void PopulateAveragesOfNormals(float vertices[],unsigned int indices[],int UniqueIndices,int v_count, int i_count,int sides)
{
    // which holds all our normals
    std::vector<glm::vec3> v(UniqueIndices);
    std::vector<glm::vec3> normals(UniqueIndices,glm::vec3(0.f));
   
   // first fill all the vertices
    // 8 as x , y , z , u , v , n1 , n2 , n3
    int k = 0;
    for (int i = 0;i<v_count;i+=8)
    {
        v[k].x = vertices[i];
        v[k].y = vertices[i + 1];
        v[k].z = vertices[i + 2];
        k++;
    }

    for (int i = 0;i<i_count;i+=3)
    {
        unsigned int v0 = indices[i];
        unsigned int v1 = indices[i + 1];
        unsigned int v2 = indices[i + 2];

       normals[v0]+= glm::normalize(glm::cross(v[v2] - v[v0], v[v1] - v[v0]));
       normals[v1] += glm::normalize(glm::cross(v[v2] - v[v0], v[v1] - v[v0]));
       normals[v2] += glm::normalize(glm::cross(v[v2] - v[v0], v[v1] - v[v0]));
    }

    // now u need to average out them by the sides
    for (int i = 0;i<normals.size();i++)
    {
        normals[i] = glm::normalize(normals[i]);
    }

    // shader handles the normalization of this so u can just use this to find and populate the normals in vertices
    k = 0;
    for (int i = 5;i<v_count;i+=8)
    {
        // just go and populate the normals
        vertices[i] = normals[k].x;
        vertices[i + 1] = normals[k].y;
        vertices[i + 2] = normals[k].z;
        k++;
    }

}
#pragma endregion


int main(void)
{
    Logger::LogRefresh();
#pragma region Setup


    // init glfw
    if (!glfwInit())
    {
        std::cout << "The Initialization of glfw failed" << std::endl;
        glfwTerminate();
        return 1;
    }

    // set the prerequisites of the window
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
   
    GLFWmonitor* monitor = glfwGetPrimaryMonitor();
    const GLFWvidmode* videomode = glfwGetVideoMode(monitor);

    // now create the window
    width = videomode->width;
    height = videomode->height;

    mainwindow = glfwCreateWindow(width,height,"Main Window",nullptr,nullptr);

    if (!mainwindow)
    {
        std::cout << "The Window Initialization failed" << std::endl;
        glfwTerminate();
        return 1;
    }

    // get the buffer width and height
    glfwGetFramebufferSize(mainwindow, &bufferwidth, &bufferheight);

    // set the window the current context
    glfwMakeContextCurrent(mainwindow);

  



    glewExperimental = GL_TRUE;

    if (glewInit() != GLEW_OK)
    {
        std::cout << "GLEW Initialization failed" << std::endl;
        glfwDestroyWindow(mainwindow);
        glfwTerminate();
        return 1;
    }
#pragma endregion

    // now create the viewport
    glViewport(0, 0, bufferwidth, bufferheight);
    {

      
#pragma region Objects 

        std::array<float, 32> floorVertices = {
            //  x       y       z        u     v       nx    ny    nz
            -10.0f, -1.0f, -10.0f,    0.0f, 0.0f,    0.0f, 1.0f, 0.0f,   // 0: back left
            -10.0f, -1.0f,  10.0f,    0.0f, 5.0f,    0.0f, 1.0f, 0.0f,   // 1: front left
             10.0f, -1.0f,  10.0f,    5.0f, 5.0f,    0.0f, 1.0f, 0.0f,   // 2: front right
             10.0f, -1.0f, -10.0f,    5.0f, 0.0f,    0.0f, 1.0f, 0.0f    // 3: back right
        };

        std::array<unsigned int, 6> floorIndices = {
            0, 1, 2,    // Triangle 1: back left, front left, front right
            2, 3, 0     // Triangle 2: front right, back right, back left
        };


        std::unique_ptr<Mesh> obj2 = std::make_unique<Mesh>();

        BufferLayout FloorLayout;

        FloorLayout.PushBuffers(0, 3, GL_FLOAT, false, 0);
        FloorLayout.PushBuffers(1, 2, GL_FLOAT, false, 3 * sizeof(float));
        FloorLayout.PushBuffers(2, 3, GL_FLOAT, false, 5 * sizeof(float));

        obj2->AddBuffer(floorVertices.data(), sizeof(float) * floorVertices.size(), FloorLayout);
        obj2->AddIndices(floorIndices.data(), sizeof(unsigned int) * floorIndices.size());

        meshobjs.emplace_back(std::move(obj2));

        Model carModel(R"(D:\Rendering\OpenGL\Prism\Prism\assets\Model\FerrariGT3\scene.gltf)");
#pragma endregion
        

      


#pragma region Shaders Textures Materials

     std::unique_ptr<ShaderProgram> shader = std::make_unique<ShaderProgram>("LightShader.glsl");

     Shaders.push_back(std::move(shader));

     Shaders[0]->Bind();

        // Here Do the textures
     std::unique_ptr<Texture> MarbleTexture = std::make_unique<Texture>(R"(D:\Rendering\OpenGL\Prism\Prism\assets\Textures\Floor\garage_floor_diff_2k.jpg)",GL_NEAREST_MIPMAP_NEAREST,GL_REPEAT);

     MarbleTexture->Bind(0);
     Shaders[0]->SetUniform1i("u_slot",0);
     // u Have bound texture u have loaded it and bound it and send it 


        //Material Used
     Material BrickMaterial(4.f, 32.f);
     BrickMaterial.UseMaterial(*Shaders[0]);
 
#pragma endregion

      
#pragma region Lighting
     DirectionalLight directional_light(glm::vec3(1.f,0.f,0.f),glm::vec4(1.f,1.f,1.f,1.f), 0.2f, 1.f);
     directional_light.UseLight(*Shaders[0]);
     PointLight pointLights[2] =
     {
         PointLight(glm::vec3(-2.0f, 0.0f, 1.5f), glm::vec4(1.0f, 0.1f, 0.1f, 1.0f), 0.0f, 1.6f, 0.0075f, 0.045f, 1.0f),
         PointLight(glm::vec3(2.0f, 0.0f, 1.5f), glm::vec4(0.1f, 1.0f, 0.2f, 1.0f), 0.0f, 1.6f, 0.0075f, 0.045f, 1.0f)
     };

     SpotLight spotLights[1] =
     {
         SpotLight(glm::vec3(0.0f, -1.0f, 0.0f), 20.0f,
                   glm::vec3(3.5f, 3.0f, 0.0f), glm::vec4(1.0f, 1.0f, 1.0f, 1.0f),
                   0.0f, 2.0f, 0.032f, 0.09f, 1.0f)
     };
    
#pragma endregion

    
 

 

#pragma region camera 

     Camera camera(mainwindow);

     camera.InitializeCamera(glm::vec3(0.f, 0.f, 3.f), glm::vec3(0.f, 0.f, -1.f), 5.f, 0.25f, -90.f, 0.f);

     auto proj = perspeciveProjection(degtoradians * 45.f, width, height, 0.1f, 100.f);

#pragma endregion


#pragma region matrices

     glm::mat4 model(1.f);
     glm::mat4 trans(1.f);
     trans = glm::translate(trans, glm::vec3(0.f, -0.89f, 0.f));

#pragma endregion




#pragma region Render
        Renderer renderer;

        while (!glfwWindowShouldClose(mainwindow))
        {
            now = glfwGetTime();
            deltatime = now - lasttime;
            glfwPollEvents();
            
            renderer.Clear();
            renderer.BlendAlpha();
         
            camera.HandleCursor();
            camera.HandleKeys(deltatime);
          
            glm::mat4 view = camera.GetViewMatrix();
          
            

            spotLights[0].SetFlash(camera.GetViewPosition(),camera.GetViewDirection());
            Shaders[0]->SetUniformMat4("u_proj",proj);
            Shaders[0]->SetUniformMat4("u_view", view);
           
            Shaders[0]->SetUniform3f("u_viewpos",camera.GetViewPosition().x,camera.GetViewPosition().y,camera.GetViewPosition().z);
            Shaders[0]->UseSpotLights(spotLights, 1);

            model = trans*glm::scale(model, glm::vec3(100.f));
            Shaders[0]->SetUniformMat4("u_model", model);
            carModel.RenderModel(&renderer, Shaders[0].get());

            model = glm::mat4(1.f);
            MarbleTexture->Bind(0);
            Shaders[0]->SetUniform1i("u_slot", 0);
            Shaders[0]->SetUniformMat4("u_model", model);
            renderer.Draw(meshobjs[0]->getVertexArray(), meshobjs[0]->getIndexBuffer(), *Shaders[0]);
            lasttime = now;

           
            glfwSwapInterval(0);
            glfwSwapBuffers(mainwindow);
        }
#pragma endregion
        MarbleTexture.reset();
    }

    meshobjs.clear();
    Shaders.clear();
    glfwTerminate();


}
