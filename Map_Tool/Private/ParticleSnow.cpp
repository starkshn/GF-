#include "ParticleSnow.h"
#include "Texture.h"
#include "GameInstance.h"
#include "Shader.h"
#include "VIBufferParticleRect.h"

ParticleSnow::ParticleSnow(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    GameObject(pDevice, pContext)
{
}

ParticleSnow::ParticleSnow(const ParticleSnow& Prototype)
    :
    GameObject(Prototype)
{
}

HRESULT ParticleSnow::InitializePrototype()
{
    return S_OK;
}

HRESULT ParticleSnow::Initialize(void* pArg)
{
    if (FAILED(__super::Initialize(pArg)))
        return E_FAIL;

    if (FAILED(ReadyComponents()))
        return E_FAIL;

    return S_OK;
}

void ParticleSnow::PriorityUpdate(_float fTimeDelta)
{
}

void ParticleSnow::Update(_float fTimeDelta)
{
    viBufferCom->DropParticles(fTimeDelta);
}

void ParticleSnow::LateUpdate(_float fTimeDelta)
{
    gameInstance->AddRenderObject(Renderer::RG_NONBLEND, this);
}

HRESULT ParticleSnow::Render()
{
    if (FAILED(BindShaderResources()))
        return E_FAIL;

    shaderCom->Begin(0); // 패스 설정

    viBufferCom->BindBufferDesc();

    viBufferCom->Render();

    return S_OK;
}

HRESULT ParticleSnow::ReadyComponents()
{
    /* Com_Shader */
    if (FAILED(AddComponent(LEVEL_TOOL, TEXT("Prototype_Component_Shader_VtxRectInstance"), TEXT("Com_Shader"), reinterpret_cast<Component**>(&shaderCom))))
        return E_FAIL;

    /* Com_VIBuffer */
    if (FAILED(AddComponent(LEVEL_TOOL, TEXT("Prototype_Component_VIBuffer_Particle_Snow"), TEXT("Com_VIBuffer"), reinterpret_cast<Component**>(&viBufferCom))))
        return E_FAIL;

    /* Com_Texture */
    if (FAILED(AddComponent(LEVEL_TOOL, TEXT("Prototype_Component_Texture_Snow"), TEXT("Com_Texture"), reinterpret_cast<Component**>(&textureCom))))
        return E_FAIL;

    return S_OK;
}

HRESULT ParticleSnow::BindShaderResources()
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

shared_ptr<ParticleSnow> ParticleSnow::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
    auto pInstance = make_shared<ParticleSnow>(pDevice, pContext);

    if (FAILED(pInstance->InitializePrototype()))
    {
        SHOW_ERROR_MESSAGE("Failed to Created : CParticleSnow");
        return nullptr;
    }

    return pInstance;
}

shared_ptr<GameObject> ParticleSnow::Clone(void* pArg)
{
    auto pInstance = make_shared<ParticleSnow>(*this);

    if (FAILED(pInstance->Initialize(pArg)))
    {
        SHOW_ERROR_MESSAGE("Failed to Cloned : CParticleSnow");
        return nullptr;
    }

    return pInstance;
}

ParticleSnow::~ParticleSnow()
{

    shaderCom = nullptr;
    textureCom = nullptr;
    viBufferCom = nullptr;
}
