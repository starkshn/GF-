#include "pch.h"
#include "BoundingAABB.h"
#include "InterMove.h"
#include "GameInstance.h"
#include "Collider.h"
#include "Stage01.h"
#include "Player.h"
#include "StateObjectContainer.h"
#include "MonsterManager.h"
#include "LevelLoading.h"
#include "LevelGamePlay.h"
#include "UITex.h"
#include "Layer.h"


InterMove::InterMove(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    InterTrigger(pDevice, pContext)
{

}

InterMove::InterMove(const InterMove& Prototype)
    :
    InterTrigger(Prototype)
{

}

HRESULT InterMove::InitializePrototype()
{
    return S_OK;
}

HRESULT InterMove::Initialize(void* pArg)
{
    if (nullptr != pArg)
    {
        INTER_MOVE_DESC* pDesc = static_cast<INTER_MOVE_DESC*>(pArg);
        moveEndPos = pDesc->vMoveEndPos;
    }

    if (FAILED(__super::Initialize(pArg)))
        return E_FAIL;

    if (FAILED(ReadyComponents(pArg)))
        return E_FAIL;

    return S_OK;
}

void InterMove::PriorityUpdate(_float fTimeDelta)
{

}

void InterMove::Update(_float fTimeDelta)
{
    if (colliderCom)
        colliderCom->Update(transformCom->GetWorldMatrix());
}

// 
void InterMove::LateUpdate(_float fTimeDelta)
{
    gameInstance->AddRenderObject(Renderer::RG_NONBLEND, this);

    if (colliderCom->Intersect(GetTargetCollider()))
    {
        interWithPlayer = true;
        ShowUI();
    }
    else
    {
        if (interWithPlayer)
            CloseUI();

        interWithPlayer = false;
    }

    if (interWithPlayer)
    {
        if (gameInstance->KeyDown(KEY::F))
        {
            MovePlayerToEndPos();
            CloseUI();
            DeActivePointLightsAndTorchEffect();
            interWithPlayer = false;

            gameInstance->PlaySoundEffect(TEXT("InterMove.mp3"), 10.f);
        }
    }
}

HRESULT InterMove::Render()
{
    return S_OK;
}

void InterMove::MovePlayerToEndPos()
{
    if (interMoveIdx == IDX_END)
        return;

    GameObject* pObj = gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, LEVEL_GAMEPLAY, TEXT("A"));
    if (pObj)
    {
        Transform* pTC = static_cast<Transform*>(pObj->GetComponent(TEXT("Com_Transform")));
        if (pTC)
        {
            _vector vPos = XMVectorSet(moveEndPos.x, moveEndPos.y, moveEndPos.z, 1.f);
            pTC->SetTransformState(Transform::STATE_POS, vPos);
            
            switch (interMoveIdx)
            {
            case Client::InterMove::S1_TO_S2:
                static_cast<StateObjectContainer*>(pObj)->SetNavMeshIdx(1);
                break;
            case Client::InterMove::S2_TO_S3:
                static_cast<StateObjectContainer*>(pObj)->SetNavMeshIdx(2);
                break;
            case Client::InterMove::S_BOSS:
                static_cast<LevelGamePlay*>(gameInstance->GetCurLevel())->GoBossLevel();
                break;
            case Client::InterMove::IDX_END:
                break;
            default:
                break;
            }
        }
    }
}

// UITexPlayerKeyF
void InterMove::ShowUI()
{
    auto pUI = static_cast<UITex*>(gameInstance->GetEleUI("UITexPlayerKeyF"));
    if (pUI)
    {
        pUI->ActiveRender();
    }
    
}

void InterMove::CloseUI()
{
    auto pUI = static_cast<UITex*>(gameInstance->GetEleUI("UITexPlayerKeyF"));
    if (pUI)
    {
        pUI->DeActiveRender();
    }
}

void InterMove::DeActivePointLightsAndTorchEffect()
{
    if (GetObjectTag() == "InterMove0")
    {
        for (_int i = 0; i < 8; ++i)
        {
            string strLightName = "S1TorchLight";
            gameInstance->DisablePointLight(strLightName + to_string(i));
        }

        auto pLayer = gameInstance->FindLayer(levelIndex, TEXT("Layer_S1TorchEffect"));
        if (pLayer)
        {
            auto List = pLayer->GetGameObjectList();
            for (auto pLightEffect : List)
                if (pLightEffect)
                    static_cast<Effect*>(pLightEffect)->DeActive();
        }
    }
    else if (GetObjectTag() == "InterMove1")
    {
        for (_int i = 0; i < 3; ++i)
        {
            string strLightName = "S2TorchLight";
            gameInstance->DisablePointLight(strLightName + to_string(i));
        }

        auto pLayer = gameInstance->FindLayer(levelIndex, TEXT("Layer_S2TorchEffect"));
        if (pLayer)
        {
            auto List = pLayer->GetGameObjectList();
            for (auto pLightEffect : List)
                if (pLightEffect)
                    static_cast<Effect*>(pLightEffect)->DeActive();
        }
    }
    else if (GetObjectTag() == "InterMove2")
    {
        for (_int i = 0; i < 6; ++i)
        {
            string strLightName = "S3TorchLight";
            gameInstance->DisablePointLight(strLightName + to_string(i));
        }

        auto pLayer = gameInstance->FindLayer(levelIndex, TEXT("Layer_S3TorchEffect"));
        if (pLayer)
        {
            auto List = pLayer->GetGameObjectList();
            for (auto pLightEffect : List)
                if (pLightEffect)
                    static_cast<Effect*>(pLightEffect)->DeActive();
        }
    }
}

HRESULT InterMove::ReadyComponents()
{
    return S_OK;
}

HRESULT InterMove::ReadyComponents(void* pArg)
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

shared_ptr<InterMove> InterMove::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
    auto pInstance = make_shared<InterMove>(pDevice, pContext);

    if (FAILED(pInstance->InitializePrototype()))
    {
        SHOW_ERROR_MESSAGE("Failed to Created : CInterMove");
        return nullptr;
    }

    return pInstance;
}

shared_ptr<GameObject> InterMove::Clone(void* pArg)
{
    auto pInstance = make_shared<InterMove>(*this);

    if (FAILED(pInstance->Initialize(pArg)))
    {
        SHOW_ERROR_MESSAGE("Failed to Cloned : CInterMove");
        return nullptr;
    }

    return pInstance;
}

InterMove::~InterMove() = default;
