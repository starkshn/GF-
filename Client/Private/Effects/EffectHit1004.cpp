#include "pch.h"
#include "Shader.h"
#include "Texture.h"
#include "VIBufferRect.h"
#include "EffectHit1004.h"
#include "GameInstance.h"

EffectHit1004::EffectHit1004(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    Effect(pDevice, pContext)
{
}

EffectHit1004::EffectHit1004(const EffectHit1004& Prototype)
    :
    Effect(Prototype)
{
}

HRESULT EffectHit1004::InitializePrototype()
{
    return S_OK;
}

HRESULT EffectHit1004::Initialize(void* pArg)
{
    if (FAILED(__super::Initialize(pArg)))
        return E_FAIL;

    if (FAILED(ReadyComponents()))
        return E_FAIL;

    return S_OK;
}

void EffectHit1004::PriorityUpdate(_float fTimeDelta)
{

}

void EffectHit1004::Update(_float fTimeDelta)
{
    __super::Update(fTimeDelta);

    if (IsActive())
    {
        BillBoard();
        transformCom->Scaling(3.f, 3.f, 3.f);
    }
}

void EffectHit1004::LateUpdate(_float fTimeDelta)
{
    if (IsActive())
        gameInstance->AddRenderObject(Renderer::RG_BLEND, this);
}

HRESULT EffectHit1004::Render()
{
    if (IsActive())
    {
        if (FAILED(BindShaderResources()))
            return E_FAIL;

        shaderCom->ApplyPass(SpriteEffectsPass::FlameImpact);

        viBufferCom->BindBufferDesc();

        viBufferCom->Render();
    }


    return S_OK;
}

HRESULT EffectHit1004::ReadyComponents()
{
    /* Com_Shader */
    if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Shader_VtxPosTex"), TEXT("Com_Shader"), reinterpret_cast<Component**>(&shaderCom))))
        return E_FAIL;

    /* Com_VIBuffer */
    if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_VIBuffer_Rect"), TEXT("Com_VIBuffer"), reinterpret_cast<Component**>(&viBufferCom))))
        return E_FAIL;

    /* Com_Texture */
    if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_Effect_Hit1004Fire"), TEXT("Com_Texture"), reinterpret_cast<Component**>(&textureCom))))
        return E_FAIL;

    if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_Effect_Hit1004Diffuse"), TEXT("Com_Texture_Diffuse"), reinterpret_cast<Component**>(&textureDiffuseCom))))
        return E_FAIL;

    if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_Effect_Hit1004Noise"), TEXT("Com_Texture_Noise"), reinterpret_cast<Component**>(&textureNoiseCom))))
        return E_FAIL;

    return S_OK;
}

HRESULT EffectHit1004::BindShaderResources()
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

    if (FAILED(textureDiffuseCom->BindShaderResource(shaderCom, "g_DiffuseTexture")))
        return E_FAIL;

    if (FAILED(textureNoiseCom->BindShaderResource(shaderCom, "g_NoiseTexture")))
        return E_FAIL;


    if (FAILED(gameInstance->BindTextureToShader(shaderCom, "g_SceneDepthTexture", TEXT("SceneDepthTexture"))))
        return E_FAIL;

    if (FAILED(shaderCom->BindRawValue("g_MaxLifeTime", &maxLifeTime, sizeof _float)))
        return E_FAIL;

    if (FAILED(shaderCom->BindRawValue("g_CurLifeTime", &accLifeTime, sizeof _float)))
        return E_FAIL;


    return S_OK;
}

shared_ptr<EffectHit1004> EffectHit1004::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
    auto pInstance = make_shared<EffectHit1004>(pDevice, pContext);

    if (FAILED(pInstance->InitializePrototype()))
    {
        SHOW_ERROR_MESSAGE("Failed to Created : CEffectHit1004");
        return nullptr;
    }

    return pInstance;
}

shared_ptr<GameObject> EffectHit1004::Clone(void* pArg)
{
    auto pInstance = make_shared<EffectHit1004>(*this);

    if (FAILED(pInstance->Initialize(pArg)))
    {
        SHOW_ERROR_MESSAGE("Failed to Cloned : CEffectHit1004");
        return nullptr;
    }

    return pInstance;
}

EffectHit1004::~EffectHit1004() = default;
