#include "pch.h"
#include "GameControls.h"
#include "BoundingAABB.h"
#include "Monster01.h"
#include "GameInstance.h"
#include "Collider.h"
#include "Navigation.h"
#include "MonsterWeapon01.h"
#include "ParticleManager.h"
#include "EffectManager.h"
#include "SwordTrail.h"

Monster01::Monster01(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    MonsterBase(pDevice, pContext)
{

}

Monster01::Monster01(const Monster01& Prototype)
    :
    MonsterBase(Prototype)
{

}

HRESULT Monster01::InitializePrototype()
{
	return S_OK;
}

HRESULT Monster01::Initialize(void* pArg)
{
    //MONSTER_DESC Desc = {};
    //Desc.iNumPartObjects = PART_END;
    //Desc.fSpeedPerSec = 3.f;
    //Desc.fRotSpeedPerSec = XMConvertToRadians(180.f);
    //Desc.strObjectTag = "Monster01";
    //Desc.bUseSpawnPos = true;
    //
    //Desc.iNumAttackRanges = 2;

    //_float vAttackRanges[2] = { 2.f, 3.f };
    //Desc.pAttackRanges = vAttackRanges;

    //_float vAttackCoolTimes[2] = { 0.f, 0.f };
    //Desc.pAttackCoolTimes = vAttackCoolTimes;

    //// TODO -> 여기서 파일에서 읽어와서 값을 써야한다.
    //Desc.vSpawnPos = _float3{0.f, 0.f, 1.f};

    canRoll = true;
    rollRange = 2.2f;

    SetForceState(MONSTER_STATE::MS_DEACTIVE);
    prevState = MONSTER_STATE::MS_DEACTIVE;

    if (FAILED(__super::Initialize(pArg)))
        return E_FAIL;

    if (FAILED(ReadyComponents()))
        return E_FAIL;

    if (FAILED(ReadyPartObjects()))
        return E_FAIL;

    return S_OK;
}

void Monster01::PriorityUpdate(_float fTimeDelta)
{
    if (Client::freezeMonsters) return;
    __super::PriorityUpdate(fTimeDelta);
}

void Monster01::Update(_float fTimeDelta)
{
    if (Client::freezeMonsters) return;
    updateState = UpdateStateCloseRangeAttackMonster(fTimeDelta);

    __super::Update(fTimeDelta);

    colliderCom->Update(transformCom->GetWorldMatrix());

    PlayWalkSound(fTimeDelta);
}

void Monster01::LateUpdate(_float fTimeDelta)
{
    __super::LateUpdate(fTimeDelta);

    gameInstance->AddRenderObject(Renderer::RG_NONBLEND, this);

    // CheckColPlayerBullet();

#ifdef _DEBUG
    // m_pGameInst->AddDebugComponent(m_pColliderCom);
#endif
}

HRESULT Monster01::Render()
{
    // m_pColliderCom->Render();
    return S_OK;
}

_bool Monster01::UpdateStateCloseRangeAttackMonster(_float fTimeDelta)
{
    _bool bUpdate = __super::UpdateStateCloseRangeAttackMonster(fTimeDelta);

    if (MONSTER_STATE::MS_ACTIVE & state)
    {
        // ACTIVE알람이 울려서 이제 종료를 할 차례이다.
        if (false == strcmp(currentAlertPointName.c_str(), "ACTIVE"))
        {
            currentAlertPointName = "NONE";
            EndActiveAnim();
            SetForceState(MonsterBase::MONSTER_STATE::MS_IDLE);
            return true;
        }
    }

    if (false == bUpdate)
    {
        if (MONSTER_STATE::MS_CHASE & state)
        {
            transformCom->GoFoward(fTimeDelta, navigationComs[GetNavMeshIdx()]);
            RotateMonsterToPlayer(fTimeDelta);
        }
        else if (MONSTER_STATE::MS_ROLL_LEFT & state)
        {
            if ((false == strcmp("ROLLLEFT", currentAlertPointName.c_str())))
            {
                rollAccTime += fTimeDelta;

                if (AlmostEqual(rollTime, rollAccTime))
                {
                    rollAccTime = 0.f;
                    currentAlertPointName = "NONE";
                }
                else
                    transformCom->GoLeft(fTimeDelta * rollSpeed, navigationComs[GetNavMeshIdx()]);
            }
        }
        else if (MONSTER_STATE::MS_ROLL_RIGHT & state)
        {
            if ((false == strcmp("ROLLRIGHT", currentAlertPointName.c_str())))
            {
                rollAccTime += fTimeDelta;

                if (AlmostEqual(rollTime, rollAccTime))
                {
                    rollAccTime = 0.f;
                    currentAlertPointName = "NONE";
                }
                else
                    transformCom->GoRight(fTimeDelta * rollSpeed, navigationComs[GetNavMeshIdx()]);
            }
        }
        else if (MONSTER_STATE::MS_ACTIVE & state)
        {
            // ACTIVE알람이 울려서 이제 종료를 할 차례이다.
            if (false == strcmp(currentAlertPointName.c_str(), "ACTIVE"))
            {
                currentAlertPointName = "NONE";
                EndActiveAnim();
                return true;
            }
        }
    }

    _vector vPos = navigationComs[GetNavMeshIdx()]->SetUpHeightOnNavigation(transformCom->GetTransformState(Transform::STATE_POS));
    transformCom->SetTransformState(Transform::STATE_POS, vPos);

    return bUpdate;
}

void Monster01::CheckTrailAlertPoint()
{
    bool showSwordTrail = false;
    auto* body = partObjects[PART_BODY].get();
    auto* model = body ? dynamic_cast<Model*>(body->GetComponent(TEXT("Com_Model"))) : nullptr;
    if (model && (state & MONSTER_STATE::MS_ATTACK) && model->GetCurAnimationIndex() == 13)
    {
        const float time = model->GetAnimation(13)->GetCurTimeSeconds();
        showSwordTrail = time >= SwordTrail::SoldierStart && time < SwordTrail::SoldierEnd;
    }
    EffectManager::GetInstance()->SetSwordTrailActive(partObjects[PART_WEAPON].get(), showSwordTrail);

    if (false == strcmp(currentAlertPointName.c_str(), "Attack01Start"))
    {
        currentAlertPointName = "None";
    }
    else if (false == strcmp(currentAlertPointName.c_str(), "Attack02Start"))
    {
        HIT_RESULT Hit = {};
        _vector vWorldPos = GetSocketWorldPos();
        Hit.vHitPos;
        XMStoreFloat3(&Hit.vNormal, vWorldPos);
        EffectManager::GetInstance()->ActiveEffect(EffectManager::PIERCING_TRAIL, Hit, partObjects[PART_WEAPON].get());

        currentAlertPointName = "None";
    }
    else if (false == strcmp(currentAlertPointName.c_str(), "ROLLLEFT_START"))
    {
        HIT_RESULT Hit = {};
        EffectManager::GetInstance()->ActiveEffect(EffectManager::CHASE_TRAIL, Hit, this);
        currentAlertPointName = "None";
    }
    else if (false == strcmp(currentAlertPointName.c_str(), "ROLLRIGHT_START"))
    {
        HIT_RESULT Hit = {};
        EffectManager::GetInstance()->ActiveEffect(EffectManager::CHASE_TRAIL, Hit, this);
        currentAlertPointName = "None";
    }
}

void Monster01::EndTrailEffect()
{
    // m_bStartTrailEffect = false;
}

HRESULT Monster01::ReadyComponents()
{
    // Com_Collider
    {
        BoundingAABB::BOUND_AABB_DESC		ColliderDesc{};
        ColliderDesc.vExtents = _float3(0.7f, 1.0f, 0.7f);
        ColliderDesc.vCenter = _float3(0.f, ColliderDesc.vExtents.y, 0.f);

        if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Collider_AABB"), TEXT("Com_Collider"), reinterpret_cast<Component**>(&colliderCom), &ColliderDesc)))
            return E_FAIL;

        colliderCom->SetCollisionOwner(this);
    }

    if (FAILED(ReadyNavMesh()))
        return E_FAIL;

    return S_OK;
}

HRESULT Monster01::ReadyPartObjects()
{
    // Body
    {
        StateObjectBody::STATE_OBJECT_BODY_DESC Desc = {};
        Desc.pParentMatrix = transformCom->GetWorldMatrixPtr();
        Desc.pState = &state;
        Desc.pPrevState = &prevState;
        Desc.pOwner = this;
        Desc.iNumModels = 1;

        partObjects[PART_BODY] = gameInstance->CloneGameObject(LEVEL_GLOBAL, TEXT("Prototype_GameObject_MonsterBody01"), &Desc);
        if (partObjects[PART_BODY]) partObjects[PART_BODY]->SetParentObject(shared_from_this());
        if (nullptr == partObjects[PART_BODY])
            return E_FAIL;
    }


    // Weapon
    {
        StateObjectWeapon::STATE_OBJECT_WEAPON_DESC Desc = {};
        Desc.pOwner = this;
        Desc.pState = &state;
        Desc.pParentMatrix = transformCom->GetWorldMatrixPtr();
        Desc.pSocketMatrix = static_cast<MonsterBody01*>(partObjects[PART_BODY].get())->GetBoneCombiedMatrix("Bip001 Prop1");

        partObjects[PART_WEAPON] = gameInstance->CloneGameObject(LEVEL_GLOBAL, TEXT("Prototype_GameObject_MonsterWeapon01"), &Desc);
        if (partObjects[PART_WEAPON]) partObjects[PART_WEAPON]->SetParentObject(shared_from_this());
        if (nullptr == partObjects[PART_WEAPON])
            return E_FAIL;
    }

    return S_OK;
}

shared_ptr<Monster01> Monster01::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
    auto pInstance = make_shared<Monster01>(pDevice, pContext);

    if (FAILED(pInstance->InitializePrototype()))
    {
        SHOW_ERROR_MESSAGE("Failed to Created : CMonster01");
        return nullptr;
    }

    return pInstance;
}

shared_ptr<GameObject> Monster01::Clone(void* pArg)
{
    auto pInstance = make_shared<Monster01>(*this);

    if (FAILED(pInstance->Initialize(pArg)))
    {
        SHOW_ERROR_MESSAGE("Failed to Cloned : CMonster01");
        return nullptr;
    }

    return pInstance;
}

Monster01::~Monster01() = default;
