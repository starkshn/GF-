#include "pch.h"
#include "Shader.h"
#include "Texture.h"
#include "VIBufferRect.h"
#include "EffectProjectileWallHitSpot.h"
#include "GameInstance.h"

EffectProjectileWallHitSpot::EffectProjectileWallHitSpot(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    Effect(pDevice, pContext)
{
}

EffectProjectileWallHitSpot::EffectProjectileWallHitSpot(const EffectProjectileWallHitSpot& Prototype)
    :
    Effect(Prototype)
{
}

HRESULT EffectProjectileWallHitSpot::InitializePrototype()
{
    return S_OK;
}

HRESULT EffectProjectileWallHitSpot::Initialize(void* pArg)
{
    if (FAILED(__super::Initialize(pArg)))
        return E_FAIL;

    if (FAILED(ReadyComponents()))
        return E_FAIL;

    return S_OK;
}

void EffectProjectileWallHitSpot::PriorityUpdate(_float fTimeDelta)
{

}

void EffectProjectileWallHitSpot::Update(_float fTimeDelta)
{
    if (IsActive())
        __super::Update(fTimeDelta);
}

void EffectProjectileWallHitSpot::LateUpdate(_float fTimeDelta)
{
    if (IsActive())
        gameInstance->AddRenderObject(Renderer::RG_BLEND, this);
}

HRESULT EffectProjectileWallHitSpot::Render()
{
    if (IsActive())
    {
        if (FAILED(BindShaderResources()))
            return E_FAIL;

        shaderCom->ApplyPass(SpriteEffectsPass::ImpactSpot);

        viBufferCom->BindBufferDesc();

        viBufferCom->Render();
    }


    return S_OK;
}

HRESULT EffectProjectileWallHitSpot::ReadyComponents()
{
    /* Com_Shader */
    if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Shader_VtxPosTex"), TEXT("Com_Shader"), reinterpret_cast<Component**>(&shaderCom))))
        return E_FAIL;

    /* Com_VIBuffer */
    if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_VIBuffer_Rect"), TEXT("Com_VIBuffer"), reinterpret_cast<Component**>(&viBufferCom))))
        return E_FAIL;

    /* Com_Texture */
    if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_Effect_ProjectileWallHitSpot"), TEXT("Com_Texture"), reinterpret_cast<Component**>(&textureCom))))
        return E_FAIL;

    return S_OK;
}

HRESULT EffectProjectileWallHitSpot::BindShaderResources()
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

shared_ptr<EffectProjectileWallHitSpot> EffectProjectileWallHitSpot::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
    auto pInstance = make_shared<EffectProjectileWallHitSpot>(pDevice, pContext);

    if (FAILED(pInstance->InitializePrototype()))
    {
        SHOW_ERROR_MESSAGE("Failed to Created : CEffectProjectileWallHitSpot");
        return nullptr;
    }

    return pInstance;
}

shared_ptr<GameObject> EffectProjectileWallHitSpot::Clone(void* pArg)
{
    auto pInstance = make_shared<EffectProjectileWallHitSpot>(*this);

    if (FAILED(pInstance->Initialize(pArg)))
    {
        SHOW_ERROR_MESSAGE("Failed to Cloned : CEffectProjectileWallHitSpot");
        return nullptr;
    }

    return pInstance;
}

EffectProjectileWallHitSpot::~EffectProjectileWallHitSpot() = default;
