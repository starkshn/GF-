#include "pch.h"
#include "Texture.h"
#include "VIBufferRect.h"
#include "EffectMuzzle.h"
#include "GameInstance.h"
#include "Player.h"

EffectMuzzle::EffectMuzzle(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    Effect(pDevice, pContext)
{
}

EffectMuzzle::EffectMuzzle(const EffectMuzzle& Prototype)
    :
    Effect(Prototype)
{
}

HRESULT EffectMuzzle::InitializePrototype()
{
    return S_OK;
}

HRESULT EffectMuzzle::Initialize(void* pArg)
{
    if (pArg)
        muzzleType = static_cast<MUZZLE_EFFECT_DESC*>(pArg)->eMuzzleType;
    else
        return E_FAIL;

    if (FAILED(__super::Initialize(pArg)))
        return E_FAIL;

    if (FAILED(ReadyComponents()))
        return E_FAIL;

    return S_OK;
}

void EffectMuzzle::PriorityUpdate(_float fTimeDelta)
{

}

void EffectMuzzle::Update(_float fTimeDelta)
{
    __super::Update(fTimeDelta);

    if (IsActive())
    {
        BillBoard();

        // m_pTransformCom->Scaling(3.5f, 30.f, 2.f);

        /*m_fAccScale += fTimeDelta * m_fSP;
        m_fAccScale = min(m_fMaxScale, m_fAccScale);
        m_pTransformCom->Scaling(m_fAccScale, m_fAccScale, m_fAccScale);*/
    }
    else
    {
        // m_fAccScale = 0.f;
    }

}

void EffectMuzzle::LateUpdate(_float fTimeDelta)
{
    if (IsActive())
    {
        gameInstance->AddRenderObject(Renderer::RG_GLOW, this);
    }
}

HRESULT EffectMuzzle::Render()
{
    if (IsActive())
    {
        if (FAILED(BindShaderResources()))
            return E_FAIL;


        auto pObj = gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, LEVEL_GAMEPLAY, TEXT("A"));
        if (pObj)
        {
            Player* pPlayer = static_cast<Player*>(pObj);
            if (pPlayer)
            {
                _uint iModel = pPlayer->GetCurrentModelIndex();
                if (iModel == 1)
                {
                    int a = 10;
                    shaderCom->ApplyPass(SpriteEffectsPass::Muzzle);

                }
                else
                {
                    shaderCom->ApplyPass(SpriteEffectsPass::MuzzleFlipbook);
                }
            }
        }
        else
        {
            auto pObj = gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, LEVEL_BOSS, TEXT("A"));
            if (pObj)
            {
                Player* pPlayer = static_cast<Player*>(pObj);
                if (pPlayer)
                {
                    _uint iModel = pPlayer->GetCurrentModelIndex();
                    if (iModel == 1)
                    {
                        shaderCom->ApplyPass(SpriteEffectsPass::Muzzle);

                    }
                    else
                    {

                        shaderCom->ApplyPass(SpriteEffectsPass::MuzzleFlipbook);

                    }
                }
            }
        }

        // m_pShaderCom->ApplyPass(SpriteEffectsPass::MuzzleFlipbook);

        viBufferCom->BindBufferDesc();

        viBufferCom->Render();
    }


    return S_OK;
}

HRESULT EffectMuzzle::ReadyComponents()
{
    /* Com_Shader */
    if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Shader_VtxPosTex"), TEXT("Com_Shader"), reinterpret_cast<Component**>(&shaderCom))))
        return E_FAIL;

    /* Com_VIBuffer */
    if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_VIBuffer_Rect"), TEXT("Com_VIBuffer"), reinterpret_cast<Component**>(&viBufferCom))))
        return E_FAIL;

    // MuzzleEffect Tex
    {
        switch (muzzleType)
        {
        case Client::MUZZLE_EFFECT_TYPE::PLAYER01:
        {
            if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_Effect_Player01Muzzle"), TEXT("Com_Texture"), reinterpret_cast<Component**>(&textureCom))))
                return E_FAIL;
        }
            break;
        case Client::MUZZLE_EFFECT_TYPE::PLAYER02:
        {
            if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_Effect_Player02Muzzle"), TEXT("Com_Texture"), reinterpret_cast<Component**>(&textureCom))))
                return E_FAIL;
        }
            break;
        case Client::MUZZLE_EFFECT_TYPE::PLAYER03:
        {
            if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_Effect_Player03Muzzle"), TEXT("Com_Texture"), reinterpret_cast<Component**>(&textureCom))))
                return E_FAIL;
        }
            break;
        case Client::MUZZLE_EFFECT_TYPE::PLAYER04:
        {
            if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_Effect_Player04Muzzle"), TEXT("Com_Texture"), reinterpret_cast<Component**>(&textureCom))))
                return E_FAIL;
        }
            break;
        case Client::MUZZLE_EFFECT_TYPE::TYPE_END:
            break;
        default:
            break;
        }
    }

    return S_OK;
}

HRESULT EffectMuzzle::BindShaderResources()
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

shared_ptr<EffectMuzzle> EffectMuzzle::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
    auto pInstance = make_shared<EffectMuzzle>(pDevice, pContext);

    if (FAILED(pInstance->InitializePrototype()))
    {
        SHOW_ERROR_MESSAGE("Failed to Created : CEffectMuzzle");
        return nullptr;
    }

    return pInstance;
}

shared_ptr<GameObject> EffectMuzzle::Clone(void* pArg)
{
    auto pInstance = make_shared<EffectMuzzle>(*this);

    if (FAILED(pInstance->Initialize(pArg)))
    {
        SHOW_ERROR_MESSAGE("Failed to Cloned : CEffectMuzzle");
        return nullptr;
    }

    return pInstance;
}

EffectMuzzle::~EffectMuzzle() = default;
