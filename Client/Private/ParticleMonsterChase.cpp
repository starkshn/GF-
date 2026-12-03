#include "pch.h"
#include "ParticleMonsterChase.h"

ParticleMonsterChase::ParticleMonsterChase(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    Particle(pDevice, pContext)
{
}

ParticleMonsterChase::ParticleMonsterChase(const ParticleMonsterChase& Prototype)
    :
    Particle(Prototype)
{
}

HRESULT ParticleMonsterChase::InitializePrototype()
{
    return S_OK;
}

HRESULT ParticleMonsterChase::Initialize(void* pArg)
{
    if (FAILED(__super::Initialize(pArg)))
        return E_FAIL;

    if (FAILED(ReadyComponents()))
        return E_FAIL;

    return S_OK;
}

void ParticleMonsterChase::PriorityUpdate(_float fTimeDelta)
{

}

void ParticleMonsterChase::Update(_float fTimeDelta)
{
    if (IsActivate())
    {
        viBufferCom->SpreadParticles(fTimeDelta);

        if (false == viBufferCom->IsActivate())
            DeActivate();
    }
}

void ParticleMonsterChase::LateUpdate(_float fTimeDelta)
{
    if (IsActivate())
        gameInstance->AddRenderObject(Renderer::RG_NONLIGHT, this);
}

HRESULT ParticleMonsterChase::Render()
{
    if (FAILED(BindShaderResources()))
        return E_FAIL;

    shaderCom->ApplyPass(InstancedParticlesPass::Trail); // 패스 설정

    viBufferCom->BindBufferDesc();

    viBufferCom->Render();

    return S_OK;
}


HRESULT ParticleMonsterChase::ReadyComponents()
{
    /* Com_Texture */
    if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_MonsterChase"), TEXT("Com_Texture"), reinterpret_cast<Component**>(&textureCom))))
        return E_FAIL;

    /* Com_Shader */
    if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Shader_VtxPointInstance"), TEXT("Com_Shader"), reinterpret_cast<Component**>(&shaderCom))))
        return E_FAIL;

    /* Com_VIBuffer */
    if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_VIBuffer_Particle_MonsterChase"), TEXT("Com_VIBuffer"), reinterpret_cast<Component**>(&viBufferCom))))
        return E_FAIL;

    return S_OK;
}

HRESULT ParticleMonsterChase::BindShaderResources()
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

ParticleMonsterChase* ParticleMonsterChase::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
    ParticleMonsterChase* pInstance = new ParticleMonsterChase(pDevice, pContext);

    if (FAILED(pInstance->InitializePrototype()))
    {
        SHOW_ERROR_MESSAGE("Failed to Created : CParticleMonsterChase");
        SafeRelease(pInstance);
    }

    return pInstance;
}

GameObject* ParticleMonsterChase::Clone(void* pArg)
{
    ParticleMonsterChase* pInstance = new ParticleMonsterChase(*this);

    if (FAILED(pInstance->Initialize(pArg)))
    {
        SHOW_ERROR_MESSAGE("Failed to Cloned : CParticleMonsterChase");
        SafeRelease(pInstance);
    }

    return pInstance;
}

void ParticleMonsterChase::Free()
{
    __super::Free();

    SafeRelease(shaderCom);
    SafeRelease(textureCom);
    SafeRelease(viBufferCom);
}
