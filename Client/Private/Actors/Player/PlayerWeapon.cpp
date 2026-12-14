#include "pch.h"
#include "BoundingOBB.h"
#include "PlayerWeapon.h"
#include "GameInstance.h"
#include "GlobalFuncs.h"

#include "Player.h"
#include "PlayerBody.h"
#include "Collider.h"



#include "EffectManager.h"

PlayerWeapon::PlayerWeapon(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    StateObjectWeapon(pDevice, pContext)
{

}

PlayerWeapon::PlayerWeapon(const PlayerWeapon& Prototype)
    :
    StateObjectWeapon(Prototype)
{

}

HRESULT PlayerWeapon::InitializePrototype()
{
    return S_OK;
}

HRESULT PlayerWeapon::Initialize(void* pArg)
{
    if (nullptr != pArg)
    {
        PLAYER_WEAPON_DESC* pDesc = static_cast<PLAYER_WEAPON_DESC*>(pArg);

        for (_uint i = 0; i < pDesc->iNumModels; ++i)
            socketMatrices.push_back((*pDesc->pSocketMatrices)[i]);

        player = dynamic_cast<Player*>(pDesc->pOwner);
        if (nullptr == player)
            return E_FAIL;
    }

    if (FAILED(__super::Initialize(pArg)))
        return E_FAIL;

    if (FAILED(ReadyComponents()))
        return E_FAIL;

    
    particlePlayerGunFire = dynamic_cast<ParticlePlayerGunFire*>(gameInstance->FindObjectInLayer(LEVEL_GLOBAL, LEVEL_GLOBAL, TEXT("Layer_Particles"), "PlayerGunFire"));
    if (nullptr == particlePlayerGunFire)
        return E_FAIL;

    return S_OK;
}

void PlayerWeapon::PriorityUpdate(_float fTimeDelta)
{
}

void PlayerWeapon::Update(_float fTimeDelta)
{
    _uint       iCurModelIdx = player->GetCurrentModelIndex();
    _matrix     SocketMatrix = XMMatrixIdentity();

    _float      fOffSetX = 0.f;
    _float      fOffSetY = 0.f;
    _float      fOffSetZ = 0.f;

    if ((_uint)PLAYER_MODEL_INDEX::RIGHT_1201 == iCurModelIdx)
    {
        SocketMatrix = XMLoadFloat4x4(socketMatrices[iCurModelIdx]);
        fOffSetX = 0.1f;
        fOffSetZ = -0.7f;
    }
    else if ((_uint)PLAYER_MODEL_INDEX::RIGHT_1004 == iCurModelIdx)
    {
        SocketMatrix = XMLoadFloat4x4(socketMatrices[iCurModelIdx]);
        fOffSetZ = -1.f;
    }
    else if ((_uint)PLAYER_MODEL_INDEX::RIGHT_1503 == iCurModelIdx)
    {
        SocketMatrix = XMLoadFloat4x4(socketMatrices[iCurModelIdx]);
        fOffSetZ = -1.f;
    }
    else if ((_uint)PLAYER_MODEL_INDEX::RIGHT_1508 == iCurModelIdx)
    {
        SocketMatrix = XMLoadFloat4x4(socketMatrices[iCurModelIdx]);
        fOffSetZ = -1.f;
    }

    for (_int i = 0; i < 3; ++i)
        SocketMatrix.r[i] = XMVector3Normalize(SocketMatrix.r[i]);

    transformCom->Scaling(0.2f, 0.2f, 0.2f);
    transformCom->SetTransformState(Transform::STATE_POS, XMVectorSet(fOffSetX, fOffSetY, fOffSetZ, 1.f));
    XMStoreFloat4x4(&worldMatrix, transformCom->GetWorldMatrix() * SocketMatrix * XMLoadFloat4x4(parentMatrix));

    if (activate)
    {
        activate = false;
        particlePlayerGunFire->ResetParticles();
        particlePlayerGunFire->Activate();
    }

    if (particlePlayerGunFire->IsActivate())
        particlePlayerGunFire->UpdateParticleWorldMatrix(XMLoadFloat4x4(&worldMatrix));

    colliderCom->Update(XMLoadFloat4x4(&worldMatrix));
}

void PlayerWeapon::LateUpdate(_float fTimeDelta)
{
    // m_pGameInst->AddRenderObject(CRenderer::RG_NONLIGHT, this);

#ifdef _DEBUG
    // m_pGameInst->AddDebugComponent(m_pColliderCom);
#endif 
}

HRESULT PlayerWeapon::Render()
{
#ifdef _DEBUG
    colliderCom->Render();
#endif

    return S_OK;
}

void PlayerWeapon::ActivateGunMuzzleEffect(_uint iPlayerModelIdx)
{
    // m_pParticlePlayerGunFire->SetGunFireCount(iGunFireCount);
    //m_pParticlePlayerGunFire->ResetParticles();
    //m_bActivate = true;

    HIT_RESULT Hit = {};
    _vector vWorldPos = GetSocketWorldMatrix().r[3];
    // _vector vWorldPos = m_pTransformCom->GetTransformState(CTransform::STATE_POS);
    _vector vLook = {}, vUp = {};
    if (owner)
    {
        Transform* pTC = static_cast<Transform*>(owner->GetComponent(TEXT("Com_Transform")));
        vLook = XMVector3Normalize(pTC->GetTransformState(Transform::STATE_LOOK));
        vUp = XMVector3Normalize(pTC->GetTransformState(Transform::STATE_UP));
    }

    XMStoreFloat3(&Hit.vHitPos, vWorldPos);
    XMStoreFloat3(&Hit.vNormal, vLook);

    vWorldPos += vLook * 0.5f;

    if (1 == iPlayerModelIdx)
        vWorldPos += vUp * 0.2f;
    else if (2 == iPlayerModelIdx)
        vWorldPos += vUp * 0.2f;
    else if (3 == iPlayerModelIdx)
        vWorldPos += vUp * 0.2f;

    XMStoreFloat3(&Hit.vHitPos, vWorldPos);

    if (0 == iPlayerModelIdx)
        EffectManager::GetInstance()->ActiveEffect(EffectManager::PLAYER01_MUZZLE, Hit);
    else if (1 == iPlayerModelIdx)
        EffectManager::GetInstance()->ActiveEffect(EffectManager::PLAYER02_MUZZLE, Hit);
    else if (2 == iPlayerModelIdx)
        EffectManager::GetInstance()->ActiveEffect(EffectManager::PLAYER03_MUZZLE, Hit);
    else if (3 == iPlayerModelIdx)
        EffectManager::GetInstance()->ActiveEffect(EffectManager::PLAYER04_MUZZLE, Hit);
}

void PlayerWeapon::Fire()
{
    projectiles.clear();
    bulletEffectInfos.clear();
    bulletTrailEffectInfos.clear();

    _uint       iCurModelIdx = player->GetCurrentModelIndex();
    CreateBullet(iCurModelIdx);
    ActiveEffectAndParticle(iCurModelIdx);
}

_vector PlayerWeapon::CalWorldEndPos()
{
    // 뷰, 투영(원근) 행렬을 얻어온다.
    _matrix     viewMatrix = gameInstance->GetTransformMatrix(CameraMatrices::DTS::D3DTS_VIEW);
    _matrix     projMatrix = gameInstance->GetTransformMatrix(CameraMatrices::DTS::D3DTS_PROJ);

    // 화면 정 가운데의 스크린 좌표를 NDC로 변환 한다.
    _float fNdcX = G_CalNDCX(g_iWinSizeX / 2.f, g_iWinSizeX);
    _float fNdcY = G_CalNDCY(g_iWinSizeY / 2.f, g_iWinSizeY);

    // 뷰, 투영 역행렬 계산
    _matrix     invV = XMMatrixInverse(nullptr, viewMatrix);
    _matrix     invP = XMMatrixInverse(nullptr, projMatrix);
    _matrix     invVP = invP * invV;

    // NDC를 월드 공간으로 변환
    // NDC상에서 가장 먼 곳의 좌표를 잡아준다.
    _vector     vFarPoint = XMVectorSet(fNdcX, fNdcY, 1.f, 1.f);

    // 이 두 점을 빼면 Ray가 나온다.
    return XMVector3TransformCoord(vFarPoint, invVP);
}

_vector PlayerWeapon::CalWorldEndPos(_float fSX, _float fSY)
{
    _matrix     viewMatrix = gameInstance->GetTransformMatrix(CameraMatrices::DTS::D3DTS_VIEW);
    _matrix     projMatrix = gameInstance->GetTransformMatrix(CameraMatrices::DTS::D3DTS_PROJ);

    _float      fNdcX = G_CalNDCX(fSX, g_iWinSizeX); // 스크린 -> NDC 변환
    _float      fNdcY = G_CalNDCY(fSY, g_iWinSizeY);

    _matrix     invV = XMMatrixInverse(nullptr, viewMatrix);
    _matrix     invP = XMMatrixInverse(nullptr, projMatrix);
    _matrix     invVP = invP * invV;

    _vector     vFarPoint = XMVectorSet(fNdcX, fNdcY, 1.f, 1.f);
    return      XMVector3TransformCoord(vFarPoint, invVP);
}

void PlayerWeapon::ActiveEffectAndParticle(_uint iModelIdx)
{
    if ((_uint)PLAYER_MODEL_INDEX::RIGHT_1201 == iModelIdx)
    {
        _vector     vWorldFar = CalWorldEndPos();
        _vector     vSrcPos = transformCom->GetTransformState(Transform::STATE_POS);
        _vector     vBulletDir = XMVector3Normalize(vWorldFar - vSrcPos);

        for (_int i = 0; i < projectiles.size(); ++i)
        {
            /*HIT_RESULT Hit = {};
            XMStoreFloat3(&Hit.vNormal, vBulletDir);

            _vector vecPos = XMVectorSet(m_WorldMatrix.m[3][0], m_WorldMatrix.m[3][1], m_WorldMatrix.m[3][2], 1.f);
            XMStoreFloat3(&Hit.vHitPos, vecPos);
            CEffectManager::GetInstance()->ActiveEffect(CEffectManager::BULLET, Hit, m_Projectiles[i]);

            vecPos = vecPos + vBulletDir * 2.f;
            XMStoreFloat3(&Hit.vHitPos, vecPos);
            CEffectManager::GetInstance()->ActiveEffect(CEffectManager::BULLET_TRAIL, Hit, m_Projectiles[i]);*/

            EffectManager::GetInstance()->ActiveEffect(EffectManager::PLAYER01_TRAIL, HIT_RESULT{}, projectiles[i]);
        }
    }
    else if ((_uint)PLAYER_MODEL_INDEX::RIGHT_1004 == iModelIdx)
    {
        for (_int i = 0; i < projectiles.size(); ++i)
        {
            // CEffectManager::GetInstance()->ActiveEffect(CEffectManager::BULLET, m_BulletEffectInfos[i], m_Projectiles[i]);
            // CEffectManager::GetInstance()->ActiveEffect(CEffectManager::BULLET_TRAIL, m_BulletTrailEffectInfos[i], m_Projectiles[i]);
            EffectManager::GetInstance()->ActiveEffect(EffectManager::PLAYER02_TRAIL, HIT_RESULT{}, projectiles[i]);
        }
    }
    else if ((_uint)PLAYER_MODEL_INDEX::RIGHT_1503 == iModelIdx)
    {
        for (_int i = 0; i < projectiles.size(); ++i)
        {
            // CEffectManager::GetInstance()->ActiveEffect(CEffectManager::BULLET, m_BulletEffectInfos[i], m_Projectiles[i]);
            // CEffectManager::GetInstance()->ActiveEffect(CEffectManager::BULLET_TRAIL, m_BulletTrailEffectInfos[i], m_Projectiles[i]);

            EffectManager::GetInstance()->ActiveEffect(EffectManager::PLAYER03_TRAIL, HIT_RESULT{}, projectiles[i]);
        }
    }
    else if ((_uint)PLAYER_MODEL_INDEX::RIGHT_1508 == iModelIdx)
    {
        for (_int i = 0; i < projectiles.size(); ++i)
        {
            // CEffectManager::GetInstance()->ActiveEffect(CEffectManager::BULLET, m_BulletEffectInfos[i], m_Projectiles[i]);
            // CEffectManager::GetInstance()->ActiveEffect(CEffectManager::BULLET_TRAIL, m_BulletTrailEffectInfos[i], m_Projectiles[i]);

            EffectManager::GetInstance()->ActiveEffect(EffectManager::PLAYER04_TRAIL, HIT_RESULT{}, projectiles[i]);
        }
    }
}

void PlayerWeapon::CreateBullet(_uint iModelIdx)
{
    _vector     vWorldFar = CalWorldEndPos();
    _vector     vSrcPos = transformCom->GetTransformState(Transform::STATE_POS);
    _vector     vBulletDir = XMVector3Normalize(vWorldFar - vSrcPos);
    _float      fCX = (_float)(g_iWinSizeX / 2.f), g_iWinSizeX;
    _float      fCY = (_float)(g_iWinSizeY / 2.f), g_iWinSizeY;

    Projectile::PROJECTILE_DESC Desc = {};
    Desc.bUseSpawnPos = true;


     _vector vecPos = XMVectorSet(worldMatrix.m[3][0], worldMatrix.m[3][1], worldMatrix.m[3][2], worldMatrix.m[3][3]);
     // XMStoreFloat3(&Desc.vSpawnPos, vecPos);

    _vector vPlayerLook = XMVector3Normalize(static_cast<Transform*>(owner->GetComponent(TEXT("Com_Transform")))->GetTransformState(Transform::STATE_LOOK));
    vecPos -= vPlayerLook * 0.8f;
    XMStoreFloat3(&Desc.vSpawnPos, vecPos);

    Desc.strObjectTag = "PlayerBullet";
    XMStoreFloat3(&Desc.vDir, vBulletDir);
    Desc.fRotSpeedPerSec = 0.f;
    Desc.iLevelIndex = levelIndex;

    _vector vUp = {};
    if (owner)
    {
        Transform* pCom = static_cast<Transform*>(owner->GetComponent(TEXT("Com_Transform")));
        vUp = XMVector3Normalize(pCom->GetTransformState(Transform::STATE_UP));
    }


    if ((_uint)PLAYER_MODEL_INDEX::RIGHT_1201 == iModelIdx)
    {
        Desc.fSpeedPerSec = 50.f;
        Desc.ePJType = PROJECTILE_TYPE::PJ_DEFAULT;
        SpawnBullet(Desc);
    }
    else if ((_uint)PLAYER_MODEL_INDEX::RIGHT_1004 == iModelIdx)
    {
        Desc.fSpeedPerSec = 50.f;
        Desc.ePJType = PROJECTILE_TYPE::PJ_1004;

        static _float fOffSet = 60.f;

        XMStoreFloat3(&Desc.vSpawnPos, vecPos + vUp * 0.2f);

        for (_int i = 0; i < 4; ++i)
        {
            _float fRX = gameInstance->ComputeRandom(-fOffSet, fOffSet);
            _float fRY = gameInstance->ComputeRandom(-fOffSet, fOffSet);

            _float fSX = fCX + fRX;
            _float fSY = fCY + fRY;
            _vector vDstPos = CalWorldEndPos(fSX, fSY);
            _vector vTempDir = XMVector3Normalize(vDstPos - vSrcPos);

            XMStoreFloat3(&Desc.vDir, vTempDir);

            SpawnBullet(Desc);

            // BulletInfo
            HIT_RESULT Hit = {};
            _vector vecPos = XMVectorSet(worldMatrix.m[3][0], worldMatrix.m[3][1], worldMatrix.m[3][2], 1.f);
            XMStoreFloat3(&Hit.vHitPos, vecPos);
            XMStoreFloat3(&Hit.vNormal, vTempDir);
            bulletEffectInfos.push_back(Hit);

            // BulletTrailInfo
            vecPos = vecPos + vTempDir * 2.f;
            XMStoreFloat3(&Hit.vHitPos, vecPos);
            bulletTrailEffectInfos.push_back(Hit);
        }
    }
    else if ((_uint)PLAYER_MODEL_INDEX::RIGHT_1503 == iModelIdx)
    {
        Desc.fSpeedPerSec = 50.f;
        Desc.ePJType = PROJECTILE_TYPE::PJ_1503_DEFAULT;


        XMStoreFloat3(&Desc.vSpawnPos, vecPos + vUp * 0.2f);

        SpawnBullet(Desc);

        // BulletInfo
        HIT_RESULT Hit = {};
        _vector vecPos = XMVectorSet(worldMatrix.m[3][0], worldMatrix.m[3][1], worldMatrix.m[3][2], 1.f);
        XMStoreFloat3(&Hit.vHitPos, vecPos);
        XMStoreFloat3(&Hit.vNormal, vBulletDir);
        bulletEffectInfos.push_back(Hit);

        // BulletTrailInfo
        vecPos = vecPos + vBulletDir * 2.f;
        XMStoreFloat3(&Hit.vHitPos, vecPos);
        bulletTrailEffectInfos.push_back(Hit);
    }
    else if ((_uint)PLAYER_MODEL_INDEX::RIGHT_1508 == iModelIdx)
    {
        Desc.fSpeedPerSec = 50.f;

        Desc.ePJType = PROJECTILE_TYPE::PJ_1508_DEFAULT;

        _vector vDstPos = {};
        for (_int i = 0; i < 3; ++i)
        {
            _float fRX = 0.f;
            _float fRY = 0.f;
            if (!i)
            {
                fRX = 0.f;
                fRY = 0.f;
            }
            else
            {
                fRX = gameInstance->ComputeRandom(-15.f, 15.f);
                fRY = gameInstance->ComputeRandom(-15.f, 15.f);
            }

            vDstPos = CalWorldEndPos(fCX + fRX, fCY + fRY);
            _vector vTempDir = XMVector3Normalize(vDstPos - vSrcPos);
            XMStoreFloat3(&Desc.vDir, vTempDir);

            XMStoreFloat3(&Desc.vSpawnPos, vecPos + vUp * 0.2f);

            SpawnBullet(Desc);

            // BulletInfo
            HIT_RESULT Hit = {};
            _vector vecPos = XMVectorSet(worldMatrix.m[3][0], worldMatrix.m[3][1], worldMatrix.m[3][2], 1.f);
            XMStoreFloat3(&Hit.vHitPos, vecPos);
            XMStoreFloat3(&Hit.vNormal, vTempDir);
            bulletEffectInfos.push_back(Hit);

            // BulletTrailInfo
            vecPos = vecPos + vTempDir * 2.f;
            XMStoreFloat3(&Hit.vHitPos, vecPos);
            bulletTrailEffectInfos.push_back(Hit);
        }
    }
}

void PlayerWeapon::SpawnBullet(Projectile::PROJECTILE_DESC Desc)
{
    if (E_FAIL == gameInstance->SpawnObject(LEVEL_GLOBAL, TEXT("Prototype_GameObject_PlayerBullet"), levelIndex, TEXT("Layer_PlayerBullet"), &Desc)) 
        return;

    PlayerBullet* pBullet = static_cast<PlayerBullet*>(gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, levelIndex, TEXT("Layer_PlayerBullet")));

    if (pBullet)
    {
        pBullet->Fire();
        Collider* pCol = static_cast<Collider*>(pBullet->GetComponent(TEXT("Com_Collider")));
        pCol->SetCollisionOwner(pBullet);
        projectiles.push_back(pBullet);
    }
    else
        SHOW_ERROR_MESSAGE("CPlayerWeapon::SpawnBullet Error!!!");
}

