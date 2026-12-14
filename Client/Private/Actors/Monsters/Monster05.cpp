#include "pch.h"
#include "GameControls.h"
#include "BoundingAABB.h"
#include "Monster05.h"
#include "GameInstance.h"
#include "Collider.h"
#include "Navigation.h"
#include "MonsterWeapon01.h"
#include "ParticleManager.h"

Monster05::Monster05(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    MonsterBase(pDevice, pContext)
{

}

Monster05::Monster05(const Monster05& Prototype)
    :
    MonsterBase(Prototype)
{

}

HRESULT Monster05::InitializePrototype()
{
	return S_OK;
}

HRESULT Monster05::Initialize(void* pArg)
{
    //MONSTER_DESC Desc = {};
    //Desc.iNumPartObjects = PART_END;
    //Desc.fSpeedPerSec = 1.5f;
    //Desc.fRotSpeedPerSec = XMConvertToRadians(180.f);
    //Desc.strObjectTag = "MONSTER_05";
    //Desc.bUseSpawnPos = true;
    //
    //_float vAttackRanges[3] = { 5.f, 6.5f, 8.f };
    //Desc.pAttackRanges = vAttackRanges;
    //Desc.iNumAttackRanges = 3;

    //// TODO -> 여기서 파일에서 읽어와서 값을 써야한다.
    //Desc.vSpawnPos = _float3{0.f, 0.f, 16.f};

    //_float vAttackCoolTimes[3] = { 0.f, 0.f, 5.f };
    //Desc.pAttackCoolTimes = vAttackCoolTimes;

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

void Monster05::PriorityUpdate(_float fTimeDelta)
{
    if (Client::freezeMonsters) return;
    __super::PriorityUpdate(fTimeDelta);
}

void Monster05::Update(_float fTimeDelta)
{
    if (Client::freezeMonsters) return;
    updateState = UpdateStateCloseRangeAttackMonster(fTimeDelta);

    __super::Update(fTimeDelta);

    colliderCom->Update(transformCom->GetWorldMatrix());

    // PlayWalkSound(fTimeDelta);
}

void Monster05::LateUpdate(_float fTimeDelta)
{
    __super::LateUpdate(fTimeDelta);
    gameInstance->AddRenderObject(Renderer::RG_NONBLEND, this);

    // CheckColPlayerBullet();


#ifdef _DEBUG
    //m_pGameInst->AddDebugComponent(m_pColliderCom);
#endif
}

HRESULT Monster05::Render()
{
    //m_pColliderCom->Render();

    return S_OK;
}

_bool Monster05::UpdateStateCloseRangeAttackMonster(_float fTimeDelta)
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
        else if (MONSTER_STATE::MS_ATTACK & state)
        {
            _int idx = GetAttackAnimIndex();
            if (ATTACK_SWORD_SWING == GetAttackAnimIndex() && (false == strcmp("ATTACK01", currentAlertPointName.c_str())))
            {
                SetCurrentAttackAnimIndexInCoolTime();  
            }
        }
    }

    _vector vPos = navigationComs[GetNavMeshIdx()]->SetUpHeightOnNavigation(transformCom->GetTransformState(Transform::STATE_POS));
    transformCom->SetTransformState(Transform::STATE_POS, vPos);

    return bUpdate;
}

void Monster05::CheckTrailAlertPoint()
{
    if (false == strcmp("ATTACK01START", currentAlertPointName.c_str()))
    {
        EffectManager::GetInstance()->ActiveEffect(EffectManager::SWORD_TRAIL, HIT_RESULT{}, partObjects[PART_WEAPON].get());
        currentAlertPointName = "None";
    }

    if (false == strcmp("ATTACK02START", currentAlertPointName.c_str()))
    {
        EffectManager::GetInstance()->ActiveEffect(EffectManager::SWORD_TRAIL, HIT_RESULT{}, partObjects[PART_WEAPON].get());
        currentAlertPointName = "None";
    }
}

HRESULT Monster05::ReadyComponents()
{
    // Com_Collider
    {
        BoundingAABB::BOUND_AABB_DESC		ColliderDesc{};
        ColliderDesc.vExtents = _float3(0.8f, 1.0f, 0.8f);
        ColliderDesc.vCenter = _float3(0.f, ColliderDesc.vExtents.y, 0.f);

        if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Collider_AABB"), TEXT("Com_Collider"), reinterpret_cast<Component**>(&colliderCom), &ColliderDesc)))
            return E_FAIL;

        colliderCom->SetCollisionOwner(this);

    }

    if (FAILED(ReadyNavMesh()))
        return E_FAIL;

    return S_OK;
}

HRESULT Monster05::ReadyPartObjects()
{
    // Body
    {
        StateObjectBody::STATE_OBJECT_BODY_DESC Desc = {};
        Desc.pParentMatrix = transformCom->GetWorldMatrixPtr();
        Desc.pState = &state;
        Desc.pPrevState = &prevState;
        Desc.pOwner = this;
        Desc.iNumModels = 1;

        partObjects[PART_BODY] = gameInstance->CloneGameObject(LEVEL_GLOBAL, TEXT("Prototype_GameObject_MonsterBody05"), &Desc);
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

        partObjects[PART_WEAPON] = gameInstance->CloneGameObject(LEVEL_GLOBAL, TEXT("Prototype_GameObject_MonsterWeapon05"), &Desc);
        if (partObjects[PART_WEAPON]) partObjects[PART_WEAPON]->SetParentObject(shared_from_this());
        if (nullptr == partObjects[PART_WEAPON])
            return E_FAIL;
    }

    return S_OK;
}


shared_ptr<Monster05> Monster05::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
    auto pInstance = make_shared<Monster05>(pDevice, pContext);

    if (FAILED(pInstance->InitializePrototype()))
    {
        SHOW_ERROR_MESSAGE("Failed to Created : CMonster05");
        return nullptr;
    }

    return pInstance;
}

shared_ptr<GameObject> Monster05::Clone(void* pArg)
{
    auto pInstance = make_shared<Monster05>(*this);

    if (FAILED(pInstance->Initialize(pArg)))
    {
        SHOW_ERROR_MESSAGE("Failed to Cloned : CMonster05");
        return nullptr;
    }

    return pInstance;
}

Monster05::~Monster05() = default;
