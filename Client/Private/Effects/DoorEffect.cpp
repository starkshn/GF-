#include "pch.h"
#include "Shader.h"
#include "Texture.h"
#include "VIBufferRect.h"
#include "DoorEffect.h"
#include "GameInstance.h"


DoorEffect::DoorEffect(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    Effect(pDevice, pContext)
{
}

DoorEffect::DoorEffect(const DoorEffect& Prototype)
    :
    Effect(Prototype)
{
}

HRESULT DoorEffect::InitializePrototype()
{
    return S_OK;
}

HRESULT DoorEffect::Initialize(void* pArg)
{
    if (!pArg)
        return E_FAIL;

    if (FAILED(__super::Initialize(pArg)))
        return E_FAIL;

    if (FAILED(ReadyComponents()))
        return E_FAIL;

    return S_OK;
}

void DoorEffect::PriorityUpdate(_float fTimeDelta)
{
}

static _bool bRe = false;

void DoorEffect::Update(_float fTimeDelta)
{
    if (IsActive())
    {
        // __super::Update(fTimeDelta);
        // UpdateScaling(fTimeDelta);
        UpdateLoop(fTimeDelta);
    }
}

void DoorEffect::LateUpdate(_float fTimeDelta)
{

    //if (IsActive() && !bRe)
    //{
    //    m_pGameInst->AddRenderObject(CRenderer::RG_GLOW, this);
    //}


    if (IsActive())
    {
        gameInstance->AddRenderObject(Renderer::RG_GLOW, this);
    }
}

HRESULT DoorEffect::Render()
{
    if (IsActive())
    {
        if (FAILED(BindShaderResources()))
            return E_FAIL;

        shaderCom->ApplyPass(SpriteEffectsPass::Portal);
        viBufferCom->BindBufferDesc();
        viBufferCom->Render();
    }

    return S_OK;
}

void DoorEffect::UpdateScaling(_float fTimeDelta)
{
    static _float fLoopTime = 0.f;
    static _float fAcc = 0.f;

    if (bRe)
    {
        fLoopTime += fTimeDelta;
        if (fLoopTime >= 1.f)
        {
            fLoopTime = 0.f;
            bRe = false;
        }

    }
    else
    {
        accLifeTime += fTimeDelta;
        fAcc += fTimeDelta * 7.f;

        if (accLifeTime >= maxLifeTime)
        {
            accLifeTime = 0.f;
            fAcc = 0.f;
            bRe = true;
        }

        // BillBoard();
        transformCom->Scaling(2.f + fAcc, 2.f + fAcc, 2.f + fAcc);
    }
}

void DoorEffect::UpdateLoop(_float fTimeDelta)
{
    static _float fLoopTime = 0.f;
    static _float fAcc = 0.f;

    if (bRe)
    {
        accLifeTime += fTimeDelta;
        fAcc -= fTimeDelta * 0.5f;

        if (accLifeTime >= maxLifeTime)
        {
            accLifeTime = 0.f;
            bRe = false;
        }
    }
    else
    {
        accLifeTime += fTimeDelta;
        fAcc += fTimeDelta * 0.5f;
        
        if (accLifeTime >= maxLifeTime)
        {
            accLifeTime = 0.f;
            fAcc = 0.f;
            // bRe = true;
        }
    }

    transformCom->Scaling(3.f + fAcc, 3.f + fAcc, 3.f + fAcc);

}

HRESULT DoorEffect::ReadyComponents()
{
    /* Com_Shader */
    if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Shader_VtxPosTex"), TEXT("Com_Shader"), reinterpret_cast<Component**>(&shaderCom))))
        return E_FAIL;

    /* Com_VIBuffer */
    if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_VIBuffer_Rect"), TEXT("Com_VIBuffer"), reinterpret_cast<Component**>(&viBufferCom))))
        return E_FAIL;

    if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_EffectDoor"), TEXT("Com_Texture"), reinterpret_cast<Component**>(&textureCom))))
        return E_FAIL;

    return S_OK;
}

HRESULT DoorEffect::BindShaderResources()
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

shared_ptr<DoorEffect> DoorEffect::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
    auto pInstance = make_shared<DoorEffect>(pDevice, pContext);

    if (FAILED(pInstance->InitializePrototype()))
    {
        SHOW_ERROR_MESSAGE("Failed to Created : CDoorEffect");
        return nullptr;
    }

    return pInstance;
}

shared_ptr<GameObject> DoorEffect::Clone(void* pArg)
{
    auto pInstance = make_shared<DoorEffect>(*this);

    if (FAILED(pInstance->Initialize(pArg)))
    {
        SHOW_ERROR_MESSAGE("Failed to Cloned : CDoorEffect");
        return nullptr;
    }

    return pInstance;
}

DoorEffect::~DoorEffect() = default;