HRESULT PlayerWeapon::ReadyComponents()
{
    /* Com_Collider */
    BoundingOBB::BOUND_OBB_DESC		ColliderDesc{};

    ColliderDesc.vExtents = _float3(0.5f, 0.5f, 0.5f);
    ColliderDesc.vCenter = _float3(0.f, 0.f, 0.f);
    ColliderDesc.vRotation = _float3(XMConvertToRadians(0.f), XMConvertToRadians(0.f), XMConvertToRadians(0.f));

    if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Collider_OBB"), TEXT("Com_Collider"), reinterpret_cast<Component**>(&colliderCom), &ColliderDesc)))
        return E_FAIL;

    return S_OK;
}

HRESULT PlayerWeapon::BindShaderResources()
{
    return S_OK;
}

shared_ptr<PlayerWeapon> PlayerWeapon::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
    auto pInstance = make_shared<PlayerWeapon>(pDevice, pContext);

    if (FAILED(pInstance->InitializePrototype()))
    {
        SHOW_ERROR_MESSAGE("Failed to Created : CPlayerWeapon");
        return nullptr;
    }

    return pInstance;
}

shared_ptr<GameObject> PlayerWeapon::Clone(void* pArg)
{
    auto pInstance = make_shared<PlayerWeapon>(*this);

    if (FAILED(pInstance->Initialize(pArg)))
    {
        SHOW_ERROR_MESSAGE("Failed to Cloned : CPlayerWeapon");
        return nullptr;
    }

    return pInstance;
}

PlayerWeapon::~PlayerWeapon() = default;
