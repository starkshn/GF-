#include "pch.h"
#include "GameControls.h"
#include "BoundingAABB.h"
#include "Monster04.h"
#include "GameInstance.h"
#include "Collider.h"
#include "Navigation.h"
#include "MonsterWeapon01.h"
#include "ParticleManager.h"

Monster04::Monster04(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    MonsterBase(pDevice, pContext)
{

}

Monster04::Monster04(const Monster04& Prototype)
    :
    MonsterBase(Prototype)
{

}

HRESULT Monster04::InitializePrototype()
{
    return S_OK;
}

HRESULT Monster04::Initialize(void* pArg)
{
    //MONSTER_DESC Desc = {};
    //Desc.iNumPartObjects = PART_END;
    //Desc.fSpeedPerSec = 4.5f;
    //Desc.fRotSpeedPerSec = XMConvertToRadians(180.f);
    //Desc.strObjectTag = "MONSTER_04";
    //Desc.bUseSpawnPos = true;

    //_float vAttackRanges[1] = { 8.f };
    //Desc.pAttackRanges = vAttackRanges;
    //Desc.iNumAttackRanges = 1;

    //// TODO -> 여기서 파일에서 읽어와서 값을 써야한다.

    //_float vAttackCoolTimes[1] = { 5.f };
    //Desc.pAttackCoolTimes = vAttackCoolTimes;

    //Desc.vSpawnPos = _float3{ 0.f, 0.f, 13.f };

    canRoll = true;
    rollRange = 3.f;
    rollSpeed = 5.5;



    aimingRange = 9.f;
    minDistanceFromTarget = 6.f;

    SetForceState(MONSTER_STATE::MS_DEACTIVE);
    prevState = MONSTER_STATE::MS_DEACTIVE;

    canRollBack = true;

    if (FAILED(__super::Initialize(pArg)))
        return E_FAIL;

    if (FAILED(ReadyComponents()))
        return E_FAIL;

    if (FAILED(ReadyPartObjects()))
        return E_FAIL;


    return S_OK;
}

void Monster04::PriorityUpdate(_float fTimeDelta)
{
    if (Client::freezeMonsters) return;
    __super::PriorityUpdate(fTimeDelta);
}

void Monster04::Update(_float fTimeDelta)
{
    if (Client::freezeMonsters) return;
    updateState = UpdateStateFarRangeAttackMonster(fTimeDelta);

    __super::Update(fTimeDelta);
    colliderCom->Update(transformCom->GetWorldMatrix());
    PlayWalkSound(fTimeDelta);
}

void Monster04::LateUpdate(_float fTimeDelta)
{
    __super::LateUpdate(fTimeDelta);
    gameInstance->AddRenderObject(Renderer::RG_NONBLEND, this);

    // CheckColPlayerBullet();


#ifdef _DEBUG
    //m_pGameInst->AddDebugComponent(m_pColliderCom);
#endif
}

HRESULT Monster04::Render()
{
    //m_pColliderCom->Render();

    return S_OK;
}

// todo
_bool Monster04::UpdateStateFarRangeAttackMonster(_float fTimeDelta)
{
    _bool bUpdate = __super::UpdateStateFarRangeAttackMonster(fTimeDelta);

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


    // 상태를 업데이트 하는 경우가 아닌 경우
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
        else if (MONSTER_STATE::MS_ROLL_BACK & state)
        {
            if ((false == strcmp("ROLLBACK", currentAlertPointName.c_str())))
            {
                rollAccTime += fTimeDelta;

                if (AlmostEqual(rollTime, rollAccTime))
                {
                    rollAccTime = 0.f;
                    currentAlertPointName = "NONE";
                }
                else
                    transformCom->GoBackward(fTimeDelta * rollSpeed, navigationComs[GetNavMeshIdx()]);
            }
        }
        else if (MONSTER_STATE::MS_ACTIVE & state)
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
        else if (MONSTER_STATE::MS_MOVE_FRONT & state)
        {
            transformCom->GoFoward(fTimeDelta, navigationComs[GetNavMeshIdx()]);
            RotateMonsterToPlayer(fTimeDelta);
        }
        else if (MONSTER_STATE::MS_MOVE_RIGHT & state)
        {
            transformCom->GoRight(fTimeDelta, navigationComs[GetNavMeshIdx()]);
            // m_pTransformCom->GoFoward(fTimeDelta * 0.3);
            RotateMonsterToPlayer(fTimeDelta);
        }
        else if (MONSTER_STATE::MS_MOVE_LEFT & state)
        {
            transformCom->GoLeft(fTimeDelta, navigationComs[GetNavMeshIdx()]);
            // m_pTransformCom->GoFoward(fTimeDelta * 0.3);
            RotateMonsterToPlayer(fTimeDelta);
        }
        else if (MONSTER_STATE::MS_MOVE_BACK & state)
        {
            transformCom->GoBackward(fTimeDelta, navigationComs[GetNavMeshIdx()]);
            RotateMonsterToPlayer(fTimeDelta);
        }
    }

    _vector vPos = navigationComs[GetNavMeshIdx()]->SetUpHeightOnNavigation(transformCom->GetTransformState(Transform::STATE_POS));
    transformCom->SetTransformState(Transform::STATE_POS, vPos);

    return bUpdate;
}

