#include "pch.h"
#include "Shader.h"
#include "Texture.h"
#include "VIBufferRect.h"
#include "EffectBossRockAlert.h"
#include "GameInstance.h"

EffectBossRockAlert::EffectBossRockAlert(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    Effect(pDevice, pContext)
{
}

EffectBossRockAlert::EffectBossRockAlert(const EffectBossRockAlert& Prototype)
    :
    Effect(Prototype)
{
}

HRESULT EffectBossRockAlert::InitializePrototype()
{
    return S_OK;
}

HRESULT EffectBossRockAlert::Initialize(void* pArg)
{
    if (FAILED(__super::Initialize(pArg)))
        return E_FAIL;

    if (FAILED(ReadyComponents()))
        return E_FAIL;

    maxScale = 16.f;
    accScale = 0.f;
    sp = 24.f;

    return S_OK;
}

void EffectBossRockAlert::PriorityUpdate(_float fTimeDelta)
{

}

void EffectBossRockAlert::Update(_float fTimeDelta)
{
    __super::Update(fTimeDelta);

    if (IsActive())
    {
        accScale += fTimeDelta * sp;
        accScale = min(maxScale, accScale);
        transformCom->Scaling(accScale, accScale, accScale);
    }
    else
    {
        accScale = 0.f;
    }

}

void EffectBossRockAlert::LateUpdate(_float fTimeDelta)
{
    if (IsActive())
        gameInstance->AddRenderObject(Renderer::RG_BLEND, this);
}

HRESULT EffectBossRockAlert::Render()
{
    if (IsActive())
    {
        if (FAILED(BindShaderResources()))
            return E_FAIL;

        shaderCom->ApplyPass(SpriteEffectsPass::WarningBright);

        viBufferCom->BindBufferDesc();

        viBufferCom->Render();
    }


    return S_OK;
}

HRESULT EffectBossRockAlert::ReadyComponents()
{
    /* Com_Shader */
    if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Shader_VtxPosTex"), TEXT("Com_Shader"), reinterpret_cast<Component**>(&shaderCom))))
        return E_FAIL;

    /* Com_VIBuffer */
    if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_VIBuffer_Rect"), TEXT("Com_VIBuffer"), reinterpret_cast<Component**>(&viBufferCom))))
        return E_FAIL;

    /* Com_Texture */
    if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_Effect_BossRockAlert"), TEXT("Com_Texture"), reinterpret_cast<Component**>(&textureCom))))
        return E_FAIL;

    return S_OK;
}

HRESULT EffectBossRockAlert::BindShaderResources()
{
    if (FAILED(transformCom->BindShaderResource(shaderCom, "g_WorldMatrix")))
        return E_FAIL;

    _float4x4 viewMatrix = gameInstance->GetTransformMatrixFloat4x4(CameraMatrices::DTS::D3DTS_VIEW);
    _float4x4 projMatrix = gameInstance->GetTransformMatrixFloat4x4(CameraMatrices::DTS::D3DTS_PROJ);

    if (FAILED(shaderCom->BindMatrix("g_ViewMatrix", &viewMatrix)))
        return E_FAIL;

    if (FAILED(shaderCom->BindMatrix("g_ProjMatrix", &projMatrix)))
        return E_FAIL;


    if (FAILED(textureCom->BindShaderResource(shaderCom, "g_Texture", static_cast<_uint>(frame))))
        return E_FAIL;

    if (FAILED(gameInstance->BindTextureToShader(shaderCom, "g_SceneDepthTexture", TEXT("SceneDepthTexture"))))
        return E_FAIL;

    if (FAILED(shaderCom->BindRawValue("g_MaxLifeTime", &maxLifeTime, sizeof _float)))
        return E_FAIL;

    if (FAILED(shaderCom->BindRawValue("g_CurLifeTime", &accLifeTime, sizeof _float)))
        return E_FAIL;


    return S_OK;
}

shared_ptr<EffectBossRockAlert> EffectBossRockAlert::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
    auto pInstance = make_shared<EffectBossRockAlert>(pDevice, pContext);

    if (FAILED(pInstance->InitializePrototype()))
    {
        SHOW_ERROR_MESSAGE("Failed to Created : CEffectBossRockAlert");
        return nullptr;
    }

    return pInstance;
}

shared_ptr<GameObject> EffectBossRockAlert::Clone(void* pArg)
{
    auto pInstance = make_shared<EffectBossRockAlert>(*this);

    if (FAILED(pInstance->Initialize(pArg)))
    {
        SHOW_ERROR_MESSAGE("Failed to Cloned : CEffectBossRockAlert");
        return nullptr;
    }

    return pInstance;
}

EffectBossRockAlert::~EffectBossRockAlert() = default;
