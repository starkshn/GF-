#include "pch.h"
#include "Texture.h"
#include "ParticleWall.h"

ParticleWall::ParticleWall(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    Particle(pDevice, pContext)
{
}

ParticleWall::ParticleWall(const ParticleWall& Prototype)
    :
    Particle(Prototype)
{
}

HRESULT ParticleWall::InitializePrototype()
{
    return S_OK;
}

HRESULT ParticleWall::Initialize(void* pArg)
{
    if (FAILED(__super::Initialize(pArg)))
        return E_FAIL;

    if (FAILED(ReadyComponents()))
        return E_FAIL;

    return S_OK;
}

void ParticleWall::PriorityUpdate(_float fTimeDelta)
{

}

void ParticleWall::Update(_float fTimeDelta)
{
    if (IsActivate())
    {
        viBufferCom->SpreadParticles(fTimeDelta);

        if (false == viBufferCom->IsActivate())
            DeActivate();
    }
}

void ParticleWall::LateUpdate(_float fTimeDelta)
{
    if (IsActivate())
        gameInstance->AddRenderObject(Renderer::RG_NONLIGHT, this);
}

HRESULT ParticleWall::Render()
{
    if (FAILED(BindShaderResources()))
        return E_FAIL;

    shaderCom->ApplyPass(SurfaceImpactParticlesPass::Loop); // 패스 설정

    viBufferCom->BindBufferDesc();

    viBufferCom->Render();

    return S_OK;
}


HRESULT ParticleWall::ReadyComponents()
{
    /* Com_Texture */
    if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_WallHit"), TEXT("Com_Texture"), reinterpret_cast<Component**>(&textureCom))))
        return E_FAIL;

    /* Com_Shader */
    if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Shader_VtxPointInstance_WallHit"), TEXT("Com_Shader"), reinterpret_cast<Component**>(&shaderCom))))
        return E_FAIL;

    /* Com_VIBuffer */
    if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_VIBuffer_Particle_WallHit"), TEXT("Com_VIBuffer"), reinterpret_cast<Component**>(&viBufferCom))))
        return E_FAIL;



    return S_OK;
}

HRESULT ParticleWall::BindShaderResources()
{
    if (FAILED(transformCom->BindShaderResource(shaderCom, "g_WorldMatrix")))
        return E_FAIL;

    _int iRandX = rand() % 2;
    _float fStartX = iRandX == 0 ? 0.f : 0.5f;
    _int iRandY = rand() % 2;
    _float fStartY = iRandY == 0 ? 0.f : 0.5f;
    if (FAILED(shaderCom->BindRawValue("g_StartX", &fStartX, sizeof _float)))
        return E_FAIL;
    if (FAILED(shaderCom->BindRawValue("g_StartY", &fStartY, sizeof _float)))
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

shared_ptr<ParticleWall> ParticleWall::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
    auto pInstance = make_shared<ParticleWall>(pDevice, pContext);

    if (FAILED(pInstance->InitializePrototype()))
    {
        SHOW_ERROR_MESSAGE("Failed to Created : CParticleWall");
        return nullptr;
    }

    return pInstance;
}

shared_ptr<GameObject> ParticleWall::Clone(void* pArg)
{
    auto pInstance = make_shared<ParticleWall>(*this);

    if (FAILED(pInstance->Initialize(pArg)))
    {
        SHOW_ERROR_MESSAGE("Failed to Cloned : CParticleWall");
        return nullptr;
    }

    return pInstance;
}

ParticleWall::~ParticleWall()
{

    shaderCom = nullptr;
    textureCom = nullptr;
    viBufferCom = nullptr;
}
