#include "pch.h"
#include "ParticleProjectileHit.h"

ParticleProjectileHit::ParticleProjectileHit(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    Particle(pDevice, pContext)
{
}

ParticleProjectileHit::ParticleProjectileHit(const ParticleProjectileHit& Prototype)
    :
    Particle(Prototype)
{
}

HRESULT ParticleProjectileHit::InitializePrototype()
{
    return S_OK;
}

HRESULT ParticleProjectileHit::Initialize(void* pArg)
{
    if (FAILED(__super::Initialize(pArg)))
        return E_FAIL;

    if (FAILED(ReadyComponents()))
        return E_FAIL;

    return S_OK;
}

void ParticleProjectileHit::PriorityUpdate(_float fTimeDelta)
{

}

void ParticleProjectileHit::Update(_float fTimeDelta)
{
    if (IsActivate())
    {
        viBufferCom->SpreadParticles(fTimeDelta);

        if (false == viBufferCom->IsActivate())
            DeActivate();
    }
}

void ParticleProjectileHit::LateUpdate(_float fTimeDelta)
{
    if (IsActivate())
        gameInstance->AddRenderObject(Renderer::RG_NONLIGHT, this);
}

HRESULT ParticleProjectileHit::Render()
{
    if (FAILED(BindShaderResources()))
        return E_FAIL;

    shaderCom->ApplyPass(ImpactParticlesPass::Loop); // 패스 설정

    viBufferCom->BindBufferDesc();

    viBufferCom->Render();
    
    return S_OK;
}


HRESULT ParticleProjectileHit::ReadyComponents()
{
    /* Com_Texture */
    if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_ProjectileHit"), TEXT("Com_Texture"), reinterpret_cast<Component**>(&textureCom))))
        return E_FAIL;

    /* Com_Shader */
    if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Shader_VtxPointInstance_ProjectileHit"), TEXT("Com_Shader"), reinterpret_cast<Component**>(&shaderCom))))
        return E_FAIL;

    /* Com_VIBuffer */
    if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_VIBuffer_Particle_ProjectileHit"), TEXT("Com_VIBuffer"), reinterpret_cast<Component**>(&viBufferCom))))
        return E_FAIL;

    return S_OK;
}

HRESULT ParticleProjectileHit::BindShaderResources()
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

    return S_OK;
}

ParticleProjectileHit* ParticleProjectileHit::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
    ParticleProjectileHit* pInstance = new ParticleProjectileHit(pDevice, pContext);

    if (FAILED(pInstance->InitializePrototype()))
    {
        SHOW_ERROR_MESSAGE("Failed to Created : CParticleProjectileHit");
        SafeRelease(pInstance);
    }

    return pInstance;
}

GameObject* ParticleProjectileHit::Clone(void* pArg)
{
    ParticleProjectileHit* pInstance = new ParticleProjectileHit(*this);

    if (FAILED(pInstance->Initialize(pArg)))
    {
        SHOW_ERROR_MESSAGE("Failed to Cloned : CParticleProjectileHit");
        SafeRelease(pInstance);
    }

    return pInstance;
}

void ParticleProjectileHit::Free()
{
    __super::Free();

    SafeRelease(shaderCom);
    SafeRelease(textureCom);
    SafeRelease(viBufferCom);
}
