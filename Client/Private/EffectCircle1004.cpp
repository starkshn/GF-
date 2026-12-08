#include "pch.h"
#include "Shader.h"
#include "Texture.h"
#include "VIBufferRect.h"
#include "EffectCircle1004.h"
#include "GameInstance.h"

EffectCircle1004::EffectCircle1004(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    Effect(pDevice, pContext)
{
}

EffectCircle1004::EffectCircle1004(const EffectCircle1004& Prototype)
    :
    Effect(Prototype)
{
}

HRESULT EffectCircle1004::InitializePrototype()
{
    return S_OK;
}

HRESULT EffectCircle1004::Initialize(void* pArg)
{
    if (FAILED(__super::Initialize(pArg)))
        return E_FAIL;

    if (FAILED(ReadyComponents()))
        return E_FAIL;

    maxScale = 3.f;
    sp = maxScale/ maxLifeTime;
    accScale = 0.f;

    return S_OK;
}

void EffectCircle1004::PriorityUpdate(_float fTimeDelta)
{

}

void EffectCircle1004::Update(_float fTimeDelta)
{
    if (IsActive())
    {
        __super::Update(fTimeDelta);
        // BillBoard();

        accScale += fTimeDelta * sp;
        accScale = min(maxScale, accScale);
        transformCom->Scaling(accScale, accScale, accScale);
    }
    else
    {
        accScale = 0.f;
    }
}

void EffectCircle1004::LateUpdate(_float fTimeDelta)
{
    if (IsActive())
        gameInstance->AddRenderObject(Renderer::RG_BLEND, this);
}

HRESULT EffectCircle1004::Render()
{
    if (IsActive())
    {
        if (FAILED(BindShaderResources()))
            return E_FAIL;

        shaderCom->ApplyPass(SpriteEffectsPass::NoiseRing);

        viBufferCom->BindBufferDesc();

        viBufferCom->Render();
    }


    return S_OK;
}

HRESULT EffectCircle1004::ReadyComponents()
{
    /* Com_Shader */
    if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Shader_VtxPosTex"), TEXT("Com_Shader"), reinterpret_cast<Component**>(&shaderCom))))
        return E_FAIL;

    /* Com_VIBuffer */
    if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_VIBuffer_Rect"), TEXT("Com_VIBuffer"), reinterpret_cast<Component**>(&viBufferCom))))
        return E_FAIL;

    /* Com_Texture */
    if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_Effect_Circle1004"), TEXT("Com_Texture"), reinterpret_cast<Component**>(&textureCom))))
        return E_FAIL;

    ///* Com_Texture */
    if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_Effect_Circle1004_Noise"), TEXT("Com_Texture_Noies"), reinterpret_cast<Component**>(&noiseTex))))
        return E_FAIL;

    if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_Effect_Circle1004_Color"), TEXT("Com_Texture_Color"), reinterpret_cast<Component**>(&colorTex))))
        return E_FAIL;

    return S_OK;
}

HRESULT EffectCircle1004::BindShaderResources()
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

    if (FAILED(noiseTex->BindShaderResource(shaderCom, "g_TextureNoise")))
        return E_FAIL;

    if (FAILED(colorTex->BindShaderResource(shaderCom, "g_TextureColor")))
        return E_FAIL;

    if (FAILED(gameInstance->BindTextureToShader(shaderCom, "g_SceneDepthTexture", TEXT("SceneDepthTexture"))))
        return E_FAIL;

    if (FAILED(shaderCom->BindRawValue("g_MaxLifeTime", &maxLifeTime, sizeof _float)))
        return E_FAIL;

    if (FAILED(shaderCom->BindRawValue("g_CurLifeTime", &accLifeTime, sizeof _float)))
        return E_FAIL;


    return S_OK;
}

shared_ptr<EffectCircle1004> EffectCircle1004::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
    auto pInstance = make_shared<EffectCircle1004>(pDevice, pContext);

    if (FAILED(pInstance->InitializePrototype()))
    {
        SHOW_ERROR_MESSAGE("Failed to Created : CEffectCircle1004");
        return nullptr;
    }

    return pInstance;
}

shared_ptr<GameObject> EffectCircle1004::Clone(void* pArg)
{
    auto pInstance = make_shared<EffectCircle1004>(*this);

    if (FAILED(pInstance->Initialize(pArg)))
    {
        SHOW_ERROR_MESSAGE("Failed to Cloned : CEffectCircle1004");
        return nullptr;
    }

    return pInstance;
}

EffectCircle1004::~EffectCircle1004() = default;
