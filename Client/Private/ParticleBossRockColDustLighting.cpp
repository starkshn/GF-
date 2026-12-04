#include "pch.h"
#include "ParticleBossRockColDustLighting.h"

ParticleBossRockColDustLighting::ParticleBossRockColDustLighting(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    Particle(pDevice, pContext)
{
}

ParticleBossRockColDustLighting::ParticleBossRockColDustLighting(const ParticleBossRockColDustLighting& Prototype)
    :
    Particle(Prototype)
{
}

HRESULT ParticleBossRockColDustLighting::InitializePrototype()
{
    return S_OK;
}

HRESULT ParticleBossRockColDustLighting::Initialize(void* pArg)
{
    if (FAILED(__super::Initialize(pArg)))
        return E_FAIL;

    if (FAILED(ReadyComponents()))
        return E_FAIL;

    return S_OK;
}

void ParticleBossRockColDustLighting::PriorityUpdate(_float fTimeDelta)
{
}

void ParticleBossRockColDustLighting::Update(_float fTimeDelta)
{
    if (IsActivate())
    {
        viBufferCom->SpreadParticles(fTimeDelta);

        if (false == viBufferCom->IsActivate())
            DeActivate();
    }
}

void ParticleBossRockColDustLighting::LateUpdate(_float fTimeDelta)
{
    if (IsActivate())
        gameInstance->AddRenderObject(Renderer::RG_GLOW, this);
}

HRESULT ParticleBossRockColDustLighting::Render()
{
    if (IsActivate())
    {
        if (FAILED(BindShaderResources()))
            return E_FAIL;

        shaderCom->ApplyPass(InstancedParticlesPass::ImpactDustLight); // 패스 설정

        viBufferCom->BindBufferDesc();

        viBufferCom->Render();
    }

    return S_OK;
}

HRESULT ParticleBossRockColDustLighting::ReadyComponents()
{
    /* Com_Texture */
    if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_BossRockColDustLighting"), TEXT("Com_Texture"), reinterpret_cast<Component**>(&textureCom))))
        return E_FAIL;

    /* Com_Shader */
    if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Shader_VtxPointInstance"), TEXT("Com_Shader"), reinterpret_cast<Component**>(&shaderCom))))
        return E_FAIL;

    /* Com_VIBuffer */
    if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_VIBuffer_Particle_BossRockColDustLighting"), TEXT("Com_VIBuffer"), reinterpret_cast<Component**>(&viBufferCom))))
        return E_FAIL;

    return S_OK;
}

HRESULT ParticleBossRockColDustLighting::BindShaderResources()
{
    if (FAILED(transformCom->BindShaderResource(shaderCom, "g_WorldMatrix")))
        return E_FAIL;

    _float4x4 viewMatrix = gameInstance->GetTransformMatrixFloat4x4(CameraMatrices::DTS::D3DTS_VIEW);
    _float4x4 projMatrix = gameInstance->GetTransformMatrixFloat4x4(CameraMatrices::DTS::D3DTS_PROJ);

    if (FAILED(shaderCom->BindMatrix("g_ViewMatrix", &viewMatrix)))
        return E_FAIL;
    if (FAILED(shaderCom->BindMatrix("g_ProjMatrix", &projMatrix)))
        return E_FAIL;

    if (FAILED(shaderCom->BindMatrix("g_ProjMatrix", &projMatrix)))
        return E_FAIL;

    if (FAILED(textureCom->BindShaderResource(shaderCom, "g_Texture", 0)))
        return E_FAIL;

    if (FAILED(shaderCom->BindRawValue("g_vCamPosition", gameInstance->GetCameraPosition(), sizeof _float4)))
        return E_FAIL;

    return S_OK;
}

ParticleBossRockColDustLighting* ParticleBossRockColDustLighting::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
    ParticleBossRockColDustLighting* pInstance = new ParticleBossRockColDustLighting(pDevice, pContext);

    if (FAILED(pInstance->InitializePrototype()))
    {
        SHOW_ERROR_MESSAGE("Failed to Created : CParticleBossRockColDustLighting");
        SafeRelease(pInstance);
    }

    return pInstance;
}

GameObject* ParticleBossRockColDustLighting::Clone(void* pArg)
{
    ParticleBossRockColDustLighting* pInstance = new ParticleBossRockColDustLighting(*this);

    if (FAILED(pInstance->Initialize(pArg)))
    {
        SHOW_ERROR_MESSAGE("Failed to Cloned : CParticleBossRockColDustLighting");
        SafeRelease(pInstance);
    }

    return pInstance; return nullptr;
}

ParticleBossRockColDustLighting::~ParticleBossRockColDustLighting()
{
}
