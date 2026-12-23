#pragma once
#include "PointLight.h"
class SpotLight final :
    public PointLight
{
private:
    glm::vec3 m_SpotLightDir;
    float m_cutoffvalue;

public:

    SpotLight();

    SpotLight(const glm::vec3 & SpotLightDir,float cutoffangle,const glm::vec3& light_position, const glm::vec4& light_color, float ambientIntensity, float diffuseIntensity, float a, float b, float c);

    void UseLight(ShaderProgram& LightShader, int i) override;

    void SetFlash(const glm::vec3& position, const glm::vec3& direction);

    ~SpotLight();
};

