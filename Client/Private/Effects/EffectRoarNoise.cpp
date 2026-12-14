#include "pch.h"
#include "Shader.h"
#include "Texture.h"
#include "VIBufferRect.h"
#include "EffectRoarNoise.h"
#include "GameInstance.h"


EffectRoarNoise::EffectRoarNoise(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    Effect(pDevice, pContext)
{
}

EffectRoarNoise::EffectRoarNoise(const EffectRoarNoise& Prototype)
    :
    Effect(Prototype)
{
}

HRESULT EffectRoarNoise::InitializePrototype()
{
    return S_OK;
}

HRESULT EffectRoarNoise::Initialize(void* pArg)
{
    if (!pArg)
        return E_FAIL;

    if (FAILED(__super::Initialize(pArg)))
        return E_FAIL;

    if (FAILED(ReadyComponents()))
        return E_FAIL;

    return S_OK;
}

void EffectRoarNoise::PriorityUpdate(_float fTimeDelta)
{
}

void EffectRoarNoise::Update(_float fTimeDelta)
{
    if (IsActive())
    {
        __super::Update(fTimeDelta);

        transformCom->Scaling(5.f, 5.f, 5.f);
    }
}

void EffectRoarNoise::LateUpdate(_float fTimeDelta)
{
    if (IsActive())
    {
        gameInstance->AddRenderObject(Renderer::RG_DISTORTION, this);
    }
}

HRESULT EffectRoarNoise::Render()
{
    if (IsActive())
    {
        if (FAILED(BindShaderResources()))
            return E_FAIL;

        shaderCom->ApplyPass(SpriteEffectsPass::Textured);
        viBufferCom->BindBufferDesc();
        viBufferCom->Render();
    }

    return S_OK;
}


HRESULT EffectRoarNoise::ReadyComponents()
{
    /* Com_Shader */
    if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Shader_VtxPosTex"), TEXT("Com_Shader"), reinterpret_cast<Component**>(&shaderCom))))
        return E_FAIL;

    /* Com_VIBuffer */
    if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_VIBuffer_Rect"), TEXT("Com_VIBuffer"), reinterpret_cast<Component**>(&viBufferCom))))
        return E_FAIL;

    if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_Effect_RoarNoise"), TEXT("Com_Texture"), reinterpret_cast<Component**>(&textureCom))))
        return E_FAIL;

    return S_OK;
}

HRESULT EffectRoarNoise::BindShaderResources()
{
    if (FAILED(transformCom->BindShaderResource(shaderCom, "g_WorldMatrix")))
        return E_FAIL;

    _float4x4 viewMatrix = gameInstance->GetTransformMatrixFloat4x4(CameraMatrices::DTS::D3DTS_VIEW);
    _float4x4 projMatrix = gameInstance->GetTransformMatrixFloat4x4(CameraMatrices::DTS::D3DTS_PROJ);

    if (FAILED(shaderCom->BindMatrix("g_ViewMatrix", &viewMatrix)))
        return E_FAIL;

    if (FAILED(shaderCom->BindMatrix("g_ProjMatrix", &projMatrix)))
        return E_FAIL;

    if (FAILED(textureCom->BindShaderResource(shaderCom, "g_Texture")))
        return E_FAIL;

    // 애니매이션 시간
    if (FAILED(shaderCom->BindRawValue("g_MaxLifeTime", &maxLifeTime, sizeof _float)))
        return E_FAIL;

    if (FAILED(shaderCom->BindRawValue("g_CurLifeTime", &accLifeTime, sizeof _float)))
        return E_FAIL;

    return S_OK;
}

shared_ptr<EffectRoarNoise> EffectRoarNoise::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
    auto pInstance = make_shared<EffectRoarNoise>(pDevice, pContext);

    if (FAILED(pInstance->InitializePrototype()))
    {
        SHOW_ERROR_MESSAGE("Failed to Created : CEffectRoarNoise");
        return nullptr;
    }

    return pInstance;
}

shared_ptr<GameObject> EffectRoarNoise::Clone(void* pArg)
{
    auto pInstance = make_shared<EffectRoarNoise>(*this);

    if (FAILED(pInstance->Initialize(pArg)))
    {
        SHOW_ERROR_MESSAGE("Failed to Cloned : CEffectRoarNoise");
        return nullptr;
    }

    return pInstance;
}

EffectRoarNoise::~EffectRoarNoise() = default;
