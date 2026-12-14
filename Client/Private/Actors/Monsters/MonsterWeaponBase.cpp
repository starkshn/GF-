#include "pch.h"
#include "MonsterWeaponBase.h"
#include "GameInstance.h"
#include "TestPlayer.h"
#include "Model.h"

MonsterWeaponBase::MonsterWeaponBase(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    StateObjectWeapon(pDevice, pContext)
{

}

MonsterWeaponBase::MonsterWeaponBase(const MonsterWeaponBase& Prototype)
    :
    StateObjectWeapon(Prototype)
{

}

HRESULT MonsterWeaponBase::InitializePrototype()
{
    return S_OK;
}

HRESULT MonsterWeaponBase::Initialize(void* pArg)
{
    if (FAILED(__super::Initialize(pArg)))
        return E_FAIL;

    _uint iCurLevelID = GetOwnerLevelID();
    Collider* pOtherCollider = static_cast<Collider*>(gameInstance->GetComponent(iCurLevelID, TEXT("A"), TEXT("Com_Collider")));
    if (nullptr != pOtherCollider)
        otherCol = pOtherCollider;
    else
        return E_FAIL;

    return S_OK;
}

_uint MonsterWeaponBase::GetOwnerLevelID()
{
    if (nullptr != owner)
        return static_cast<MonsterBase*>(owner)->GetCurrentLevelID();

    return 0;
}

HRESULT MonsterWeaponBase::FireProjectile(MONSTER_PROJECTILE_TYPE eType)
{
    if (owner)
    {
        _vector vWeaponWorldPos = GetSocketWorldMatrix().r[3];
        _vector vPlayerWorldPos = static_cast<MonsterBase*>(owner)->GetPlayerPos();
        _vector vBulletDir = XMVector3Normalize(vPlayerWorldPos - vWeaponWorldPos);

        if (FAILED(CreateProjectile(eType, vBulletDir)))
            return E_FAIL;
    }
    else
    {
        SHOW_ERROR_MESSAGE("CMonsterWeaponBase::FireProjectile Error Owner is nullptr");
        return E_FAIL;
    }

    return S_OK;
}

HRESULT MonsterWeaponBase::CreateProjectile(MONSTER_PROJECTILE_TYPE eType, _fvector vBulletDir)
{
    Projectile::PROJECTILE_DESC Desc = {};
    Desc.bUseSpawnPos = true;
    _vector WeaponPos = XMVectorSet(worldMatrix.m[3][0], worldMatrix.m[3][1], worldMatrix.m[3][2], worldMatrix.m[3][3]);
    XMStoreFloat3(&Desc.vSpawnPos, WeaponPos);
    Desc.strObjectTag = "MonsterBullet";
    XMStoreFloat3(&Desc.vDir, vBulletDir);
    Desc.fRotSpeedPerSec = 0.f;
    Desc.iLevelIndex = levelIndex;
    Desc.fSpeedPerSec = 25.f;

    if (FAILED(gameInstance->SpawnObject(LEVEL_GLOBAL, TEXT("Prototype_GameObject_MonsterBullet"), levelIndex, TEXT("Layer_MonsterBullet"), &Desc))) 
        return E_FAIL;

    MonsterBullet* pBullet = static_cast<MonsterBullet*>(gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, levelIndex, TEXT("Layer_MonsterBullet")));

    if (pBullet)
    {
        pBullet->Fire();
        Collider* pCol = static_cast<Collider*>(pBullet->GetComponent(TEXT("Com_Collider")));
        if (pCol)
            pCol->SetCollisionOwner(pBullet);
        else
        {
            SHOW_ERROR_MESSAGE("CMonsterWeaponBase::CreateProjectile Error!!!");
            return E_FAIL;
        }
    }
    else
    {
        SHOW_ERROR_MESSAGE("CMonsterWeaponBase::CreateProjectile Error!!!");
        return E_FAIL;
    }

    if (FAILED(ActiveProjectileEffect(eType, pBullet)))
        return E_FAIL;

    return S_OK;
}

HRESULT MonsterWeaponBase::ActiveProjectileEffect(MONSTER_PROJECTILE_TYPE eType, MonsterBullet* pBullet)
{
    if (!pBullet)
        return E_FAIL;

    HIT_RESULT Hit = {};
    _vector vWorldPos = GetSocketWorldMatrix().r[3];
    _vector vLook = static_cast<Transform*>(owner->GetComponent(TEXT("Com_Transform")))->GetTransformState(Transform::STATE_LOOK);
    XMStoreFloat3(&Hit.vHitPos, vWorldPos);
    XMStoreFloat3(&Hit.vNormal, vLook);

    switch (eType)
    {
    case Client::MonsterWeaponBase::MPT_01:
    {
        EffectManager::GetInstance()->ActiveEffect(EffectManager::MONSTER03_FIRE, Hit);
        EffectManager::GetInstance()->ActiveEffect(EffectManager::MONSTER03_TRAIL, Hit, pBullet);
    }
        break;
    case Client::MonsterWeaponBase::MPT_02:
    {
        EffectManager::GetInstance()->ActiveEffect(EffectManager::MONSTER04_FIRE, Hit);
        EffectManager::GetInstance()->ActiveEffect(EffectManager::MONSTER04_TRAIL, Hit, pBullet);
    }
        break;
    case Client::MonsterWeaponBase::MPT_END:
        break;
    default:
        break;
    }

    return S_OK;
}

MonsterWeaponBase::~MonsterWeaponBase() = default;
