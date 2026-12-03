#include "ParticleExplosion.h"
#include "GameInstance.h"
#include "Shader.h"
#include "VIBufferParticleRect.h"

ParticleExplosion::ParticleExplosion(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    GameObject(pDevice, pContext)
{
}

ParticleExplosion::ParticleExplosion(const ParticleExplosion& Prototype)
    :
    GameObject(Prototype)
{
}

HRESULT ParticleExplosion::InitializePrototype()
{
    return S_OK;
}

HRESULT ParticleExplosion::Initialize(void* pArg)
{
    if (FAILED(__super::Initialize(pArg)))
        return E_FAIL;

    if (FAILED(ReadyComponents()))
        return E_FAIL;

    viBufferCom->Activate();

    return S_OK;
}

void ParticleExplosion::PriorityUpdate(_float fTimeDelta)
{
}

void ParticleExplosion::Update(_float fTimeDelta)
{
    viBufferCom->SpreadParticles(fTimeDelta);
}

void ParticleExplosion::LateUpdate(_float fTimeDelta)
{
    gameInstance->AddRenderObject(Renderer::RG_NONLIGHT, this);
}

HRESULT ParticleExplosion::Render()
{
    if (FAILED(BindShaderResources()))
        return E_FAIL;

    shaderCom->Begin(0); // 패스 설정

    viBufferCom->BindBufferDesc();

    viBufferCom->Render();

    return S_OK;
}

HRESULT ParticleExplosion::ReadyComponents()
{
    /* Com_Shader */
    if (FAILED(AddComponent(LEVEL_TOOL, TEXT("Prototype_Component_Shader_VtxPointInstance"), TEXT("Com_Shader"), reinterpret_cast<Component**>(&shaderCom))))
        return E_FAIL;

    /* Com_VIBuffer */
    if (FAILED(AddComponent(LEVEL_TOOL, TEXT("Prototype_Component_VIBuffer_Particle_Explosion"), TEXT("Com_VIBuffer"), reinterpret_cast<Component**>(&viBufferCom))))
        return E_FAIL;

    /* Com_Texture */
    if (FAILED(AddComponent(LEVEL_TOOL, TEXT("Prototype_Component_Texture_Explosion"), TEXT("Com_Texture"), reinterpret_cast<Component**>(&textureCom))))
        return E_FAIL;

    return S_OK;
}

HRESULT ParticleExplosion::BindShaderResources()
{
    if (FAILED(transformCom->BindShaderResource(shaderCom, "g_WorldMatrix")))
        return E_FAIL;

    _float4x4 viewMatrix = gameInstance->GetTransformMatrixFloat4x4(CameraMatrices::DTS::D3DTS_VIEW);
    _float4x4 projMatrix = gameInstance->GetTransformMatrixFloat4x4(CameraMatrices::DTS::D3DTS_PROJ);

    if (FAILED(shaderCom->BindMatrix("g_ViewMatrix", &viewMatrix)))
        return E_FAIL;
    if (FAILED(shaderCom->BindMatrix("g_ProjMatrix", &projMatrix)))
        return E_FAIL;

    if (FAILED(textureCom->BindShaderResource(shaderCom, "g_Texture", 0)))
        return E_FAIL;

    
    if (FAILED(shaderCom->BindRawValue("g_vCamPosition", gameInstance->GetCameraPosition(), sizeof _float4)))
        return E_FAIL;

    return S_OK;
}

ParticleExplosion* ParticleExplosion::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
    ParticleExplosion* pInstance = new ParticleExplosion(pDevice, pContext);

    if (FAILED(pInstance->InitializePrototype()))
    {
        SHOW_ERROR_MESSAGE("Failed to Created : CParticleExplosion");
        SafeRelease(pInstance);
    }

    return pInstance;
}

GameObject* ParticleExplosion::Clone(void* pArg)
{
    ParticleExplosion* pInstance = new ParticleExplosion(*this);

    if (FAILED(pInstance->Initialize(pArg)))
    {
        SHOW_ERROR_MESSAGE("Failed to Cloned : CParticleExplosion");
        SafeRelease(pInstance);
    }

    return pInstance;
}

void ParticleExplosion::Free()
{
    __super::Free();

    SafeRelease(shaderCom);
    SafeRelease(textureCom);
    SafeRelease(viBufferCom);
}
