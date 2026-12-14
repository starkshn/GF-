#include "pch.h"
#include "GameControls.h"
#include "BoundingAABB.h"
#include "Monster06.h"
#include "GameInstance.h"
#include "Collider.h"
#include "MonsterWeapon02.h"
#include "Navigation.h"
#include "ParticleManager.h"

Monster06::Monster06(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    MonsterBase(pDevice, pContext)
{

}

Monster06::Monster06(const Monster06& Prototype)
    :
    MonsterBase(Prototype)
{

}

HRESULT Monster06::InitializePrototype()
{
    return S_OK;
}

HRESULT Monster06::Initialize(void* pArg)
{
    //MONSTER_DESC Desc = {};
    //Desc.iNumPartObjects = PART_END;
    //Desc.fSpeedPerSec = 5.f;
    //Desc.fRotSpeedPerSec = XMConvertToRadians(180.f);
    //Desc.strObjectTag = "MONSTER_06";
    //Desc.bUseSpawnPos = true;

    //_float vAttackRanges[1] = { 4.5f };
    //Desc.pAttackRanges = vAttackRanges;
    //Desc.iNumAttackRanges = 1;

    //// TODO -> 여기서 파일에서 읽어와서 값을 써야한다.
    //Desc.vSpawnPos = _float3{ 0.f, 0.f, 4.f };

    //_float vAttackCoolTimes[2] = { 0.f, 5.f };
    //Desc.pAttackCoolTimes = vAttackCoolTimes;

    canRoll = true;
    rollRange = 3.f;

    SetForceState(MONSTER_STATE::MS_DEACTIVE);
    prevState = MONSTER_STATE::MS_DEACTIVE;

    // SetForceState(MONSTER_STATE::MS_IDLE);
    // m_iPrevState = MONSTER_STATE::MS_IDLE;

    if (FAILED(__super::Initialize(pArg)))
        return E_FAIL;

    if (FAILED(ReadyComponents()))
        return E_FAIL;

    if (FAILED(ReadyPartObjects()))
        return E_FAIL;

    return S_OK;
}

void Monster06::PriorityUpdate(_float fTimeDelta)
{
    if (Client::freezeMonsters) return;
    __super::PriorityUpdate(fTimeDelta);
}

void Monster06::Update(_float fTimeDelta)
{
    if (Client::freezeMonsters) return;
    updateState = UpdateStateCloseRangeAttackMonster(fTimeDelta);
    
    colliderCom->Update(transformCom->GetWorldMatrix());

    __super::Update(fTimeDelta);
}

void Monster06::LateUpdate(_float fTimeDelta)
{
    gameInstance->AddRenderObject(Renderer::RG_NONBLEND, this);

    __super::LateUpdate(fTimeDelta);

    if (!Client::freezeMonsters) PlayWalkSound(fTimeDelta);

#ifdef _DEBUG
    //m_pGameInst->AddDebugComponent(m_pColliderCom);
#endif
}

HRESULT Monster06::Render()
{
    //m_pColliderCom->Render();

    return S_OK;
}

_bool Monster06::UpdateStateCloseRangeAttackMonster(_float fTimeDelta)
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
        if (MONSTER_STATE::MS_ATTACK & state)
        {
            if (ATTACK_RUSH == GetAttackAnimIndex() && (false == strcmp("RUSH", currentAlertPointName.c_str())))
            {
                rushAcctime += fTimeDelta;

                if (AlmostEqual(rushAcctime, rushTime))
                {
                    rushAcctime = 0.f;
                    currentAlertPointName = "NONE";
                    SetCurrentAttackAnimIndexInCoolTime();
                }
                else
                    transformCom->GoFoward(fTimeDelta * rushSpeed, navigationComs[GetNavMeshIdx()]);
            }
        }
        else if (MONSTER_STATE::MS_CHASE & state)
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
                {
                    transformCom->GoLeft(fTimeDelta * rollSpeed, navigationComs[GetNavMeshIdx()]);
                }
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
                {
                    transformCom->GoRight(fTimeDelta * rollSpeed, navigationComs[GetNavMeshIdx()]);
                }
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

HRESULT Monster06::ReadyComponents()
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

HRESULT Monster06::ReadyPartObjects()
{
    // Body
    {
        StateObjectBody::STATE_OBJECT_BODY_DESC Desc = {};
        Desc.pParentMatrix = transformCom->GetWorldMatrixPtr();
        Desc.pState = &state;
        Desc.pPrevState = &prevState;
        Desc.pOwner = this;
        Desc.iNumModels = 1;

        partObjects[PART_BODY] = gameInstance->CloneGameObject(LEVEL_GLOBAL, TEXT("Prototype_GameObject_MonsterBody06"), &Desc);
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
        Desc.pSocketMatrix = static_cast<MonsterBody02*>(partObjects[PART_BODY].get())->GetBoneCombiedMatrix("Bip001 Prop1");

        partObjects[PART_WEAPON] = gameInstance->CloneGameObject(LEVEL_GLOBAL, TEXT("Prototype_GameObject_MonsterWeapon06"), &Desc);
        if (partObjects[PART_WEAPON]) partObjects[PART_WEAPON]->SetParentObject(shared_from_this());
        if (nullptr == partObjects[PART_BODY])
            return E_FAIL;
    }

    return S_OK;
}

void Monster06::CheckTrailAlertPoint()
{
    if (false == strcmp("ATTACK01START", currentAlertPointName.c_str()))
    {
        EffectManager::GetInstance()->ActiveEffect(EffectManager::PIERCING_TRAIL, HIT_RESULT{}, partObjects[PART_WEAPON].get());
        currentAlertPointName = "None";
    }
}

shared_ptr<Monster06> Monster06::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
    auto pInstance = make_shared<Monster06>(pDevice, pContext);

    if (FAILED(pInstance->InitializePrototype()))
    {
        SHOW_ERROR_MESSAGE("Failed to Created : CMonster06");
        return nullptr;
    }

    return pInstance;
}

shared_ptr<GameObject> Monster06::Clone(void* pArg)
{
    auto pInstance = make_shared<Monster06>(*this);

    if (FAILED(pInstance->Initialize(pArg)))
    {
        SHOW_ERROR_MESSAGE("Failed to Cloned : CMonster06");
        return nullptr;
    }

    return pInstance;
}

Monster06::~Monster06() = default;
