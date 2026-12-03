#include "pch.h"
#include "EffectProjectileWallHitFront.h"
#include "GameInstance.h"

EffectProjectileWallHitFront::EffectProjectileWallHitFront(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    Effect(pDevice, pContext)
{
}

EffectProjectileWallHitFront::EffectProjectileWallHitFront(const EffectProjectileWallHitFront& Prototype)
    :
    Effect(Prototype)
{
}

HRESULT EffectProjectileWallHitFront::InitializePrototype()
{
    return S_OK;
}

HRESULT EffectProjectileWallHitFront::Initialize(void* pArg)
{
    if (FAILED(__super::Initialize(pArg)))
        return E_FAIL;

    if (FAILED(ReadyComponents()))
        return E_FAIL;

    return S_OK;
}

void EffectProjectileWallHitFront::PriorityUpdate(_float fTimeDelta)
{

}

void EffectProjectileWallHitFront::Update(_float fTimeDelta)
{
    if (IsActive())
        __super::Update(fTimeDelta);
}

void EffectProjectileWallHitFront::LateUpdate(_float fTimeDelta)
{
    if (IsActive())
        gameInstance->AddRenderObject(Renderer::RG_BLEND, this);
}

HRESULT EffectProjectileWallHitFront::Render()
{
    if (IsActive())
    {
        if (FAILED(BindShaderResources()))
            return E_FAIL;

        shaderCom->ApplyPass(SpriteEffectsPass::ImpactFade);

        viBufferCom->BindBufferDesc();

        viBufferCom->Render();
    }

    return S_OK;
}

HRESULT EffectProjectileWallHitFront::ReadyComponents()
{
    /* Com_Shader */
    if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Shader_VtxPosTex"), TEXT("Com_Shader"), reinterpret_cast<Component**>(&shaderCom))))
        return E_FAIL;

    /* Com_VIBuffer */
    if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_VIBuffer_Rect"), TEXT("Com_VIBuffer"), reinterpret_cast<Component**>(&viBufferCom))))
        return E_FAIL;

    /* Com_Texture */
    if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_Effect_ProjectileWallHitFront"), TEXT("Com_Texture"), reinterpret_cast<Component**>(&textureCom))))
        return E_FAIL;

    return S_OK;
}

HRESULT EffectProjectileWallHitFront::BindShaderResources()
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

EffectProjectileWallHitFront* EffectProjectileWallHitFront::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
    EffectProjectileWallHitFront* pInstance = new EffectProjectileWallHitFront(pDevice, pContext);

    if (FAILED(pInstance->InitializePrototype()))
    {
        SHOW_ERROR_MESSAGE("Failed to Created : CEffectProjectileWallHitFront");
        SafeRelease(pInstance);
    }

    return pInstance;
}

GameObject* EffectProjectileWallHitFront::Clone(void* pArg)
{
    EffectProjectileWallHitFront* pInstance = new EffectProjectileWallHitFront(*this);

    if (FAILED(pInstance->Initialize(pArg)))
    {
        SHOW_ERROR_MESSAGE("Failed to Cloned : CEffectProjectileWallHitFront");
        SafeRelease(pInstance);
    }

    return pInstance;
}

void EffectProjectileWallHitFront::Free()
{
    __super::Free();
}
