#include "pch.h"
#include "Collider.h"
#include "Shader.h"
#include "Texture.h"
#include "ProjectileTrail.h"
#include "GameInstance.h"
#include "GameObject.h"
#include "PartObject.h"

ProjectileTrail::ProjectileTrail(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    EffectTrail(pDevice, pContext)
{

}

ProjectileTrail::ProjectileTrail(const ProjectileTrail& Prototype)
    :
    EffectTrail(Prototype)
{

}

HRESULT ProjectileTrail::InitializePrototype()
{
    return S_OK;
}

HRESULT ProjectileTrail::Initialize(void* pArg)
{
    if (pArg)
        trailType = static_cast<PROJECTILE_TRAIL_DESC*>(pArg)->eTrailType;
    else
        return E_FAIL;

    if (FAILED(__super::Initialize(pArg)))
        return E_FAIL;

    if (FAILED(ReadyComponents()))
        return E_FAIL;

    return S_OK;
}

void ProjectileTrail::PriorityUpdate(_float fTimeDelta)
{

}

void ProjectileTrail::Update(_float fTimeDelta)
{
    auto activeOwner = GetOwner();
    if (IsActive())
    {
        __super::Update(fTimeDelta);

        if (!activeOwner)
        {
            DeActive();
            viBufferTrailCom->ResetTrailBuffers();
            return;
        }

        if (activeOwner->IsRemoveFromLayerNextTick())
        {
            DeActive();
            viBufferTrailCom->ResetTrailBuffers();
            SetOwner(nullptr);
            ResetRef(activeOwner);
            return;
        }

        if (activeOwner)
        {
            if (PartObject* pPartObj = dynamic_cast<PartObject*>(activeOwner.get()))
            {
                _matrix MyWorld = transformCom->GetWorldMatrix();
                _matrix WorldMatrix = pPartObj->GetSocketWorldMatrix();
                viBufferTrailCom->AddVertices(MyWorld * WorldMatrix, fTimeDelta);
            }
            else if (GameObject* pObj = dynamic_cast<GameObject*>(activeOwner.get()))
            {
                Collider* pCol = static_cast<Collider*>(pObj->GetComponent(TEXT("Com_Collider")));
                if (pCol)
                {
                    if (pCol->IsEndCollision())
                    {
                        DeActive();
                        viBufferTrailCom->ResetTrailBuffers();
                        SetOwner(nullptr);
                        ResetRef(activeOwner);
                        return;
                    }
                    else
                    {
                        _matrix WorldMatrix = static_cast<Transform*>(pObj->GetComponent(TEXT("Com_Transform")))->GetWorldMatrix();
                        viBufferTrailCom->AddVertices(WorldMatrix, fTimeDelta);
                    }
                }
            }
        }

        if (!IsActive())
        {
            viBufferTrailCom->ResetTrailBuffers();
            SetOwner(nullptr);
            ResetRef(activeOwner);
        }
    }
}

void ProjectileTrail::LateUpdate(_float fTimeDelta)
{
    if (IsActive())
        gameInstance->AddRenderObject(Renderer::RG_BLEND, this);
}

HRESULT ProjectileTrail::Render()
{
    if (IsActive())
    {
        if (FAILED(BindShaderResources()))
            return E_FAIL;

        shaderCom->ApplyPass(TimedTrailPass::Default);

        viBufferTrailCom->BindBufferDesc();

        viBufferTrailCom->Render();
    }


    return S_OK;
}

HRESULT ProjectileTrail::ReadyComponents()
{
    /* Com_Shader */
    if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Shader_VtxPosTex_Time"), TEXT("Com_Shader"), reinterpret_cast<Component**>(&shaderCom))))
        return E_FAIL;

    // TrailBuffer
    {
        VIBufferTrail::TRAIL_DESC Desc = {};
        Desc.fTrailLength = 1.f;

        switch (trailType)
        {
        case Client::PROJECTILE_TRAIL_TYPE::PLAYER01:
        {
            Desc.iNumMaxVertices = 200;
            Desc.fOffset = 0.1f;
            Desc.fLifeTime = 0.25f;
        }
            break;
        case Client::PROJECTILE_TRAIL_TYPE::PLAYER02:
        {
            Desc.iNumMaxVertices = 200;
            Desc.fOffset = 0.15f;
            Desc.fLifeTime = 0.25f; // Æ®·¹ÀÏ ¾ËÆÄ ºí·»µù ½Ã°£, 0.25 Áö³ª¸é ¾ËÆÄºí·»µù µÊ.
        }
            break;
        case Client::PROJECTILE_TRAIL_TYPE::PLAYER03:
        {
            Desc.iNumMaxVertices = 80;
            Desc.fOffset = 0.15f;
            Desc.fLifeTime = 0.25f; // Æ®·¹ÀÏ ¾ËÆÄ ºí·»µù ½Ã°£, 0.25 Áö³ª¸é ¾ËÆÄºí·»µù µÊ.
        }
            break;
        case Client::PROJECTILE_TRAIL_TYPE::PLAYER04:
        {
            Desc.iNumMaxVertices = 200;
            Desc.fOffset = 0.15f;
            Desc.fLifeTime = 0.25f; // Æ®·¹ÀÏ ¾ËÆÄ ºí·»µù ½Ã°£, 0.25 Áö³ª¸é ¾ËÆÄºí·»µù µÊ.
        }
            break;
        case Client::PROJECTILE_TRAIL_TYPE::MONSTER03:
        {
            Desc.iNumMaxVertices = 50;
            Desc.fOffset = 0.3f;
            Desc.fLifeTime = 0.15f; // Æ®·¹ÀÏ ¾ËÆÄ ºí·»µù ½Ã°£, 0.25 Áö³ª¸é ¾ËÆÄºí·»µù µÊ.
        }
            break;
        case Client::PROJECTILE_TRAIL_TYPE::MONSTER04:
        {
            Desc.iNumMaxVertices = 50;
            Desc.fOffset = 0.3f;
            Desc.fLifeTime = 0.15f; // Æ®·¹ÀÏ ¾ËÆÄ ºí·»µù ½Ã°£, 0.25 Áö³ª¸é ¾ËÆÄºí·»µù µÊ.
        }
            break;
        case Client::PROJECTILE_TRAIL_TYPE::TYPE_END:
            break;
        default:
            break;
        }

        if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_VIBuffer_Trail"), TEXT("Com_VIBuffer"), reinterpret_cast<Component**>(&viBufferTrailCom), &Desc)))
            return E_FAIL;
    }

    // Trail Texture
    {
        switch (trailType)
        {
        case Client::PROJECTILE_TRAIL_TYPE::PLAYER01:
        {
            if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_Player01Trail"), TEXT("Com_Texture"), reinterpret_cast<Component**>(&textureCom))))
                return E_FAIL;
        }
            break;
        case Client::PROJECTILE_TRAIL_TYPE::PLAYER02:
        {
            if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_Player02Trail"), TEXT("Com_Texture"), reinterpret_cast<Component**>(&textureCom))))
                return E_FAIL;
        }
            break;
        case Client::PROJECTILE_TRAIL_TYPE::PLAYER03:
        {
            if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_Player03Trail"), TEXT("Com_Texture"), reinterpret_cast<Component**>(&textureCom))))
                return E_FAIL;
        }
            break;
        case Client::PROJECTILE_TRAIL_TYPE::PLAYER04:
        {
            if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_Player04Trail"), TEXT("Com_Texture"), reinterpret_cast<Component**>(&textureCom))))
                return E_FAIL;
        }
            break;
        case Client::PROJECTILE_TRAIL_TYPE::MONSTER03:
        {
            if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_Monster03Trail"), TEXT("Com_Texture"), reinterpret_cast<Component**>(&textureCom))))
                return E_FAIL;
        }
            break;
        case Client::PROJECTILE_TRAIL_TYPE::MONSTER04:
        {
            if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_Monster04Trail"), TEXT("Com_Texture"), reinterpret_cast<Component**>(&textureCom))))
                return E_FAIL;
        }
            break;
        case Client::PROJECTILE_TRAIL_TYPE::TYPE_END:
            break;
        default:
            break;
        }
    }

    return S_OK;
}

HRESULT ProjectileTrail::BindShaderResources()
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

    if (FAILED(gameInstance->BindTextureToShader(shaderCom, "g_SceneDepthTexture", TEXT("SceneDepthTexture"))))
        return E_FAIL;

    if (FAILED(shaderCom->BindRawValue("g_MaxLifeTime", &maxLifeTime, sizeof _float)))
        return E_FAIL;

    if (FAILED(shaderCom->BindRawValue("g_CurLifeTime", &accLifeTime, sizeof _float)))
        return E_FAIL;


    return S_OK;
}

shared_ptr<ProjectileTrail> ProjectileTrail::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
    auto pInstance = make_shared<ProjectileTrail>(pDevice, pContext);

    if (FAILED(pInstance->InitializePrototype()))
    {
        SHOW_ERROR_MESSAGE("Failed to Created : CProjectileTrail");
        return nullptr;
    }

    return pInstance;
}

shared_ptr<GameObject> ProjectileTrail::Clone(void* pArg)
{
    auto pInstance = make_shared<ProjectileTrail>(*this);

    if (FAILED(pInstance->Initialize(pArg)))
    {
        SHOW_ERROR_MESSAGE("Failed to Cloned : CProjectileTrail");
        return nullptr;
    }

    return pInstance;
}

ProjectileTrail::~ProjectileTrail() = default;
