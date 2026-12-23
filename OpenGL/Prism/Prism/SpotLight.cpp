#include "SpotLight.h"
#include "cmath"
#include "ShaderProgram.h"

SpotLight::SpotLight()
{
    m_SpotLightDir = glm::vec3(1.f, 0.f, 0.f);
    m_cutoffvalue = std::cosf(glm::radians(30.f));
}

SpotLight::SpotLight(const glm::vec3& SpotLightDir, float cutoffangle, const glm::vec3& light_position,
    const glm::vec4& light_color, float ambientIntensity, float diffuseIntensity, float a, float b, float c) : m_SpotLightDir(SpotLightDir)
 , m_cutoffvalue(std::cosf(glm::radians(cutoffangle))) , PointLight(light_position, light_color, ambientIntensity, diffuseIntensity,a,b,c)
{
}

void SpotLight::UseLight(ShaderProgram& LightShader, int i)
{
    LightShader.Bind();
    if (i == -1)
    {
        LightShader.SetUniform4f("spotLight.Base.Base.color",LightColor.x,LightColor.y,LightColor.z,LightColor.w);
        LightShader.SetUniform1f("spotLight.Base.Base.ambientStrength",ambientStrength);
        LightShader.SetUniform1f("spotLight.Base.Base.diffuseStrength", diffuseStrength);
        LightShader.SetUniform3f("spotLight.Base.Position", Position.x,Position.y,Position.z);
        LightShader.SetUniform1f("spotLight.Base.a",a);
        LightShader.SetUniform1f("spotLight.Base.b",b);
        LightShader.SetUniform1f("spotLight.Base.c",c);
        LightShader.SetUniform3f("spotLight.spotLightDirection",m_SpotLightDir.x,m_SpotLightDir.y,m_SpotLightDir.z);
        LightShader.SetUniform1f("spotLight.cutoff",m_cutoffvalue);
    }
    else
    {
        LightShader.SetUniform4f("spotLight[" + std::to_string(i) + "].Base.Base.color", LightColor.x, LightColor.y, LightColor.z, LightColor.w);
        LightShader.SetUniform1f("spotLight[" + std::to_string(i) + "].Base.Base.ambientStrength", ambientStrength);
        LightShader.SetUniform1f("spotLight[" + std::to_string(i) + "].Base.Base.diffuseStrength", diffuseStrength);
        LightShader.SetUniform3f("spotLight[" + std::to_string(i) + "].Base.Position", Position.x, Position.y, Position.z);
        LightShader.SetUniform1f("spotLight[" + std::to_string(i) + "].Base.a", a);
        LightShader.SetUniform1f("spotLight[" + std::to_string(i) + "].Base.b", b);
        LightShader.SetUniform1f("spotLight[" + std::to_string(i) + "].Base.c", c);
        LightShader.SetUniform3f("spotLight[" + std::to_string(i) + "].spotLightDirection", m_SpotLightDir.x, m_SpotLightDir.y, m_SpotLightDir.z);
        LightShader.SetUniform1f("spotLight[" + std::to_string(i) + "].cutoff", m_cutoffvalue);
    }
}

void SpotLight::SetFlash(const glm::vec3& position, const glm::vec3& direction)
{
    this->Position = position;
    m_SpotLightDir = direction;
}

SpotLight::~SpotLight()
{
}
