#include "pch.h"
#include "BoundingAABB.h"
#include "UITrigger.h"
#include "GameInstance.h"
#include "Layer.h"
#include "UITexPerspective.h"
#include "MonsterManager.h"
#include "EffectManager.h"

UITrigger::UITrigger(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    Trigger(pDevice, pContext)
{
}

UITrigger::UITrigger(const UITrigger& Prototype)
    :
    Trigger(Prototype)
{
}

HRESULT UITrigger::InitializePrototype()
{
    return S_OK;
}

HRESULT UITrigger::Initialize(void* pArg)
{
    if (!pArg)
        return E_FAIL;

    if (FAILED(__super::Initialize(pArg)))
        return E_FAIL;

    if (FAILED(ReadyComponents(pArg)))
        return E_FAIL;

    return S_OK;
}

void UITrigger::PriorityUpdate(_float fTimeDelta)
{
}

void UITrigger::Update(_float fTimeDelta)
{
    colliderCom->Update(transformCom->GetWorldMatrix());
}

void UITrigger::LateUpdate(_float fTimeDelta)
{
    static _uint iSoundID = 0;
    static _bool bOnce = 1;


    gameInstance->AddRenderObject(Renderer::RG_NONBLEND, this);

    if (colliderCom->Intersect(GetTargetCollider()))
    {
        if (notUse)
            return;

        string strTargetInterMoveObjName = "";
        if (GetObjectTag() == "UITrigger0")
            strTargetInterMoveObjName = "InterMove0";
        else if (GetObjectTag() == "UITrigger1")
            strTargetInterMoveObjName = "InterMove1";
        else if (GetObjectTag() == "UITrigger2")
            strTargetInterMoveObjName = "InterMove2";

        auto pLayer = gameInstance->FindLayer(levelIndex, TEXT("Layer_InterMove"));
        if (pLayer)
        {
            auto pObjs = pLayer->GetGameObjectList();
            if (!pObjs.empty())
            {
                auto iter = pObjs.begin();
                for (; iter != pObjs.end(); ++iter)
                    if ((*iter)->GetObjectTag() == strTargetInterMoveObjName)
                        break;

                if (iter != pObjs.end())
                {
                    auto pUITexPers = static_cast<UITexPerspective*>(gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, LEVEL_GLOBAL, TEXT("Layer_UI_Perspetive")));
                    if (pUITexPers)
                    {
                        pUITexPers->ActiveRender();
                        pUITexPers->SetTargetObj(*iter);
                        activeUI = true;

                        MonsterManager::GetInstance()->SetUpdateDoor(true);


                        auto pComInterMove = static_cast<Transform*>((*iter)->GetComponent(TEXT("Com_Transform")));
                        _vector vPosInterMove = pComInterMove->GetTransformState(Transform::STATE_POS);
                        HIT_RESULT Hit = {};
                        XMStoreFloat3(&Hit.vHitPos, vPosInterMove);


                        if (GetObjectTag() == "UITrigger0")
                        {
                            _vector vRight = pComInterMove->GetTransformState(Transform::STATE_LOOK);
                            XMStoreFloat3(&Hit.vNormal, vRight);
                        }
                        else if (GetObjectTag() == "UITrigger1")
                        {
                            _vector vRight = pComInterMove->GetTransformState(Transform::STATE_RIGHT);
                            XMStoreFloat3(&Hit.vNormal, vRight);
                        }
                        else if (GetObjectTag() == "UITrigger2")
                        {
                            _vector vRight = pComInterMove->GetTransformState(Transform::STATE_RIGHT);
                            XMStoreFloat3(&Hit.vNormal, vRight);
                        }

                        EffectManager::GetInstance()->ActiveEffect(EffectManager::EFFECT_DOOR, Hit);
                    }
                }
            }

            if (bOnce)
            {
                bOnce = 0;
                gameInstance->PlaySoundEffect(TEXT("DoorActive.mp3"), 0.8f);
                iSoundID = gameInstance->GetNowEffectID();
            }
        }
    }
    else
    {
        if (activeUI)
        {
            auto pUITexPers = static_cast<UITexPerspective*>(gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, LEVEL_GLOBAL, TEXT("Layer_UI_Perspetive")));
            if (pUITexPers)
            {
                pUITexPers->DeActiveRender();
                pUITexPers->SetTargetObj(nullptr);
                activeUI = false;

                MonsterManager::GetInstance()->SetUpdateDoor(false);
                EffectManager::GetInstance()->DeActiveEffect(EffectManager::EFFECT_DOOR);

                if (bOnce == 0)
                {
                    gameInstance->StopSound(iSoundID);
                    bOnce = 1;
                }
            }
        }
    }
}

HRESULT UITrigger::Render()
{
    // m_pColliderCom->Render();
    return S_OK;
}

void UITrigger::ActiveUIsAndEffects()
{
}

void UITrigger::DeActiveUIsAndEffects()
{
}

HRESULT UITrigger::ReadyComponents()
{
    BoundingAABB::BOUND_AABB_DESC		ColliderDesc{};
    ColliderDesc.vExtents = _float3(0.6f, 1.3f, 5.f);

    _vector vPos = transformCom->GetTransformState(Transform::STATE_POS);
    ColliderDesc.vCenter = _float3(0.f, 0.f, 0.f);

    if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Collider_AABB"), TEXT("Com_Collider"), reinterpret_cast<Component**>(&colliderCom), &ColliderDesc)))
        return E_FAIL;

    return S_OK;
}

HRESULT UITrigger::ReadyComponents(void* pArg)
{
    if (nullptr != pArg)
    {
        TRIGGER_DESC* pDesc = static_cast<Trigger::TRIGGER_DESC*>(pArg);
        BoundingAABB::BOUND_AABB_DESC		ColliderDesc{};
        ColliderDesc.vExtents = pDesc->vExtents;
        if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Collider_AABB"), TEXT("Com_Collider"), reinterpret_cast<Component**>(&colliderCom), &ColliderDesc)))
            return E_FAIL;
    }

    return S_OK;
}

shared_ptr<UITrigger> UITrigger::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
    auto pInstance = make_shared<UITrigger>(pDevice, pContext);

    if (FAILED(pInstance->InitializePrototype()))
    {
        SHOW_ERROR_MESSAGE("Failed to Created : CUITrigger");
        return nullptr;
    }

    return pInstance;
}

shared_ptr<GameObject> UITrigger::Clone(void* pArg)
{
    auto pInstance = make_shared<UITrigger>(*this);

    if (FAILED(pInstance->Initialize(pArg)))
    {
        SHOW_ERROR_MESSAGE("Failed to Cloned : CUITrigger");
        return nullptr;
    }

    return pInstance;
}

UITrigger::~UITrigger() = default;
