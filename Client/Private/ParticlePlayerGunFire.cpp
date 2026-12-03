#include "pch.h"
#include "ParticlePlayerGunFire.h"

ParticlePlayerGunFire::ParticlePlayerGunFire(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    Particle(pDevice, pContext)
{
}

ParticlePlayerGunFire::ParticlePlayerGunFire(const ParticlePlayerGunFire& Prototype)
    :
    Particle(Prototype)
{
}

HRESULT ParticlePlayerGunFire::InitializePrototype()
{
    return S_OK;
}

HRESULT ParticlePlayerGunFire::Initialize(void* pArg)
{
    if (FAILED(__super::Initialize(pArg)))
        return E_FAIL;

    if (FAILED(ReadyComponents()))
        return E_FAIL;

    return S_OK;
}

void ParticlePlayerGunFire::PriorityUpdate(_float fTimeDelta)
{

}

void ParticlePlayerGunFire::Update(_float fTimeDelta)
{
    if (IsActivate())
    {
        viBufferCom->SpreadParticles(fTimeDelta);

        if (false == viBufferCom->IsActivate())
            DeActivate();
    }
}

void ParticlePlayerGunFire::LateUpdate(_float fTimeDelta)
{
    if (IsActivate())
        gameInstance->AddRenderObject(Renderer::RG_NONLIGHT, this);
}

HRESULT ParticlePlayerGunFire::Render()
{
    if (FAILED(BindShaderResources()))
        return E_FAIL;

    shaderCom->ApplyPass(MuzzleParticlesPass::Loop); // 패스 설정

    viBufferCom->BindBufferDesc();

    viBufferCom->Render();

    return S_OK;
}

HRESULT ParticlePlayerGunFire::ReadyComponents()
{
    /* Com_Shader */
    if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Shader_VtxPointInstance_PlayerGunFire"), TEXT("Com_Shader"), reinterpret_cast<Component**>(&shaderCom))))
        return E_FAIL;

    /* Com_VIBuffer */
    if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_VIBuffer_Particle_Explosion"), TEXT("Com_VIBuffer"), reinterpret_cast<Component**>(&viBufferCom))))
        return E_FAIL;

    /* Com_Texture */
    if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_Explosion"), TEXT("Com_Texture"), reinterpret_cast<Component**>(&textureCom))))
        return E_FAIL;

    return S_OK;
}

HRESULT ParticlePlayerGunFire::BindShaderResources()
{
    if (FAILED(transformCom->BindShaderResource(shaderCom, "g_WorldMatrix")))
        return E_FAIL;

    _float4x4 viewMatrix = gameInstance->GetTransformMatrixFloat4x4(CameraMatrices::DTS::D3DTS_VIEW);
    _float4x4 projMatrix = gameInstance->GetTransformMatrixFloat4x4(CameraMatrices::DTS::D3DTS_PROJ);

    if (FAILED(shaderCom->BindMatrix("g_ViewMatrix", &viewMatrix)))
        return E_FAIL;

    if (FAILED(shaderCom->BindMatrix("g_ProjMatrix", &projMatrix)))
        return E_FAIL;

    if (FAILED(shaderCom->BindRawValue("g_GunFireCount", &gunFireCount, sizeof _uint)))
        return E_FAIL;

    if (FAILED(textureCom->BindShaderResource(shaderCom, "g_Texture", 0)))
        return E_FAIL;



    if (FAILED(shaderCom->BindRawValue("g_vCamPosition", gameInstance->GetCameraPosition(), sizeof _float4)))
        return E_FAIL;

    return S_OK;
}

ParticlePlayerGunFire* ParticlePlayerGunFire::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
    ParticlePlayerGunFire* pInstance = new ParticlePlayerGunFire(pDevice, pContext);

    if (FAILED(pInstance->InitializePrototype()))
    {
        SHOW_ERROR_MESSAGE("Failed to Created : CParticlePlayerGunFire");
        SafeRelease(pInstance);
    }

    return pInstance;
}

GameObject* ParticlePlayerGunFire::Clone(void* pArg)
{
    ParticlePlayerGunFire* pInstance = new ParticlePlayerGunFire(*this);

    if (FAILED(pInstance->Initialize(pArg)))
    {
        SHOW_ERROR_MESSAGE("Failed to Cloned : CParticlePlayerGunFire");
        SafeRelease(pInstance);
    }

    return pInstance;
}

void ParticlePlayerGunFire::Free()
{
    __super::Free();

}