#include "pch.h"
#include "WallAABB.h"
#include "BoundingAABB.h"
#include "GameInstance.h"
#include "Particle.h"
#include "Layer.h"
#include "ParticleManager.h"
#include "EffectManager.h"
#include "BossRock.h"

WallAABB::WallAABB(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    GameObject(pDevice, pContext)
{
}

WallAABB::WallAABB(const WallAABB& Prototype)
    :
    GameObject(Prototype)
{

}

HRESULT WallAABB::InitializePrototype()
{
    return S_OK;
}

HRESULT WallAABB::Initialize(void* pArg)
{
    if (__super::Initialize(pArg))
        return E_FAIL;

    if (ReadyComponents(pArg))
        return E_FAIL;

    return S_OK;
}

void WallAABB::PriorityUpdate(_float fTimeDelta)
{

}

static _float fAcc = 0.f;
static _bool bOnce = 1;

void WallAABB::Update(_float fTimeDelta)
{
    colliderCom->Update(transformCom->GetWorldMatrix());

    if (!bOnce)
    {
        fAcc += fTimeDelta;
        if (fAcc > 0.3f)
        {
            bOnce = 1; 
            fAcc = 0.f;
        }
    }
}

void WallAABB::LateUpdate(_float fTimeDelta)
{
    if (gameInstance->CheckIntersectInLayer(levelIndex, TEXT("Layer_BossRock"), colliderCom, hitRet))
    {
        auto pObj = gameInstance->FindLastObjectInLayer(LEVEL_BOSS, LEVEL_BOSS, TEXT("Layer_BossRock"));
        if (nullptr != pObj)
        {
            BossRock* pBossRock = static_cast<BossRock*>(pObj);
            if (pBossRock->IsFire())
            {
                ParticleManager::GetInstance()->ActiveParticle(ParticleManager::BOSS_ROCK_COL, hitRet);
                ParticleManager::GetInstance()->ActiveParticle(ParticleManager::BOSS_ROCK_COL_DUST, hitRet);
                ParticleManager::GetInstance()->ActiveParticle(ParticleManager::BOSS_ROCK_COL_DUST_LIGHTING, hitRet);
                EffectManager::GetInstance()->DeActiveEffect(EffectManager::BOSS_ROCK_ALERT);

                gameInstance->PlaySoundEffect(TEXT("BossRockCrash.mp3"), 1.f);
            }
        }
    }
}

HRESULT WallAABB::Render()
{
    // m_pColliderCom->Render();

    return S_OK;
}

void WallAABB::CalNotAccuarteHitPosAndNormal(_fvector vPlayerPos, _fvector vNotAccuarteFromPos, _fvector vFromDir, _float3& vOutPos, _float3& vOutNormal)
{
    _vector vDir = vNotAccuarteFromPos - vPlayerPos;
    vDir = XMVector3Normalize(vDir);

    BoundingAABB* pAABB = static_cast<BoundingAABB*>(colliderCom->GetBoundingRaw());
    if (nullptr == pAABB)
        return;

    _float fDist = 0.f;
    _vector vHitPos = {};
    if (pAABB->GetBounding()->Intersects(vPlayerPos, vDir, fDist))
    {
        vHitPos = vPlayerPos + vDir * fDist;
        XMStoreFloat3(&vOutPos, vHitPos);
    }

    _float3 vCenter = const_cast<BoundingAABB*>(pAABB)->GetBounding()->Center;
    _float3 vExtents = const_cast<BoundingAABB*>(pAABB)->GetBounding()->Extents;
    _float3 vMin = const_cast<BoundingAABB*>(pAABB)->GetMin();
    _float3 vMax = const_cast<BoundingAABB*>(pAABB)->GetMax();

    // 충돌 지점과 AABB 중심의 상대 위치 계산
    _float3 vTempHitPos;
    XMStoreFloat3(&vTempHitPos, vHitPos);
    _float3 vRelativePos = { vTempHitPos.x - vCenter.x, vTempHitPos.y - vCenter.y, vTempHitPos.z - vCenter.z };

    // 노말 벡터 초기화
    _float3 vNormal = { 0.0f, 0.0f, 0.0f };

    // 충돌 방향을 기준으로 가장 가까운 축 계산
    if (abs(vRelativePos.x) / vExtents.x > abs(vRelativePos.y) / vExtents.y && abs(vRelativePos.x) / vExtents.x > abs(vRelativePos.z) / vExtents.z) 
    {
        // X축 방향
        vNormal = (vRelativePos.x > 0) ? _float3(1, 0, 0) : _float3(-1, 0, 0);
    }
    else if (abs(vRelativePos.y) / vExtents.y > abs(vRelativePos.z) / vExtents.z) 
    {
        // Y축 방향
        vNormal = (vRelativePos.y > 0) ? _float3(0, 1, 0) : _float3(0, -1, 0);
    }
    else 
    {
        // Z축 방향
        vNormal = (vRelativePos.z > 0) ? _float3(0, 0, 1) : _float3(0, 0, -1);
    }

    vOutNormal = vNormal;
}

void WallAABB::CalHitPosAndNormal(_fvector vPlayerPos, _fvector vPlayertoBulletDir)
{
    BoundingAABB* pAABB = static_cast<BoundingAABB*>(colliderCom->GetBoundingRaw());
    if (nullptr == pAABB)
        return;

    _float fDist = 0.f;
    _vector vHitPos = {};
    if (pAABB->GetBounding()->Intersects(vPlayerPos, vPlayertoBulletDir, fDist))
        vHitPos = vPlayerPos + vPlayertoBulletDir * fDist;

    _float3 vCenter = const_cast<BoundingAABB*>(pAABB)->GetBounding()->Center;
    _float3 vExtents = const_cast<BoundingAABB*>(pAABB)->GetBounding()->Extents;
    _float3 vMin = const_cast<BoundingAABB*>(pAABB)->GetMin();
    _float3 vMax = const_cast<BoundingAABB*>(pAABB)->GetMax();

    // 충돌 지점과 AABB 중심의 상대 위치 계산
    _float3 vTempHitPos;
    XMStoreFloat3(&vTempHitPos, vHitPos);
    _float3 vRelativePos = { vTempHitPos.x - vCenter.x, vTempHitPos.y - vCenter.y, vTempHitPos.z - vCenter.z };

    // 노말 벡터 초기화
    _float3 vNormal = { 0.0f, 0.0f, 0.0f };

    // 충돌 방향을 기준으로 가장 가까운 축 계산
    if (abs(vRelativePos.x) / vExtents.x > abs(vRelativePos.y) / vExtents.y && abs(vRelativePos.x) / vExtents.x > abs(vRelativePos.z) / vExtents.z)
    {
        // X축 방향
        vNormal = (vRelativePos.x > 0) ? _float3(1, 0, 0) : _float3(-1, 0, 0);
    }
    else if (abs(vRelativePos.y) / vExtents.y > abs(vRelativePos.z) / vExtents.z)
    {
        // Y축 방향
        vNormal = (vRelativePos.y > 0) ? _float3(0, 1, 0) : _float3(0, -1, 0);
    }
    else
    {
        // Z축 방향
        vNormal = (vRelativePos.z > 0) ? _float3(0, 0, 1) : _float3(0, 0, -1);
    }

    XMStoreFloat3(&hitRet.vHitPos, vHitPos);
    hitRet.vNormal = vNormal;

    // ActiveWallHitEP(m_HitRet);
}

void WallAABB::CalHitPosAndNormalWithType(_fvector vPlayerPos, _fvector vPlayertoBulletDir, PROJECTILE_TYPE eType)
{
    BoundingAABB* pAABB = static_cast<BoundingAABB*>(colliderCom->GetBoundingRaw());
    if (nullptr == pAABB)
        return;

    _float fDist = 0.f;
    _vector vHitPos = {};
    if (pAABB->GetBounding()->Intersects(vPlayerPos, vPlayertoBulletDir, fDist))
    {
        vHitPos = vPlayerPos + vPlayertoBulletDir * fDist;
        
        switch (eType)
        {
        case Client::PROJECTILE_TYPE::PJ_DEFAULT:
            break;
        case Client::PROJECTILE_TYPE::PJ_1004:
            break;
        case Client::PROJECTILE_TYPE::PJ_1503_DEFAULT:
            vHitPos = vPlayerPos + vPlayertoBulletDir * fDist * 0.9f;
            break;
        case Client::PROJECTILE_TYPE::PJ_1508_DEFAULT:
            vHitPos = vPlayerPos + vPlayertoBulletDir * fDist * 0.90f;
            break;
        case Client::PROJECTILE_TYPE::PJ_END:
            break;
        default:
            break;
        }

       
    }

    _float3 vCenter = const_cast<BoundingAABB*>(pAABB)->GetBounding()->Center;
    _float3 vExtents = const_cast<BoundingAABB*>(pAABB)->GetBounding()->Extents;
    _float3 vMin = const_cast<BoundingAABB*>(pAABB)->GetMin();
    _float3 vMax = const_cast<BoundingAABB*>(pAABB)->GetMax();

    // 충돌 지점과 AABB 중심의 상대 위치 계산
    _float3 vTempHitPos;
    XMStoreFloat3(&vTempHitPos, vHitPos);
    _float3 vRelativePos = { vTempHitPos.x - vCenter.x, vTempHitPos.y - vCenter.y, vTempHitPos.z - vCenter.z };

    // 노말 벡터 초기화
    _float3 vNormal = { 0.0f, 0.0f, 0.0f };

    // 충돌 방향을 기준으로 가장 가까운 축 계산
    if (abs(vRelativePos.x) / vExtents.x > abs(vRelativePos.y) / vExtents.y && abs(vRelativePos.x) / vExtents.x > abs(vRelativePos.z) / vExtents.z)
    {
        // X축 방향
        vNormal = (vRelativePos.x > 0) ? _float3(1, 0, 0) : _float3(-1, 0, 0);
    }
    else if (abs(vRelativePos.y) / vExtents.y > abs(vRelativePos.z) / vExtents.z)
    {
        // Y축 방향
        vNormal = (vRelativePos.y > 0) ? _float3(0, 1, 0) : _float3(0, -1, 0);
    }
    else
    {
        // Z축 방향
        vNormal = (vRelativePos.z > 0) ? _float3(0, 0, 1) : _float3(0, 0, -1);
    }

    XMStoreFloat3(&hitRet.vHitPos, vHitPos);
    hitRet.vNormal = vNormal;

    switch (eType)
    {
    case Client::PROJECTILE_TYPE::PJ_DEFAULT:
    {
        ActiveWallHitEP(eType, hitRet);
        if (bOnce)
        {
            bOnce = 0;
            gameInstance->PlaySoundEffect(TEXT("WallHit.ogg"), 1.f);
        }
    }
    break;
    case Client::PROJECTILE_TYPE::PJ_1004:
    {
        XMStoreFloat3(&hitRet.vHitPos, vHitPos);
        ActiveWallHitEP(eType, hitRet);
    }
    break;
    case Client::PROJECTILE_TYPE::PJ_1503_DEFAULT:
    {
        XMStoreFloat3(&hitRet.vHitPos, vHitPos);
        ActiveWallHitEP(eType, hitRet);
        if (bOnce)
        {
            bOnce = 0;
            gameInstance->PlaySoundEffect(TEXT("WallHit.ogg"), 1.f);
        }
    }
        break;
    case Client::PROJECTILE_TYPE::PJ_1508_DEFAULT:
    {
        XMStoreFloat3(&hitRet.vHitPos, vHitPos);
        ActiveWallHitEP(eType, hitRet);
        if (bOnce)
        {
            bOnce = 0;
            gameInstance->PlaySoundEffect(TEXT("WallHit.ogg"), 1.f);
        }
    }
        break;
    case Client::PROJECTILE_TYPE::PJ_END:
        break;
    default:
        break;
    }
}

void WallAABB::ActiveWallHitEP(PROJECTILE_TYPE eType, HIT_RESULT HitRet)
{
    switch (eType)
    {
    case Client::PROJECTILE_TYPE::PJ_DEFAULT:
    {
        ParticleManager::GetInstance()->ActiveParticle(ParticleManager::PARTICLE_TYPE::WALL_HIT, HitRet);
        EffectManager::GetInstance()->ActiveEffect(EffectManager::PROJECTILE_WALL_HIT, HitRet);
        EffectManager::GetInstance()->ActiveEffect(EffectManager::PROJECTILE_WALL_HIT_FRONT, HitRet);
        EffectManager::GetInstance()->ActiveEffect(EffectManager::PROJECTILE_WALL_HIT_SPOT, HitRet);
    }
        break;
    case Client::PROJECTILE_TYPE::PJ_1004:
    {
        EffectManager::GetInstance()->ActiveEffect(EffectManager::SPHERE_1004, HitRet);
        EffectManager::GetInstance()->ActiveEffect(EffectManager::HIT_1004, HitRet);
    }
        break;
    case Client::PROJECTILE_TYPE::PJ_1503_DEFAULT:
    {
        ParticleManager::GetInstance()->ActiveParticle(ParticleManager::PARTICLE_TYPE::WALL_HIT, HitRet);
        EffectManager::GetInstance()->ActiveEffect(EffectManager::BULLET_HIT03, HitRet);
        // CEffectManager::GetInstance()->ActiveEffect(CEffectManager::PROJECTILE_WALL_HIT, HitRet);
        EffectManager::GetInstance()->ActiveEffect(EffectManager::PROJECTILE_WALL_HIT_SPOT, HitRet);
    }
        break;
    case Client::PROJECTILE_TYPE::PJ_1508_DEFAULT:
    {
        ParticleManager::GetInstance()->ActiveParticle(ParticleManager::PARTICLE_TYPE::WALL_HIT, HitRet);
        EffectManager::GetInstance()->ActiveEffect(EffectManager::BULLET_HIT04, HitRet);
        // CEffectManager::GetInstance()->ActiveEffect(CEffectManager::PROJECTILE_WALL_HIT, HitRet);
        EffectManager::GetInstance()->ActiveEffect(EffectManager::PROJECTILE_WALL_HIT_SPOT, HitRet);
    }
        break;
    case Client::PROJECTILE_TYPE::PJ_END:
        break;
    default:
        break;
    }
}

HRESULT WallAABB::ReadyComponents(void* pArg)
{
    // Com_Collider
    {
        if (nullptr != pArg)
        {
            WALL_AABB_DESC* pDesc = static_cast<WALL_AABB_DESC*>(pArg);
            BoundingAABB::BOUND_AABB_DESC		ColliderDesc{};
            ColliderDesc.vCenter = pDesc->vCenter;
            ColliderDesc.vExtents = pDesc->vExtents;
            if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Collider_AABB"), TEXT("Com_Collider"), reinterpret_cast<Component**>(&colliderCom), &ColliderDesc)))
                return E_FAIL;
            colliderCom->SetComOwner(this);
        }
    }

    return S_OK;
}

WallAABB* WallAABB::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
    WallAABB* pInstance = new WallAABB(pDevice, pContext);

    if (FAILED(pInstance->InitializePrototype()))
    {
        SHOW_ERROR_MESSAGE("Failed to Created : CWallAABB");
        SafeRelease(pInstance);
    }

    return pInstance;
}

GameObject* WallAABB::Clone(void* pArg)
{
    WallAABB* pInstance = new WallAABB(*this);

    if (FAILED(pInstance->Initialize(pArg)))
    {
        SHOW_ERROR_MESSAGE("Failed to Cloned : CWallAABB");
        SafeRelease(pInstance);
    }

    return pInstance;
}

void WallAABB::Free()
{
    __super::Free();

    SafeRelease(colliderCom);
}
