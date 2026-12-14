#include "pch.h"
#include "GameControls.h"
#include "BoundingAABB.h"
#include "Monster03.h"
#include "GameInstance.h"
#include "Collider.h"
#include "Navigation.h"
#include "MonsterWeapon01.h"
#include "ParticleManager.h"

Monster03::Monster03(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    MonsterBase(pDevice, pContext)
{

}

Monster03::Monster03(const Monster03& Prototype)
    :
    MonsterBase(Prototype)
{

}

HRESULT Monster03::InitializePrototype()
{
	return S_OK;
}

HRESULT Monster03::Initialize(void* pArg)
{
    canRoll = true;
    rollRange = 3.f;
    
    aimingRange = 9.f;
    minDistanceFromTarget = 6.f;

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

void Monster03::PriorityUpdate(_float fTimeDelta)
{
    if (Client::freezeMonsters) return;
    __super::PriorityUpdate(fTimeDelta);
}

void Monster03::Update(_float fTimeDelta)
{
    if (Client::freezeMonsters) return;
    updateState = UpdateStateFarRangeAttackMonster(fTimeDelta);

    __super::Update(fTimeDelta);
    colliderCom->Update(transformCom->GetWorldMatrix());
    PlayWalkSound(fTimeDelta);
}

void Monster03::LateUpdate(_float fTimeDelta)
{
    __super::LateUpdate(fTimeDelta);
    gameInstance->AddRenderObject(Renderer::RG_NONBLEND, this);

    // CheckColPlayerBullet();

#ifdef _DEBUG
    //m_pGameInst->AddDebugComponent(m_pColliderCom);
#endif
}

HRESULT Monster03::Render()
{
    //m_pColliderCom->Render();

    return S_OK;
}

// todo
_bool Monster03::UpdateStateFarRangeAttackMonster(_float fTimeDelta)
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
        else if (MONSTER_STATE::MS_MOVE_FRONT & state)
        {
            transformCom->GoFoward(fTimeDelta * 0.3f, navigationComs[GetNavMeshIdx()]);
            RotateMonsterToPlayer(fTimeDelta);
        }
        else if (MONSTER_STATE::MS_MOVE_RIGHT & state)
        {
            transformCom->GoRight(fTimeDelta * 0.3f, navigationComs[GetNavMeshIdx()]);
            transformCom->GoFoward(fTimeDelta * 0.3f, navigationComs[GetNavMeshIdx()]);
            RotateMonsterToPlayer(fTimeDelta);
        }
        else if (MONSTER_STATE::MS_MOVE_LEFT & state)
        {
            transformCom->GoLeft(fTimeDelta * 0.3f, navigationComs[GetNavMeshIdx()]);
            transformCom->GoFoward(fTimeDelta * 0.3f, navigationComs[GetNavMeshIdx()]);
            RotateMonsterToPlayer(fTimeDelta);
        }
        else if (MONSTER_STATE::MS_MOVE_BACK & state)
        {
            transformCom->GoBackward(fTimeDelta * 0.5f, navigationComs[GetNavMeshIdx()]);
            RotateMonsterToPlayer(fTimeDelta);
        }
    }

    _vector vPos = navigationComs[GetNavMeshIdx()]->SetUpHeightOnNavigation(transformCom->GetTransformState(Transform::STATE_POS));
    transformCom->SetTransformState(Transform::STATE_POS, vPos);

    return bUpdate;
}


HRESULT Monster03::ReadyComponents()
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

HRESULT Monster03::ReadyPartObjects()
{
    // Body
    {
        StateObjectBody::STATE_OBJECT_BODY_DESC Desc = {};
        Desc.pOwner = this;
        Desc.pParentMatrix = transformCom->GetWorldMatrixPtr();
        Desc.pState = &state;
        Desc.pPrevState = &prevState;
        Desc.iNumModels = 1;
        Desc.iLevelIndex = levelIndex;

        partObjects[PART_BODY] = gameInstance->CloneGameObject(LEVEL_GLOBAL, TEXT("Prototype_GameObject_MonsterBody03"), &Desc);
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

        partObjects[PART_WEAPON] = gameInstance->CloneGameObject(LEVEL_GLOBAL, TEXT("Prototype_GameObject_MonsterWeapon03"), &Desc);
        if (partObjects[PART_WEAPON]) partObjects[PART_WEAPON]->SetParentObject(shared_from_this());
        if (nullptr == partObjects[PART_WEAPON])
            return E_FAIL;
    }

    return S_OK;
}

void Monster03::CheckTrailAlertPoint()
{
    if (false == strcmp("ATTACK01_START", currentAlertPointName.c_str()))
    {
        MonsterWeaponBase* pWeapon = static_cast<MonsterWeaponBase*>(partObjects[PART_WEAPON].get());
        if (pWeapon)
        {
            if (FAILED(pWeapon->FireProjectile(MonsterWeaponBase::MPT_01)))
            {
                SHOW_ERROR_MESSAGE("CMonster03::CheckTrailAlertPoint Fire Projectile Error!");
            }
        }

        currentAlertPointName = "None";
    }
}

shared_ptr<Monster03> Monster03::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
    auto pInstance = make_shared<Monster03>(pDevice, pContext);

    if (FAILED(pInstance->InitializePrototype()))
    {
        SHOW_ERROR_MESSAGE("Failed to Created : CMonster03");
        return nullptr;
    }

    return pInstance;
}

shared_ptr<GameObject> Monster03::Clone(void* pArg)
{
    auto pInstance = make_shared<Monster03>(*this);

    if (FAILED(pInstance->Initialize(pArg)))
    {
        SHOW_ERROR_MESSAGE("Failed to Cloned : CMonster03");
        return nullptr;
    }

    return pInstance;
}

Monster03::~Monster03() = default;
