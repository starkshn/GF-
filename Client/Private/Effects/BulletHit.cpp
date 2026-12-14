#include "pch.h"
#include "Shader.h"
#include "Texture.h"
#include "VIBufferRect.h"
#include "BulletHit.h"
#include "GameInstance.h"

BulletHit::BulletHit(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    Effect(pDevice, pContext)
{
}

BulletHit::BulletHit(const BulletHit& Prototype)
    :
    Effect(Prototype)
{
}

HRESULT BulletHit::InitializePrototype()
{
    return S_OK;
}

HRESULT BulletHit::Initialize(void* pArg)
{
    if (!pArg)
        return E_FAIL;

    hitType = static_cast<BULLET_HIT_DESC*>(pArg)->eHitType;

    if (FAILED(__super::Initialize(pArg)))
        return E_FAIL;

    if (FAILED(ReadyComponents()))
        return E_FAIL;

    return S_OK;
}

void BulletHit::PriorityUpdate(_float fTimeDelta)
{

}

void BulletHit::Update(_float fTimeDelta)
{
    if (IsActive())
    {
        __super::Update(fTimeDelta);
        BillBoard();

        switch (hitType)
        {
        case Client::BULLET_HIT_TYPE::PLAYER01:
            break;
        case Client::BULLET_HIT_TYPE::PLAYER02:
            break;
        case Client::BULLET_HIT_TYPE::PLAYER03:
            transformCom->Scaling(3.f, 3.f, 3.f);
            break;
        case Client::BULLET_HIT_TYPE::PLAYER04:
            transformCom->Scaling(2.f, 2.f, 2.f);
            break;
        case Client::BULLET_HIT_TYPE::TYPE_END:
            break;
        default:
            break;
        }
    }
}

void BulletHit::LateUpdate(_float fTimeDelta)
{
    if (IsActive())
        gameInstance->AddRenderObject(Renderer::RG_BLEND, this);
}

HRESULT BulletHit::Render()
{
    if (IsActive())
    {
        if (FAILED(BindShaderResources()))
            return E_FAIL;

        switch (hitType)
        {
        case Client::BULLET_HIT_TYPE::PLAYER01:
            break;
        case Client::BULLET_HIT_TYPE::PLAYER02:
            break;
        case Client::BULLET_HIT_TYPE::PLAYER03:
            shaderCom->ApplyPass(SpriteEffectsPass::ImpactFlipbook4x4);
            break;
        case Client::BULLET_HIT_TYPE::PLAYER04:
            shaderCom->ApplyPass(SpriteEffectsPass::ImpactFlipbook2x2);
            break;
        case Client::BULLET_HIT_TYPE::TYPE_END:
            break;
        default:
            break;
        }

        viBufferCom->BindBufferDesc();

        viBufferCom->Render();
    }


    return S_OK;
}

HRESULT BulletHit::ReadyComponents()
{
    /* Com_Shader */
    if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Shader_VtxPosTex"), TEXT("Com_Shader"), reinterpret_cast<Component**>(&shaderCom))))
        return E_FAIL;

    /* Com_VIBuffer */
    if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_VIBuffer_Rect"), TEXT("Com_VIBuffer"), reinterpret_cast<Component**>(&viBufferCom))))
        return E_FAIL;

    // Tex
    {
        switch (hitType)
        {
        case Client::BULLET_HIT_TYPE::PLAYER01:
            break;
        case Client::BULLET_HIT_TYPE::PLAYER02:
            break;
        case Client::BULLET_HIT_TYPE::PLAYER03:
        {
            if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_Effect_BulletHit03"), TEXT("Com_Texture"), reinterpret_cast<Component**>(&textureCom))))
                return E_FAIL;
        }

            break;
        case Client::BULLET_HIT_TYPE::PLAYER04:
        {
            if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_Effect_BulletHit04"), TEXT("Com_Texture"), reinterpret_cast<Component**>(&textureCom))))
                return E_FAIL;
        }

            break;
        case Client::BULLET_HIT_TYPE::TYPE_END:
            break;
        default:
            break;
        }
    }


    return S_OK;
}

HRESULT BulletHit::BindShaderResources()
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

shared_ptr<BulletHit> BulletHit::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
    auto pInstance = make_shared<BulletHit>(pDevice, pContext);

    if (FAILED(pInstance->InitializePrototype()))
    {
        SHOW_ERROR_MESSAGE("Failed to Created : CBulletHit");
        return nullptr;
    }

    return pInstance;
}

shared_ptr<GameObject> BulletHit::Clone(void* pArg)
{
    auto pInstance = make_shared<BulletHit>(*this);

    if (FAILED(pInstance->Initialize(pArg)))
    {
        SHOW_ERROR_MESSAGE("Failed to Cloned : CBulletHit");
        return nullptr;
    }

    return pInstance;
}

BulletHit::~BulletHit() = default;
