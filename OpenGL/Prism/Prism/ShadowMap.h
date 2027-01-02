#pragma once
class ShadowMap
{
protected:
    unsigned int m_FrameBufferId, m_TextureId;
    int m_TextureWidth, m_TextureHeight;
    
public:
    ShadowMap();

    virtual bool Initalize(int width,int height);

    virtual void UseShadowMapTexture(unsigned int slot);
    virtual void BindShadowMapBuffer();
    virtual void UnBindShadowMapBuffer();


 virtual  ~ShadowMap();

};

