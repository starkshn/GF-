#include "pch.h"
#include "GameControls.h"
#include "Texture.h"
#include "ParticleBossRockDust.h"

ParticleBossRockDust::ParticleBossRockDust(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    Particle(pDevice, pContext)
{
}

ParticleBossRockDust::ParticleBossRockDust(const ParticleBossRockDust& Prototype)
    :
    Particle(Prototype)
{
}

HRESULT ParticleBossRockDust::InitializePrototype()
{
    return S_OK;
}

HRESULT ParticleBossRockDust::Initialize(void* pArg)
{
    if (FAILED(__super::Initialize(pArg)))
        return E_FAIL;

    if (FAILED(ReadyComponents()))
        return E_FAIL;
#ifdef _DEBUG
    viBufferCom->SetParticleCount(300);
#endif

    return S_OK;
}

void ParticleBossRockDust::PriorityUpdate(_float fTimeDelta)
{
}

void ParticleBossRockDust::Update(_float fTimeDelta)
{
    if (IsActivate())
    {
#ifdef _DEBUG
        viBufferCom->SetParticleCount((chargeTest.active ? chargeTest.groups : 100) * 3);
#endif
        viBufferCom->ReverseSpreadParticles(fTimeDelta);

        if (false == viBufferCom->IsActivate())
            DeActivate();
    }
}

void ParticleBossRockDust::LateUpdate(_float fTimeDelta)
{
    if (IsActivate())
        gameInstance->AddRenderObject(Renderer::RG_NONLIGHT, this);
}

HRESULT ParticleBossRockDust::Render()
{
    if (IsActivate())
    {
        if (FAILED(BindShaderResources()))
            return E_FAIL;

        shaderCom->ApplyPass(InstancedParticlesPass::Loop); // 패스 설정

        viBufferCom->BindBufferDesc();

        viBufferCom->Render();
    }

    return S_OK;
}

HRESULT ParticleBossRockDust::ReadyComponents()
{
    /* Com_Texture */
    if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_BossRockDust"), TEXT("Com_Texture"), reinterpret_cast<Component**>(&textureCom))))
        return E_FAIL;

    /* Com_Shader */
    if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Shader_VtxPointInstance"), TEXT("Com_Shader"), reinterpret_cast<Component**>(&shaderCom))))
        return E_FAIL;

    /* Com_VIBuffer */
    if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_VIBuffer_Particle_BossRockDust"), TEXT("Com_VIBuffer"), reinterpret_cast<Component**>(&viBufferCom))))
        return E_FAIL;

    return S_OK;
}

HRESULT ParticleBossRockDust::BindShaderResources()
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

shared_ptr<ParticleBossRockDust> ParticleBossRockDust::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
    auto pInstance = make_shared<ParticleBossRockDust>(pDevice, pContext);

    if (FAILED(pInstance->InitializePrototype()))
    {
        SHOW_ERROR_MESSAGE("Failed to Created : CParticleBossRockDust");
        return nullptr;
    }

    return pInstance;
}

shared_ptr<GameObject> ParticleBossRockDust::Clone(void* pArg)
{
    auto pInstance = make_shared<ParticleBossRockDust>(*this);

    if (FAILED(pInstance->Initialize(pArg)))
    {
        SHOW_ERROR_MESSAGE("Failed to Cloned : CParticleBossRockDust");
        return nullptr;
    }

    return pInstance; return nullptr;
}

ParticleBossRockDust::~ParticleBossRockDust() = default;
