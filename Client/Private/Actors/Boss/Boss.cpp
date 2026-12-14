#include "pch.h"
#include "GameControls.h"
#include "BoundingAABB.h"
#include "Boss.h"
#include "GameInstance.h"
#include "Collider.h"
#include "Navigation.h"
#include "BossBody.h"
#include "MonsterWeapon01.h"
#include "BossRock.h"
#include "BossWeapon.h"
#include "EffectManager.h"
#include "ParticleManager.h"
#include "Layer.h"
#include "Trigger.h"
#include "Spawner.h"
#include "SpawnTrigger.h"
#include "UITex.h"
#include "MonsterManager.h"

Boss::Boss(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    MonsterBase(pDevice, pContext)
{

}

Boss::Boss(const Boss& Prototype)
    :
    MonsterBase(Prototype)
{

}

HRESULT Boss::InitializePrototype()
{
    return S_OK;
}

HRESULT Boss::Initialize(void* pArg)
{
    MonsterBase::MONSTER_DESC Desc = {};
    Desc.iNumPartObjects = MonsterBase::PART_END;
    Desc.fSpeedPerSec = 3.f;
    Desc.fRotSpeedPerSec = XMConvertToRadians(180.f);
    Desc.strObjectTag = "Boss";
    Desc.bUseSpawnPos = true;


    // CLevel_Boss::ReadyLayerBoss 함수에서 체력을 설정한다.
    Desc.iHP = 2000;

    // 점프후 바닥 양손으로 찍기, 돌덩이 던지기, 한손으로 바닥 내려찍기, 몬스터 소환
    _float vAttackRanges[4] = { 25.f, 35.f, 7.f, 60.f};
    Desc.pAttackRanges = vAttackRanges;

    _float vAttackCoolTimes[4] = { 15.f, 10.f, 5.f, 25.f };
    Desc.pAttackCoolTimes = vAttackCoolTimes;
    Desc.iNumAttackRanges = 4; 

    // Test 241210
    {
        /*_float vAttackRanges[4] = { 25.f, 1.f, 6.f, 30.f };
        Desc.pAttackRanges = vAttackRanges;

        _float vAttackCoolTimes[4] = { 100.f, 100.f, 100.f, 6.f};
        Desc.pAttackCoolTimes = vAttackCoolTimes;
        Desc.iNumAttackRanges = 4;*/
    }

    Desc.iLevelIndex = LEVEL_BOSS;

    // TODO -> 여기서 파일에서 읽어와서 값을 써야한다.
    _vector vSpawnPos{ 0.f, 0.f, 50.f, 1.f };
    XMStoreFloat3(&Desc.vSpawnPos, vSpawnPos);

    SetForceState(MONSTER_STATE::MS_DEACTIVE);
    prevState = MONSTER_STATE::MS_DEACTIVE;

    if (FAILED(__super::Initialize(&Desc)))
        return E_FAIL;

    SetNavMeshIdx(StateObjectContainer::NAVMESH_IDX::S_BOSS);

    if (FAILED(ReadyComponents()))
        return E_FAIL;

    if (FAILED(ReadyPartObjects()))
        return E_FAIL;

    if (FAILED(ReadyBossRock()))
        return E_FAIL;

    if (FAILED(ReadyMeteors()))
        return E_FAIL;

    transformCom->Rotation(transformCom->GetTransformState(Transform::STATE_UP), XMConvertToDegrees(180.f));
    SetActive(true);

    return S_OK;
}

void Boss::PriorityUpdate(_float fTimeDelta)
{
    if (Client::freezeMonsters) return;
    __super::PriorityUpdate(fTimeDelta);
}

void Boss::Update(_float fTimeDelta)
{
#ifdef _DEBUG
    if (chargeTest.active)
    {
        // Update the hand socket before placing the two emitters. Skip combat and ThrowRock.
        const bool begin = chargeTest.restart || chargeTest.nextCycle;
        ContainerObject::Update(fTimeDelta);
        if (begin || chargeTest.stop)
        {
            ParticleManager::GetInstance()->DeActivateParticle(ParticleManager::BOSS_ROCK);
            ParticleManager::GetInstance()->DeActivateParticle(ParticleManager::BOSS_ROCK_DUST);
            if (chargeTest.stop)
            {
                bossRock->StopPreview();
                gameInstance->DisablePointLight("BossRock");
                chargeTest = {};
                return;
            }
            chargeTest.restart = false;
            ++chargeTest.cycles;
            ResetBossRockScale();
            bossRock->Active();
            ActiveParticle(BOSS_PARTICLE_TYPE::PARITICLE_ROCK);
            ActiveParticle(BOSS_PARTICLE_TYPE::PARITICLE_ROCK_DUST);
            gameInstance->EnablePointLight("BossRock");
        }
        UpdateBossRockWorldMatrix(fTimeDelta);
        return;
    }
#endif
    if (Client::freezeMonsters) return;
    if (!CheckDead())
        updateState = UpdateBossAction(fTimeDelta);
    else
        updateState = true;

    __super::Update(fTimeDelta);

    colliderCom->Update(transformCom->GetWorldMatrix());

    // ActivePazeTwo(fTimeDelta);
}

void Boss::LateUpdate(_float fTimeDelta)
{
    __super::LateUpdate(fTimeDelta);

    gameInstance->AddRenderObject(Renderer::RG_NONLIGHT, this);

#ifdef _DEBUG
    // m_pGameInst->AddDebugComponent(m_pColliderCom);
#endif
}

HRESULT Boss::Render()
{
    // m_pColliderCom->Render();
    return S_OK;
}

_bool Boss::UpdateBossState(_float fTimeDelta)
{
    if (CheckActive())
        return true;

    // ActiveAnimation이 끝나지 않았다면 애니매이션을 변경 못하도록 막는다.
    if (false == endActiveAnim)
        return false;
    
    if (CheckUpdateStateTime(fTimeDelta))
    {
        if (false == findPlayer)
            findPlayer = SearchPlayer();
        else
        {
            // 플레이어 찾았으면 상태를 변경한다는 의미에서 true 반환한다.
            if (MONSTER_STATE::MS_IDLE & state)
            {
                SetForceState(MONSTER_STATE::MS_CHASE);

                return true;
            }
            else if (MONSTER_STATE::MS_CHASE & state)
            {
                if (IsTargetInLookRange() && (MONSTER_STATE::MS_ATTACK ^ state))
                {
                    if (IsTargetInAttackRange())
                    {
                        RememberPrevState();
                        SubState(state);
                        SetForceState(MONSTER_STATE::MS_ATTACK);

                        if (ATTACK02 == GetAttackAnimIndex())
                            StartRock();
                        else if (ATTACK03 == GetAttackAnimIndex())
                            StartOneHandAttkack();

                        return true;
                    }
                    // 공격 가능 한 상태이지만 전부다 쿨 타임일 때
                    else
                    {
                        // TODO
                    }
                }
            }
        }
    }

    return false;
}

void Boss::UpdateBossRockWorldMatrix(_float fTimeDelta)
{
    _matrix BossHandMatrix = static_cast<BossWeapon*>(partObjects[PART_WEAPON].get())->GetBossHandWorldMatrix();
    _float4 vRight, vUp, vLook, vHandPos;
    XMStoreFloat4(&vRight, BossHandMatrix.r[0]);
    XMStoreFloat4(&vUp, BossHandMatrix.r[1]);
    XMStoreFloat4(&vLook, BossHandMatrix.r[2]);
    XMStoreFloat4(&vHandPos, BossHandMatrix.r[3]);

    // 소켓에 해당하는 Hand의 월드 행렬을 가져온다.
    Transform* pBossRockTransform = static_cast<Transform*>(bossRock->GetComponent(TEXT("Com_Transform")));
    pBossRockTransform->SetTransformState(Transform::STATE_RIGHT, XMLoadFloat4(&vRight));
    pBossRockTransform->SetTransformState(Transform::STATE_UP, XMLoadFloat4(&vUp));
    pBossRockTransform->SetTransformState(Transform::STATE_LOOK, XMLoadFloat4(&vLook));
    pBossRockTransform->SetTransformState(Transform::STATE_POS, XMLoadFloat4(&vHandPos));

    accCurScalingTime += fTimeDelta;

    // 1.7초보다 작을 때 까지만 scale을 증가시킨다.
    if (maxScalingTime > accCurScalingTime)
    {
        accScaling += scalingSP * fTimeDelta;
        pBossRockTransform->Scaling(accScaling, accScaling, accScaling);

        _vector vPos = XMLoadFloat4(&vHandPos);
        _vector vHandUp = XMLoadFloat4(&vUp);
        
        // 파티클의 위치를 업데이트 한다.
        ParticleManager::GetInstance()->UpdateParticlePos(ParticleManager::BOSS_ROCK, vPos);          
        ParticleManager::GetInstance()->UpdateParticlePos(ParticleManager::BOSS_ROCK_DUST, vPos);
    }
}

void Boss::ResetBossRockScale()
{
    accScaling = 0.f;
    accCurScalingTime = 0.f;

    _matrix BossHandMatrix = static_cast<BossWeapon*>(partObjects[PART_WEAPON].get())->GetBossHandWorldMatrix();
    _float4 vRight, vUp, vLook, vHandPos;
    XMStoreFloat4(&vRight, BossHandMatrix.r[0]);
    XMStoreFloat4(&vUp, BossHandMatrix.r[1]);
    XMStoreFloat4(&vLook, BossHandMatrix.r[2]);
    XMStoreFloat4(&vHandPos, BossHandMatrix.r[3]);

    Transform* pBossRockTC = static_cast<Transform*>(bossRock->GetComponent(TEXT("Com_Transform")));

    pBossRockTC->SetTransformState(Transform::STATE_RIGHT, XMLoadFloat4(&vRight));
    pBossRockTC->SetTransformState(Transform::STATE_UP, XMLoadFloat4(&vUp));
    pBossRockTC->SetTransformState(Transform::STATE_LOOK, XMLoadFloat4(&vLook));
    pBossRockTC->SetTransformState(Transform::STATE_POS, XMLoadFloat4(&vHandPos));
}

_bool Boss::UpdateBossAction(_float fTimeDelta)
{
    _bool bUpdate = UpdateBossState(fTimeDelta);

    if (MONSTER_STATE::MS_ACTIVE & state)
    {
        // ACTIVE알람이 울려서 이제 종료를 할 차례이다.
        if (false == strcmp(currentAlertPointName.c_str(), "ACTIVE"))
        {
            currentAlertPointName = "NONE";
            EndActiveAnim();
            SetForceState(MonsterBase::MONSTER_STATE::MS_IDLE);
            gameInstance->SetPlayerUIVisible(true);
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
        else if (MONSTER_STATE::MS_ATTACK & state)
        {
            CheckBossAttackAnimAlert(fTimeDelta);
        }

        CheckBossAttackAnimIndex(fTimeDelta);
    }

    _vector vPos = navigationComs[GetNavMeshIdx()]->SetUpHeightOnNavigation(transformCom->GetTransformState(Transform::STATE_POS));
    transformCom->SetTransformState(Transform::STATE_POS, vPos);

    return bUpdate;
}

void Boss::StartRock()
{
    ResetBossRockScale();
    bossRock->Active();
    ActiveParticle(BOSS_PARTICLE_TYPE::PARITICLE_ROCK);
    ActiveParticle(BOSS_PARTICLE_TYPE::PARITICLE_ROCK_DUST);
    gameInstance->EnablePointLight("BossRock");
    FindAlertPos();
}

void Boss::EndRock()
{

}

void Boss::ThrowRock()
{
    bossRock->Fire();

    CalThorwDir();

    // 파티클 비활성화
    ParticleManager::GetInstance()->DeActivateParticle(ParticleManager::BOSS_ROCK);
    ParticleManager::GetInstance()->DeActivateParticle(ParticleManager::BOSS_ROCK_DUST);
}

void Boss::FindAlertPos()
{
    _vector vDst = GetTargetPos(targetPlayer);
    vDst.m128_f32[1] = 0.25f;
    
    HIT_RESULT Hit = {};
    XMStoreFloat3(&Hit.vHitPos, vDst);

    alertPos = vDst;
    EffectManager::GetInstance()->ActiveEffect(EffectManager::BOSS_ROCK_ALERT, Hit);
    EffectManager::GetInstance()->ActiveEffect(EffectManager::BOSS_ROCK_ALERT_FINAL, Hit);
}

void Boss::FindAlertPosOneHand()
{
    _vector vPos = transformCom->GetTransformState(Transform::STATE_POS);
    _vector vLook = transformCom->GetTransformState(Transform::STATE_LOOK);
    vPos += vLook * 5.f;
    
    HIT_RESULT Hit = {};
    XMStoreFloat3(&Hit.vHitPos, vPos);

    alertPos = vPos;

    EffectManager::GetInstance()->ActiveEffect(EffectManager::BOSS_ROCK_ALERT, Hit);
    EffectManager::GetInstance()->ActiveEffect(EffectManager::BOSS_ROCK_ALERT_FINAL, Hit);
}

void Boss::StartSpawnMonsters()
{
    ActiveSpawnTriggers();
}

_bool Boss::CheckDead()
{
    if (hp <= 0.f && dead)
    {
        if (!deathStarted)
        {
            deathStarted = true;
            SetForceState(MONSTER_STATE::MS_BOSS_DEAD);

            MonsterManager::GetInstance()->RemoveAllMonsters();

            /*CUITex* pUI = static_cast<CUITex*>(m_pGameInst->GetEleUI("UITexVictory"));
            if (pUI)
            {
                if (pUI->GetStartScaling())
                    return true;


                CUITex::UI_TEX_SCALE_DESC Desc;
                Desc.fScalingMaxSizeX = 800.f;
                Desc.fScalingMaxSizeY = 600.f;
                Desc.fScalingMinSizeX = 0.f;
                Desc.fScalingMinSizeY = 0.f;

                Desc.bHold = true;
                Desc.fHoldTime = 2.f;

                pUI->SetScalingDesc(Desc);
                pUI->StartScaling();
            }*/

            return true;
        }
    }
    return false;
}

void Boss::CalThorwDir()
{
    _vector vSrc = static_cast<Transform*>(bossRock->GetComponent(TEXT("Com_Transform")))->GetTransformState(Transform::STATE_POS);
    vSrc.m128_f32[1] -= 1.5f;
    _vector vDir = alertPos - vSrc;
    bossRock->SetDir(XMVector3Normalize(vDir));
}

void Boss::StartJump()
{
    _vector vSrc = transformCom->GetTransformState(Transform::STATE_POS);
    _vector vDst = GetTargetPos(targetPlayer);
    jumpEndPosDir = XMVector3Normalize(vDst - vSrc);
    jumpMoveStart = true;
    FindAlertPos();

    _float fDist = XMVectorGetX(XMVector4Length(alertPos - vSrc));

    // 플레이어까지의 거리에 따른 속도를 구한다.
    _float fSP = fDist / maxAttack01MoveTime;
    attackMoveSP = fSP;
}

void Boss::Jumping(_float fTimeDelta)
{
    
}

void Boss::StartSmash()
{
    ActiveParticle(BOSS_PARTICLE_TYPE::PARTICLE_SMASH);
    ActiveParticle(BOSS_PARTICLE_TYPE::PARTICLE_SMASH_DUST);

    EndSmash();
}

void Boss::EndSmash()
{
    // CEffectManager::GetInstance()->DeActiveEffect(CEffectManager::BOSS_ROCK_ALERT);
    // CEffectManager::GetInstance()->DeActiveEffect(CEffectManager::BOSS_ROCK_ALERT_FINAL);
}

void Boss::StartOneHandAttkack()
{
    FindAlertPosOneHand();
}

void Boss::OnHandAttackAlert()
{
    ActiveParticle(BOSS_PARTICLE_TYPE::PARTICLE_SMASH_DUST);
    ActiveParticle(BOSS_PARTICLE_TYPE::PARTICLE_SMASH);
    // CParticleManager::GetInstance()->ActivateParticle(CParticleManager::BOSS_SMASH);

}

_bool Boss::IsTargetInAttackRange()
{
    _float fDistance = GetDistanceFromMonsterToTarget(targetPlayer);
    _float fMin = 99999.f;

    for (_int i = 0; i < numAttackRanges; ++i)
    {
        // if (fDistance <= m_AttackRanges[i])

        // 쿨 타임이 아닌것들 중에서 가장 가까운 공격 Range를 가지는 공격을 찾는다.
        if (false == IsAttackAnimIndexInCoolTime(i))
        {
            if (fMin > fabs(fDistance - attackRanges[i]))
            {
                fMin = fabs(fDistance - attackRanges[i]);
                attackAnimIndex = i;
            }
        }
        // true라면 현재 쿨탐임 중이기 때문에 continue로 다른 공격 인덱스를 찾는다.
        else continue;
    }

    if (99999.f != fMin)
        return true;
    // 전부다 쿨 타임중이라면 false를 반환하여 공격 상태가 못 되도록 해준다. || 찾은게 없다면
    return false;
}

void Boss::CheckBossAttackAnimIndex(_float fTimeDelta)
{
    if (MONSTER_STATE::MS_ATTACK & state)
    {
        if (ATTACK01 == GetAttackAnimIndex())
        {
            if (jumpMoveStart)
            {
                accAttack01 += fTimeDelta;
                if (maxAttack01MoveTime > accAttack01)
                {
                    _vector vPos = transformCom->GetTransformState(Transform::STATE_POS);
                    vPos = vPos + jumpEndPosDir * fTimeDelta * attackMoveSP;
                    transformCom->SetTransformState(Transform::STATE_POS, vPos);
                }
                else
                {
                    accAttack01 = 0.f;
                    jumpMoveStart = false;
                }
            }
        }
        else if (ATTACK02 == GetAttackAnimIndex())
        {
            if (false == bossRock->IsFire())
                UpdateBossRockWorldMatrix(fTimeDelta);
        }
        else if (ATTACK03 == GetAttackAnimIndex())
        {
            
        }
        
    }
}

void Boss::CheckBossAttackAnimAlert(_float fTimeDelta)
{
    static _bool bOnce = false;

    if (ATTACK01 == GetAttackAnimIndex())
    {
        if (false == strcmp("ATTACK01", currentAlertPointName.c_str()))
        {
            StartJump();
        }
        else if (false == strcmp("SMASH", currentAlertPointName.c_str()))
        {
            StartSmash();
        }
    }
    // 이때 BossRock 던진다.
    else if (ATTACK02 == GetAttackAnimIndex() && (false == strcmp("ATTACK02", currentAlertPointName.c_str())))
    {
        ThrowRock();
    }
    else if (ATTACK03 == GetAttackAnimIndex() && (false == strcmp("ATTACK03", currentAlertPointName.c_str())))
    {
        OnHandAttackAlert();
    }
    else if (ATTACK04 == GetAttackAnimIndex() && (false == strcmp("ATTACK04", currentAlertPointName.c_str())))
    {
        StartSpawnMonsters();
        bOnce = true;
    }

    if (bOnce)
    {
        static _float fAcc = 0.f;
        fAcc += fTimeDelta;
        if (fAcc > 1.25f)
        {
            fAcc = 0.f;
            bOnce = false;
            
            HIT_RESULT Hit = {};
            _vector vPos = transformCom->GetTransformState(Transform::STATE_POS);
            _vector vLook = XMVector3Normalize(transformCom->GetTransformState(Transform::STATE_LOOK));
            _vector vUp = XMVector3Normalize(transformCom->GetTransformState(Transform::STATE_UP));
            _vector vRight = XMVector3Normalize(transformCom->GetTransformState(Transform::STATE_RIGHT));

            vPos += vUp * 3.f;
            vPos += vLook * 3.f;

            XMStoreFloat3(&Hit.vHitPos, vPos);
            XMStoreFloat3(&Hit.vNormal, -vRight);
            EffectManager::GetInstance()->ActiveEffect(EffectManager::ROAR_NOISE, Hit);
        }
    }
   
    currentAlertPointName = "NONE";
    SetCurrentAttackAnimIndexInCoolTime();
}

void Boss::ActiveParticle(BOSS_PARTICLE_TYPE eType)
{
    switch (eType)
    {
    case BOSS_PARTICLE_TYPE::PARITICLE_ROCK:
    {
        HIT_RESULT Hit = {};
        XMStoreFloat3(&Hit.vHitPos, GetPariticlePos(POS_ROCK));
        ParticleManager::GetInstance()->ActiveParticle(ParticleManager::BOSS_ROCK, Hit);
    }
        break;
    case BOSS_PARTICLE_TYPE::PARITICLE_ROCK_DUST:
    {
        HIT_RESULT Hit = {};
        XMStoreFloat3(&Hit.vHitPos, GetPariticlePos(POS_ROCK));
        ParticleManager::GetInstance()->ActiveParticle(ParticleManager::BOSS_ROCK_DUST, Hit);
    }
    break;
    case BOSS_PARTICLE_TYPE::PARTICLE_SMASH:
    {
        HIT_RESULT Hit = {};
        XMStoreFloat3(&Hit.vHitPos, GetPariticlePos(POS_SMASH));
        ParticleManager::GetInstance()->ActiveParticle(ParticleManager::BOSS_SMASH, Hit);
    }
        break;
    case BOSS_PARTICLE_TYPE::PARTICLE_SMASH_DUST:
    {
        HIT_RESULT Hit = {};
        XMStoreFloat3(&Hit.vHitPos, GetPariticlePos(POS_SMASH));
        ParticleManager::GetInstance()->ActiveParticle(ParticleManager::BOSS_SMASH_DUST, Hit);
    }
    break;
    case BOSS_PARTICLE_TYPE::PARTICLE_TYPE_END:
        break;
    default:
        break;
    }
}

_vector Boss::GetPariticlePos(BOSS_PARTICLE_POS eType)
{
    switch (eType)
    {
    case BOSS_PARTICLE_POS::POS_ROCK:
    {
        _matrix BossHandMatrix = static_cast<BossWeapon*>(partObjects[PART_WEAPON].get())->GetBossHandWorldMatrix();
        return BossHandMatrix.r[3];
    }
    break;
    case BOSS_PARTICLE_POS::POS_SMASH:
    {
        _matrix SmashMatrix = static_cast<BossWeapon*>(partObjects[PART_WEAPON].get())->GetBossSmashWorldMatrix();
        return SmashMatrix.r[3];
    }
        break;
    case BOSS_PARTICLE_POS::POS_END:
        break;
    default:
        break;
    }
    return _vector();
}

void Boss::ActiveSpawnTriggers()
{
    Layer* pLayer = gameInstance->FindLayer(LEVEL_BOSS, TEXT("Layer_SpawnTrigger"));
    if (pLayer)
    {
        auto pObjs = pLayer->GetGameObjectList();
        for (auto& pObj : pObjs)
        {
            if (nullptr != pObj)
            {
                SpawnTrigger* pST = static_cast<SpawnTrigger*>(pObj);
                if (pST)
                    pST->ActiveSpawnTrigger();
            }
        }
    }
}

void Boss::ActivePazeTwo(_float fTimeDelta)
{
    static _float fAcc = 0.f;
    fAcc += fTimeDelta;
    if (fAcc >= 10.f)
    {
        fAcc = 0.f;
        SpawnMeteor();
    }
}

void Boss::SpawnMeteor()
{
    /*for (_int i = 0; i < 1; ++i)
    {
        if (m_pMeteors[i])
        {
            if (false == m_pMeteors[i]->IsFire())
            {
                CalRandomEndPos(m_pMeteors[i]);
            }
        }
    }*/
}

void Boss::CalRandomEndPos(Meteor* pRock)
{
    _vector vEndPos{}, vStartPos{};
    Layer* pLayer = gameInstance->FindLayer(LEVEL_BOSS, TEXT("Layer_SpawnTrigger"));
    auto pObj = pLayer->GetGameObjectList().back();
    Transform* pCom = static_cast<Transform*>(pObj->GetComponent(TEXT("Com_Transform")));
    if (pCom)
    {
        vEndPos = vStartPos = pCom->GetTransformState(Transform::STATE_POS);
        vEndPos.m128_f32[1] += 20.f;
        vStartPos.m128_f32[1] += 20.f;
    }

    _float fRandX = gameInstance->ComputeRandom(-50.f, 50.f);
    _float fRandZ = gameInstance->ComputeRandom(-50.f, 50.f);
    
    XMVectorSetX(vEndPos, XMVectorGetX(vEndPos) + fRandX);
    XMVectorSetZ(vEndPos, XMVectorGetZ(vEndPos) + fRandZ);

    vStartPos = vEndPos;
    XMVectorSetY(vEndPos, 0.f);
    XMVectorSetZ(vStartPos, vStartPos.m128_f32[2] - 5.f);

    Transform* pRockCom = static_cast<Transform*>(pRock->GetComponent(TEXT("Com_Transform")));
    pRockCom->SetTransformState(Transform::STATE_POS, vStartPos);

    _vector vDir = XMVector3Normalize(vEndPos - vStartPos);
    pRock->SetDir(vDir);
    pRock->Fire();
}

HRESULT Boss::ReadyComponents()
{
    // Com_Collider
    {
        BoundingAABB::BOUND_AABB_DESC		ColliderDesc{};
        ColliderDesc.vExtents = _float3(3.f, 3.f, 3.f);
        ColliderDesc.vCenter = _float3(0.f, ColliderDesc.vExtents.y, 0.f);

        if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Collider_AABB"), TEXT("Com_Collider"), reinterpret_cast<Component**>(&colliderCom), &ColliderDesc)))
            return E_FAIL;

        colliderCom->SetCollisionOwner(this);
    }

    SetNavMeshIdx(StateObjectContainer::NAVMESH_IDX::S_BOSS);
    if (FAILED(ReadyNavMesh()))
        return E_FAIL;

    return S_OK;
}

HRESULT Boss::ReadyPartObjects()
{
    // Body
    {
        StateObjectBody::STATE_OBJECT_BODY_DESC Desc = {};
        Desc.pParentMatrix = transformCom->GetWorldMatrixPtr();
        Desc.pState = &state;
        Desc.pPrevState = &prevState;
        Desc.pOwner = this;
        Desc.iNumModels = 1;

        partObjects[PART_BODY] = gameInstance->CloneGameObject(LEVEL_BOSS, TEXT("Prototype_GameObject_BossBody"), &Desc);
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

        // Bip001 R Hand
        Desc.pSocketMatrix = static_cast<BossBody*>(partObjects[PART_BODY].get())->GetBoneCombiedMatrix("Bip001 R Hand");

        partObjects[PART_WEAPON] = gameInstance->CloneGameObject(LEVEL_BOSS, TEXT("Prototype_GameObject_BossWeapon"), &Desc);
        if (partObjects[PART_WEAPON]) partObjects[PART_WEAPON]->SetParentObject(shared_from_this());
        if (nullptr == partObjects[PART_WEAPON])
            return E_FAIL;
    }

    // Eye Left
    {
        StateObjectWeapon::STATE_OBJECT_WEAPON_DESC Desc = {};
        Desc.pOwner = this;
        Desc.pState = &state;
        Desc.pParentMatrix = transformCom->GetWorldMatrixPtr();
        Desc.pSocketMatrix = static_cast<BossBody*>(partObjects[PART_BODY].get())->GetBoneCombiedMatrix("3501_Head_eye_L");

        partObjects[PART_EFFECT] = gameInstance->CloneGameObject(LEVEL_BOSS, TEXT("Prototype_GameObject_BossEye"), &Desc);
        if (partObjects[PART_EFFECT]) partObjects[PART_EFFECT]->SetParentObject(shared_from_this());
        if (nullptr == partObjects[PART_EFFECT])
            return E_FAIL;
    }

    // Eye Right
    {
        StateObjectWeapon::STATE_OBJECT_WEAPON_DESC Desc = {};
        Desc.pOwner = this;
        Desc.pState = &state;
        Desc.pParentMatrix = transformCom->GetWorldMatrixPtr();
        Desc.pSocketMatrix = static_cast<BossBody*>(partObjects[PART_BODY].get())->GetBoneCombiedMatrix("3501_Head_eye_R");

        partObjects[PART_EFFECT2] = gameInstance->CloneGameObject(LEVEL_BOSS, TEXT("Prototype_GameObject_BossEye"), &Desc);
        if (partObjects[PART_EFFECT2]) partObjects[PART_EFFECT2]->SetParentObject(shared_from_this());
        if (nullptr == partObjects[PART_EFFECT2])
            return E_FAIL;
    }

    return S_OK;
}

HRESULT Boss::ReadyBossRock()
{
    GameObject* pObj = nullptr;
    if (nullptr == (pObj = gameInstance->FindLastObjectInLayer(LEVEL_BOSS, LEVEL_BOSS, TEXT("Layer_BossRock"))))
        return E_FAIL;
    
    bossRock = static_cast<BossRock*>(pObj);
    return S_OK;
}

HRESULT Boss::ReadyMeteors()
{
    auto GameObjects = gameInstance->FindLayer(LEVEL_BOSS, TEXT("Layer_Meteor"))->GetGameObjectList();
    auto iter = GameObjects.begin();

    for (_int i = 0; i < 10; ++i)
    {
        meteors[i] = static_cast<Meteor*>(*(iter++));
        if (!meteors[i])
            return E_FAIL;

        meteors[i]->SetLightName(mNames[i]);
    }
    return S_OK;
}

shared_ptr<Boss> Boss::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
    auto pInstance = make_shared<Boss>(pDevice, pContext);

    if (FAILED(pInstance->InitializePrototype()))
    {
        SHOW_ERROR_MESSAGE("Failed to Created : CBoss");
        return nullptr;
    }

    return pInstance;
}

shared_ptr<GameObject> Boss::Clone(void* pArg)
{
    auto pInstance = make_shared<Boss>(*this);

    if (FAILED(pInstance->Initialize(pArg)))
    {
        SHOW_ERROR_MESSAGE("Failed to Cloned : CBoss");
        return nullptr;
    }

    return pInstance;
}

Boss::~Boss() = default;