void Monster04::CheckTrailAlertPoint()
{
    if (false == strcmp("ATTACK01_START", currentAlertPointName.c_str()))
    {
        MonsterWeaponBase* pWeapon = static_cast<MonsterWeaponBase*>(partObjects[PART_WEAPON].get());

        if (pWeapon)
        {
            if (FAILED(pWeapon->FireProjectile(MonsterWeaponBase::MPT_02)))
            {
                SHOW_ERROR_MESSAGE("CMonster04::CheckTrailAlertPoint Fire Projectile Error!");
            }
        }

        EffectManager::GetInstance()->ActiveEffect(EffectManager::SWORD_TRAIL, HIT_RESULT{}, partObjects[PART_WEAPON].get());
        currentAlertPointName = "None";
    }
}


HRESULT Monster04::ReadyComponents()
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

HRESULT Monster04::ReadyPartObjects()
{
    // Body
    {
        StateObjectBody::STATE_OBJECT_BODY_DESC Desc = {};
        Desc.pParentMatrix = transformCom->GetWorldMatrixPtr();
        Desc.pState = &state;
        Desc.pPrevState = &prevState;
        Desc.pOwner = this;
        Desc.iNumModels = 1;
        Desc.iLevelIndex = levelIndex;


        partObjects[PART_BODY] = gameInstance->CloneGameObject(LEVEL_GLOBAL, TEXT("Prototype_GameObject_MonsterBody04"), &Desc);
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
        Desc.pSocketMatrix = static_cast<MonsterBody03*>(partObjects[PART_BODY].get())->GetBoneCombiedMatrix("Bip001 Prop1");
        Desc.iLevelIndex = levelIndex;

        partObjects[PART_WEAPON] = gameInstance->CloneGameObject(LEVEL_GLOBAL, TEXT("Prototype_GameObject_MonsterWeapon04"), &Desc);
        if (partObjects[PART_WEAPON]) partObjects[PART_WEAPON]->SetParentObject(shared_from_this());
        if (nullptr == partObjects[PART_WEAPON])
            return E_FAIL;
    }

    return S_OK;
}


shared_ptr<Monster04> Monster04::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
    auto pInstance = make_shared<Monster04>(pDevice, pContext);

    if (FAILED(pInstance->InitializePrototype()))
    {
        SHOW_ERROR_MESSAGE("Failed to Created : CMonster04");
        return nullptr;
    }

    return pInstance;
}

shared_ptr<GameObject> Monster04::Clone(void* pArg)
{
    auto pInstance = make_shared<Monster04>(*this);

    if (FAILED(pInstance->Initialize(pArg)))
    {
        SHOW_ERROR_MESSAGE("Failed to Cloned : CMonster04");
        return nullptr;
    }

    return pInstance;
}

Monster04::~Monster04() = default;
