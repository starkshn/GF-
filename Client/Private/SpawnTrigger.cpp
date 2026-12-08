#include "pch.h"
#include "BoundingAABB.h"
#include "SpawnTrigger.h"
#include "GameInstance.h"
#include "Spawner.h"
#include "Layer.h"
#include "Effect.h"

SpawnTrigger::SpawnTrigger(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    Trigger(pDevice, pContext)
{

}

SpawnTrigger::SpawnTrigger(const SpawnTrigger& Prototype)
    :
    Trigger(Prototype)
{
}

HRESULT SpawnTrigger::InitializePrototype()
{
    return S_OK;
}

HRESULT SpawnTrigger::Initialize(void* pArg)
{
    // TRIGGER_DESC Desc{};
    // Desc.eType = CTrigger::TRIGGER_TYPE::TYPE_SPAWN;
    // Desc.bUseSpawnPos = true;
    // Desc.fRotSpeedPerSec = 0.f;
    // Desc.fSpeedPerSec = 0.f;
    // Desc.strObjectTag = "SPAWNTRIGGER";
    // Desc.vSpawnPos = _float3{-5.f, 0.f, 0.f};

    if (FAILED(__super::Initialize(pArg)))
        return E_FAIL;

    // if (FAILED(ReadyComponents())) return E_FAIL;

    if (FAILED(ReadyComponents(pArg)))
        return E_FAIL;

    return S_OK;
}

void SpawnTrigger::PriorityUpdate(_float fTimeDelta)
{

}

void SpawnTrigger::Update(_float fTimeDelta)
{
    colliderCom->Update(transformCom->GetWorldMatrix());
}

void SpawnTrigger::LateUpdate(_float fTimeDelta)
{
    gameInstance->AddRenderObject(Renderer::RG_NONBLEND, this);
    
    if (colliderCom->Intersect(GetTargetCollider()))
    {
        if (false == GetIsTriggered())
        {
            SetIsTriggered(true);

            for (auto& pSpawner : spawners)
            {
                if (FAILED(pSpawner->SpawnMonster()))
                {
                    SHOW_ERROR_MESSAGE("Spawn Monster Error!");
                }
            }

            for (auto& pSpawner : spawners)
                gameInstance->ActiveMonsters(levelIndex, pSpawner->GetLayerTag(), 0);
        }

        ActiveLightAndEffect();
        
    }
}

HRESULT SpawnTrigger::Render()
{
    return S_OK;
}

void SpawnTrigger::ActiveSpawnTrigger()
{
    if (false == GetIsTriggered())
    {
        for (auto& pSpawner : spawners)
        {
            if (FAILED(pSpawner->SpawnMonster()))
            {
                SHOW_ERROR_MESSAGE("Spawn Monster Error!");
            }
        }

        for (auto& pSpawner : spawners)
        {
            gameInstance->ActiveMonsters(levelIndex, pSpawner->GetLayerTag(), 0);
        }
    }
}

void SpawnTrigger::ActiveLightAndEffect()
{
    if ("FirstSpawnTrigger" == GetObjectTag())
    {
        for (_int i = 0; i < 8; ++i)
        {
            string strLightName = "S1TorchLight";
            gameInstance->EnablePointLight(strLightName + to_string(i));
        }

        auto pLayer = gameInstance->FindLayer(levelIndex, TEXT("Layer_S1TorchEffect"));
        if (pLayer)
        {
            auto List = pLayer->GetGameObjectList();
            for (auto pLightEffect : List)
                if (pLightEffect)
                    static_cast<Effect*>(pLightEffect)->Active();
        }
    }
    else if ("FourSpawnTrigger" == GetObjectTag())
    {
        // 라이트 : 3개
        for (_int i = 0; i < 3; ++i)
        {
            string strLightName = "S2TorchLight";
            gameInstance->EnablePointLight(strLightName + to_string(i));
        }

        auto pLayer = gameInstance->FindLayer(levelIndex, TEXT("Layer_S2TorchEffect"));
        if (pLayer)
        {
            auto List = pLayer->GetGameObjectList();
            for (auto pLightEffect : List)
                if (pLightEffect)
                    static_cast<Effect*>(pLightEffect)->Active();
        }
    }
    else if ("SixSpawnTrigger" == GetObjectTag())
    {
        // Light : 6
        for (_int i = 0; i < 6; ++i)
        {
            string strLightName = "S3TorchLight";
            gameInstance->EnablePointLight(strLightName + to_string(i));
        }

        auto pLayer = gameInstance->FindLayer(levelIndex, TEXT("Layer_S3TorchEffect"));
        if (pLayer)
        {
            auto List = pLayer->GetGameObjectList();
            for (auto pLightEffect : List)
                if (pLightEffect)
                    static_cast<Effect*>(pLightEffect)->Active();
        }
    }
}

HRESULT SpawnTrigger::ReadyComponents()
{
    /* Com_Collider */
    BoundingAABB::BOUND_AABB_DESC		ColliderDesc{};
    ColliderDesc.vExtents = _float3(0.6f, 1.3f, 5.f);

    _vector vPos = transformCom->GetTransformState(Transform::STATE_POS);
    ColliderDesc.vCenter = _float3(0.f, 0.f, 0.f);

    if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Collider_AABB"), TEXT("Com_Collider"), reinterpret_cast<Component**>(&colliderCom), &ColliderDesc)))
        return E_FAIL;

    return S_OK;
}

HRESULT SpawnTrigger::ReadyComponents(void* pArg)
{
    if (nullptr != pArg)
    {
        TRIGGER_DESC* pDesc = static_cast<Trigger::TRIGGER_DESC*>(pArg);
        BoundingAABB::BOUND_AABB_DESC		ColliderDesc{};
        // ColliderDesc.vCenter = pDesc->vSpawnPos;
        ColliderDesc.vExtents = pDesc->vExtents;
        if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Collider_AABB"), TEXT("Com_Collider"), reinterpret_cast<Component**>(&colliderCom), &ColliderDesc)))
            return E_FAIL;
    }

    return S_OK;
}

shared_ptr<SpawnTrigger> SpawnTrigger::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
    auto pInstance = make_shared<SpawnTrigger>(pDevice, pContext);

    if (FAILED(pInstance->InitializePrototype()))
    {
        SHOW_ERROR_MESSAGE("Failed to Created : CSpawnTrigger");
        return nullptr;
    }

    return pInstance;
}

shared_ptr<GameObject> SpawnTrigger::Clone(void* pArg)
{
    auto pInstance = make_shared<SpawnTrigger>(*this);

    if (FAILED(pInstance->Initialize(pArg)))
    {
        SHOW_ERROR_MESSAGE("Failed to Cloned : CSpawnTrigger");
        return nullptr;
    }

    return pInstance;
}

SpawnTrigger::~SpawnTrigger() = default;
