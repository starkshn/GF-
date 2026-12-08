#include "LightManager.h"
#include "Light.h"

LightManager::LightManager(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    device{ pDevice },

    deviceContext{ pContext }
{

}

const LIGHT_DESC* LightManager::GetLightDesc(_uint iIdx) const
{
    if (iIdx >= lights.size())
        return nullptr;

    auto iter = lights.begin();

    for (_uint i = 0; i < iIdx; ++i) ++iter;

    return (*iter)->GetLightDesc();
}

HRESULT LightManager::Initialize()
{
    return S_OK;
}

HRESULT LightManager::AddLight(const LIGHT_DESC& LightDesc)
{
    auto pLight = Light::Create(device.Get(), deviceContext.Get(), LightDesc);

    if (nullptr == pLight)
        return E_FAIL;

    lights.push_back(move(pLight));

    return S_OK;
}

void LightManager::SetLightColors(_uint index, const _float4& ambient, const _float4& diffuse, const _float4& specular)
{
    if (index >= lights.size())
        return;

    auto iter = lights.begin();
    for (_uint i = 0; i < index; ++i)
        ++iter;
    (*iter)->SetColors(ambient, diffuse, specular);
}

HRESULT LightManager::Render(Shader* pShader, VIBufferRect* pVIBuffer)
{
    for (auto& pLight : lights)
    {
        if (pLight->IsActive())
            pLight->Render(pShader, pVIBuffer);
    }

    return S_OK;
}

_bool LightManager::IsActiveLight(const string& strLightName)
{
    Light* pLight = FindLight(strLightName);
    if (nullptr == pLight)
        return false;

    return pLight->IsActive();
}

void LightManager::ActiveLight(const string& strLightName)
{
    Light* pLight = FindLight(strLightName);
    if (nullptr == pLight)
        return;

    if (pLight->IsActive())
        return;

    pLight->ActiveLight();
}

void LightManager::DeActiveLight(const string& strLightName)
{
    Light* pLight = FindLight(strLightName);
    if (nullptr == pLight)
        return;

    if (false == pLight->IsActive())
        return;

    pLight->DeActiveLight();
}

void LightManager::UpdateLightPos(const string& strLightName, _fvector vWorldPos)
{
    Light* pLight = FindLight(strLightName);
    if (nullptr == pLight)
        return;

    if (false == pLight->IsActive())
        return;

    if (LIGHT_DESC::TYPE_POINT == pLight->GetLightDesc()->TYPE_POINT)
        pLight->SetPointLightPos(vWorldPos);
}

void LightManager::UpdatePointLightRange(const string& strLightName, _float fRange)
{
    Light* pLight = FindLight(strLightName);
    if (nullptr == pLight)
        return;

    if (false == pLight->IsActive())
        return;

    if (LIGHT_DESC::TYPE_POINT == pLight->GetLightDesc()->TYPE_POINT)
        pLight->SetPointLightRange(fRange);
}

Light* LightManager::FindLight(const string& strLightName)
{
    auto iter = find_if(lights.begin(), lights.end(), [&](const unique_ptr<Light>& pLight)->_bool
        {
            if (false == strcmp(strLightName.c_str(), pLight->GetLightDesc()->strLightName.c_str()))
                return true;
            return false;
        }
    );

    if (iter == lights.end())
        return nullptr;
    return iter->get();
}

void LightManager::Clear(_uint iLevelID)
{
    for (auto& pLight : lights)
        ResetRef(pLight);

    lights.clear();
}

unique_ptr<LightManager> LightManager::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
    auto pInstance = make_unique<LightManager>(pDevice, pContext);

    if (FAILED(pInstance->Initialize()))
    {
        SHOW_ERROR_MESSAGE("Failed to Created : CLightManager");
        return nullptr;
    }

    return pInstance;
}

LightManager::~LightManager()
{

    for (auto& pLight : lights)
        ResetRef(pLight);

    lights.clear();

    ResetRef(device);
    ResetRef(deviceContext);
}
