#include "pch.h"
#include "Texture.h"
#include "ParticleBossSmashDust.h"

ParticleBossSmashDust::ParticleBossSmashDust(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    Particle(pDevice, pContext)
{
}

ParticleBossSmashDust::ParticleBossSmashDust(const ParticleBossSmashDust& Prototype)
    :
    Particle(Prototype)
{
}

HRESULT ParticleBossSmashDust::InitializePrototype()
{
    return S_OK;
}

HRESULT ParticleBossSmashDust::Initialize(void* pArg)
{
    if (FAILED(__super::Initialize(pArg)))
        return E_FAIL;

    if (FAILED(ReadyComponents()))
        return E_FAIL;

    return S_OK;
}

void ParticleBossSmashDust::PriorityUpdate(_float fTimeDelta)
{
}

void ParticleBossSmashDust::Update(_float fTimeDelta)
{
    if (IsActivate())
    {
        viBufferCom->SpreadParticles(fTimeDelta);

        if (false == viBufferCom->IsActivate())
            DeActivate();
    }
}

void ParticleBossSmashDust::LateUpdate(_float fTimeDelta)
{
    if (IsActivate())
        gameInstance->AddRenderObject(Renderer::RG_NONLIGHT, this);
}

HRESULT ParticleBossSmashDust::Render()
{
    if (IsActivate())
    {
        if (FAILED(BindShaderResources()))
            return E_FAIL;

        shaderCom->ApplyPass(InstancedParticlesPass::Dust); // 패스 설정

        viBufferCom->BindBufferDesc();

        viBufferCom->Render();
    }

    return S_OK;
}

HRESULT ParticleBossSmashDust::ReadyComponents()
{
    /* Com_Texture */
    if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_BossSmashDust"), TEXT("Com_Texture"), reinterpret_cast<Component**>(&textureCom))))
        return E_FAIL;

    /* Com_Shader */
    if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Shader_VtxPointInstance"), TEXT("Com_Shader"), reinterpret_cast<Component**>(&shaderCom))))
        return E_FAIL;

    /* Com_VIBuffer */
    if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_VIBuffer_Particle_BossSmashDust"), TEXT("Com_VIBuffer"), reinterpret_cast<Component**>(&viBufferCom))))
        return E_FAIL;

    return S_OK;
}

HRESULT ParticleBossSmashDust::BindShaderResources()
{
    if (FAILED(transformCom->BindShaderResource(shaderCom, "g_WorldMatrix")))
        return E_FAIL;

    _float4x4 viewMatrix = gameInstance->GetTransformMatrixFloat4x4(CameraMatrices::DTS::D3DTS_VIEW);
    _float4x4 projMatrix = gameInstance->GetTransformMatrixFloat4x4(CameraMatrices::DTS::D3DTS_PROJ);

    if (FAILED(shaderCom->BindMatrix("g_ViewMatrix", &viewMatrix)))
        return E_FAIL;
    if (FAILED(shaderCom->BindMatrix("g_ProjMatrix", &projMatrix)))
        return E_FAIL;

    _int iRandX = rand() % 2;
    _float fStartX = iRandX == 0 ? 0.f : 0.5f;
    _int iRandY = rand() % 2;
    _float fStartY = iRandY == 0 ? 0.f : 0.5f;
    if (FAILED(shaderCom->BindRawValue("g_StartX", &fStartX, sizeof _float)))
        return E_FAIL;
    if (FAILED(shaderCom->BindRawValue("g_StartY", &fStartY, sizeof _float)))
        return E_FAIL;

    if (FAILED(shaderCom->BindMatrix("g_ProjMatrix", &projMatrix)))
        return E_FAIL;

    if (FAILED(textureCom->BindShaderResource(shaderCom, "g_Texture", 0)))
        return E_FAIL;

    if (FAILED(shaderCom->BindRawValue("g_vCamPosition", gameInstance->GetCameraPosition(), sizeof _float4)))
        return E_FAIL;

    return S_OK;
}

shared_ptr<ParticleBossSmashDust> ParticleBossSmashDust::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
    auto pInstance = make_shared<ParticleBossSmashDust>(pDevice, pContext);

    if (FAILED(pInstance->InitializePrototype()))
    {
        SHOW_ERROR_MESSAGE("Failed to Created : CParticleBossSmashDust");
        return nullptr;
    }

    return pInstance;
}

shared_ptr<GameObject> ParticleBossSmashDust::Clone(void* pArg)
{
    auto pInstance = make_shared<ParticleBossSmashDust>(*this);

    if (FAILED(pInstance->Initialize(pArg)))
    {
        SHOW_ERROR_MESSAGE("Failed to Cloned : CParticleBossSmashDust");
        return nullptr;
    }

    return pInstance; return nullptr;
}

ParticleBossSmashDust::~ParticleBossSmashDust() = default;
