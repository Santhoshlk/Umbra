#include "ShadowMap.h"
#include <iostream>

#include <GL/glew.h>
#include <GLFW/glfw3.h>

#include "Logger.h"

ShadowMap::ShadowMap()
{
    m_FrameBufferId = 0;
    m_TextureId = 0;
    m_TextureHeight = 10;
    m_TextureWidth = 10;
}

bool ShadowMap::Initalize(int width, int height) 
{
    m_TextureHeight = height;
    m_TextureWidth = width;

    glGenTextures(1, &m_TextureId);
    glBindTexture(GL_TEXTURE_2D, m_TextureId);

    // Set the properties
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,GL_CLAMP_TO_BORDER);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,GL_CLAMP_TO_BORDER);

    glTexImage2D(GL_TEXTURE_2D, 0,GL_DEPTH_COMPONENT,width,height,0,GL_DEPTH_COMPONENT,GL_FLOAT,nullptr);
    
    glGenFramebuffers(1, &m_FrameBufferId);
    glBindFramebuffer(GL_FRAMEBUFFER, m_FrameBufferId);

    glDrawBuffer(0);
    glReadBuffer(0);

    // Bind the Texture to the Frame Buffer
    glFramebufferTexture2D(GL_FRAMEBUFFER,GL_DEPTH_ATTACHMENT,GL_TEXTURE_2D,m_TextureId,0);

    //Status and error message
    unsigned int status = glCheckFramebufferStatus(GL_FRAMEBUFFER);
    if (status != GL_FRAMEBUFFER_COMPLETE)
    {
        std::cout << "The Frame Buffer Error Code:" << std::hex << status << std::dec << std::endl;
        return false;
    }
    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    std::cout << "I Have Unbounded the Frame Buffer of the shadow map at init so it runs at default" << std::endl;


    Logger::SetSavefile("ShadowMapLog.txt");
    Logger::Log(LogType::Info, "TODO : ADD Border Color");


    return true;
}

void ShadowMap::UseShadowMapTexture(unsigned int slot)
{
    glActiveTexture(GL_TEXTURE0 + slot);
    glBindTexture(GL_TEXTURE_2D, m_TextureId);
}

void ShadowMap::BindShadowMapBuffer()
{
    glViewport(0,0,m_TextureWidth,m_TextureHeight);
    glBindFramebuffer(GL_FRAMEBUFFER,m_FrameBufferId);
}

void ShadowMap::UnBindShadowMapBuffer()
{
     GLFWmonitor* monitor =  glfwGetPrimaryMonitor();
     const GLFWvidmode* mode =  glfwGetVideoMode(monitor);

     glViewport(0, 0, mode->width, mode->height);
     glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

ShadowMap::~ShadowMap()
{
    glDeleteFramebuffers(1, &m_FrameBufferId);
    glDeleteTextures(1, &m_TextureId);
    m_TextureWidth = -1;
    m_TextureHeight = -1;
}
