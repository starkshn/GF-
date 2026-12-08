#include "pch.h"
#include "Shader.h"
#include "Texture.h"
#include "VIBufferRect.h"
#include "Monster04Fire.h"
#include "GameInstance.h"

Monster04Fire::Monster04Fire(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    Effect(pDevice, pContext)
{
}

Monster04Fire::Monster04Fire(const Monster04Fire& Prototype)
    :
    Effect(Prototype)
{
}

HRESULT Monster04Fire::InitializePrototype()
{
    return S_OK;
}

HRESULT Monster04Fire::Initialize(void* pArg)
{
    if (FAILED(__super::Initialize(pArg)))
        return E_FAIL;

    if (FAILED(ReadyComponents()))
        return E_FAIL;

    return S_OK;
}

void Monster04Fire::PriorityUpdate(_float fTimeDelta)
{

}

void Monster04Fire::Update(_float fTimeDelta)
{
    if (IsActive())
        __super::Update(fTimeDelta);

    /*if (m_bMove)
    {
        _vector vPos = m_pTransformCom->GetTransformState(CTransform::STATE_POS);
        vPos = vPos + m_vMoveDir * m_pTransformCom->GetSpeed() * fTimeDelta;
        m_pTransformCom->SetTransformState(CTransform::STATE_POS, vPos);
    }*/
}

void Monster04Fire::LateUpdate(_float fTimeDelta)
{
    if (IsActive())
        gameInstance->AddRenderObject(Renderer::RG_GLOW, this);
}

HRESULT Monster04Fire::Render()
{
    if (IsActive())
    {
        if (FAILED(BindShaderResources()))
            return E_FAIL;

        // pass 13¹ø
        shaderCom->ApplyPass(SpriteEffectsPass::Flame);

        viBufferCom->BindBufferDesc();

        viBufferCom->Render();
    }

    return S_OK;
}

HRESULT Monster04Fire::ReadyComponents()
{
    /* Com_Shader */
    if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Shader_VtxPosTex"), TEXT("Com_Shader"), reinterpret_cast<Component**>(&shaderCom))))
        return E_FAIL;

    /* Com_VIBuffer */
    if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_VIBuffer_Rect"), TEXT("Com_VIBuffer"), reinterpret_cast<Component**>(&viBufferCom))))
        return E_FAIL;

    /* Com_Texture */
    if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_Effect_Monster04Fire"), TEXT("Com_Texture"), reinterpret_cast<Component**>(&textureCom))))
        return E_FAIL;

    return S_OK;
}

HRESULT Monster04Fire::BindShaderResources()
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

shared_ptr<Monster04Fire> Monster04Fire::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
    auto pInstance = make_shared<Monster04Fire>(pDevice, pContext);

    if (FAILED(pInstance->InitializePrototype()))
    {
        SHOW_ERROR_MESSAGE("Failed to Created : CMonster04Fire");
        return nullptr;
    }

    return pInstance;
}

shared_ptr<GameObject> Monster04Fire::Clone(void* pArg)
{
    auto pInstance = make_shared<Monster04Fire>(*this);

    if (FAILED(pInstance->Initialize(pArg)))
    {
        SHOW_ERROR_MESSAGE("Failed to Cloned : CMonster04Fire");
        return nullptr;
    }

    return pInstance;
}

Monster04Fire::~Monster04Fire() = default;
