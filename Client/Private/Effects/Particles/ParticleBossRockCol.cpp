#include "pch.h"
#include "Texture.h"
#include "ParticleBossRockCol.h"

ParticleBossRockCol::ParticleBossRockCol(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    Particle(pDevice, pContext)
{
}

ParticleBossRockCol::ParticleBossRockCol(const ParticleBossRockCol& Prototype)
    :
    Particle(Prototype)
{
}

HRESULT ParticleBossRockCol::InitializePrototype()
{
    return S_OK;
}

HRESULT ParticleBossRockCol::Initialize(void* pArg)
{
    if (FAILED(__super::Initialize(pArg)))
        return E_FAIL;

    if (FAILED(ReadyComponents()))
        return E_FAIL;

    return S_OK;
}

void ParticleBossRockCol::PriorityUpdate(_float fTimeDelta)
{
}

void ParticleBossRockCol::Update(_float fTimeDelta)
{
    if (IsActivate())
    {
        viBufferCom->SpreadParticles(fTimeDelta);

        if (false == viBufferCom->IsActivate())
            DeActivate();
    }
}

void ParticleBossRockCol::LateUpdate(_float fTimeDelta)
{
    if (IsActivate())
        gameInstance->AddRenderObject(Renderer::RG_GLOW, this);
}

HRESULT ParticleBossRockCol::Render()
{
    if (IsActivate())
    {
        if (FAILED(BindShaderResources()))
            return E_FAIL;

        shaderCom->ApplyPass(InstancedParticlesPass::Impact); // 패스 설정

        viBufferCom->BindBufferDesc();

        viBufferCom->Render();
    }

    return S_OK;
}

HRESULT ParticleBossRockCol::ReadyComponents()
{
    /* Com_Texture */
    if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_BossRockCol"), TEXT("Com_Texture"), reinterpret_cast<Component**>(&textureCom))))
        return E_FAIL;

    /* Com_Shader */
    if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Shader_VtxPointInstance"), TEXT("Com_Shader"), reinterpret_cast<Component**>(&shaderCom))))
        return E_FAIL;

    /* Com_VIBuffer */
    if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_VIBuffer_Particle_BossRockCol"), TEXT("Com_VIBuffer"), reinterpret_cast<Component**>(&viBufferCom))))
        return E_FAIL;

    return S_OK;
}

HRESULT ParticleBossRockCol::BindShaderResources()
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

shared_ptr<ParticleBossRockCol> ParticleBossRockCol::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
    auto pInstance = make_shared<ParticleBossRockCol>(pDevice, pContext);

    if (FAILED(pInstance->InitializePrototype()))
    {
        SHOW_ERROR_MESSAGE("Failed to Created : CParticleBossRockCol");
        return nullptr;
    }

    return pInstance;
}

shared_ptr<GameObject> ParticleBossRockCol::Clone(void* pArg)
{
    auto pInstance = make_shared<ParticleBossRockCol>(*this);

    if (FAILED(pInstance->Initialize(pArg)))
    {
        SHOW_ERROR_MESSAGE("Failed to Cloned : CParticleBossRockCol");
        return nullptr;
    }

    return pInstance; return nullptr;
}

ParticleBossRockCol::~ParticleBossRockCol() = default;
