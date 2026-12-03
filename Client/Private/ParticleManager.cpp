#include "pch.h"
#include "ParticleManager.h"
#include "GameInstance.h"
#include "Layer.h"


DEFINE_SINGLETON_ACCESS(ParticleManager);

ParticleManager::ParticleManager()
    :
    gameInstance(GameInstance::GetInstance())
{
}

HRESULT ParticleManager::Initialize()
{
    Layer* pLayer = gameInstance->FindLayer(LEVEL_GLOBAL, TEXT("Layer_Particles_WallHit"));
    if (nullptr == pLayer)
        return E_FAIL;

    // WallHit
    {
        auto WallHits = pLayer->GetGameObjectList();
        auto iter = WallHits.begin();

        for (_int i = 0; i < 30; ++i)
        {
            particleWallHits[i] = static_cast<Particle*>(*(iter++));
            SafeAddRef(particleWallHits[i]);
        }
    }

    
    // MonsterSpawn
    {
        pLayer = gameInstance->FindLayer(LEVEL_GLOBAL, TEXT("Layer_Particles_MonsterSpawn"));
        if (nullptr == pLayer)
            return E_FAIL;

        auto GameObjects = pLayer->GetGameObjectList();
        auto iter = GameObjects.begin();

        for (_int i = 0; i < 20; ++i)
        {
            particleMonsterSpawns[i] = static_cast<Particle*>(*(iter++));
            SafeAddRef(particleMonsterSpawns[i]);
        }
    }
    
    // MonsterHit
    {
        pLayer = gameInstance->FindLayer(LEVEL_GLOBAL, TEXT("Layer_Particles_MonsterHit"));
        if (nullptr == pLayer)
            return E_FAIL;

        auto GameObjects = pLayer->GetGameObjectList();
        auto iter = GameObjects.begin();

        for (_int i = 0; i < 30; ++i)
        {
            particleMonsterHits[i] = static_cast<Particle*>(*(iter++));
            SafeAddRef(particleMonsterHits[i]);
        }
    }
    
    // ProjectileHit
    {
        pLayer = gameInstance->FindLayer(LEVEL_GLOBAL, TEXT("Layer_Particles_ProjectileHit"));
        if (nullptr == pLayer)
            return E_FAIL;

        auto GameObjects = pLayer->GetGameObjectList();
        auto iter = GameObjects.begin();

        for (_int i = 0; i < 50; ++i)
        {
            particleProjectileHits[i] = static_cast<Particle*>(*(iter++));
            SafeAddRef(particleProjectileHits[i]);
        }
    }


    // ParticleBossRock
    {
        pLayer = gameInstance->FindLayer(LEVEL_GLOBAL, TEXT("Layer_Particles_BossRock"));
        if (nullptr == pLayer)
            return E_FAIL;

        auto GameObjects = pLayer->GetGameObjectList();
        auto iter = GameObjects.begin();
        
        particleBossRock = static_cast<Particle*>(*(iter++));
        SafeAddRef(particleBossRock);
    }

    // ParticleBossRockDust
    {
        pLayer = gameInstance->FindLayer(LEVEL_GLOBAL, TEXT("Layer_Particles_BossRockDust"));
        if (nullptr == pLayer)
            return E_FAIL;

        auto GameObjects = pLayer->GetGameObjectList();
        auto iter = GameObjects.begin();

        particleBossRockDust = static_cast<Particle*>(*(iter++));
        SafeAddRef(particleBossRockDust);
    }

    // ParticleBossRockCol
    {
        pLayer = gameInstance->FindLayer(LEVEL_GLOBAL, TEXT("Layer_Particles_BossRockCol"));
        if (nullptr == pLayer)
            return E_FAIL;

        auto GameObjects = pLayer->GetGameObjectList();
        auto iter = GameObjects.begin();

        for (_int i = 0; i < 11; ++i)
        {
            particleBossRockCol[i] = static_cast<Particle*>(*(iter++));
            SafeAddRef(particleBossRockCol[i]);
        }
    }


    // ParticleBossRockColDust
    {
        pLayer = gameInstance->FindLayer(LEVEL_GLOBAL, TEXT("Layer_Particles_BossRockColDust"));
        if (nullptr == pLayer)
            return E_FAIL;

        auto GameObjects = pLayer->GetGameObjectList();
        auto iter = GameObjects.begin();

        for (_int i = 0; i < 11; ++i)
        {
            particleBossRockColDust[i] = static_cast<Particle*>(*(iter++));
            SafeAddRef(particleBossRockColDust[i]);
        }
    }


    // ParticleBossRockColDustLighting
    {
        pLayer = gameInstance->FindLayer(LEVEL_GLOBAL, TEXT("Layer_Particles_BossRockColDustLighting"));
        if (nullptr == pLayer)
            return E_FAIL;

        auto GameObjects = pLayer->GetGameObjectList();
        auto iter = GameObjects.begin();

        for (_int i = 0; i < 11; ++i)
        {
            particleBossRockColDustLighting[i] = static_cast<Particle*>(*(iter++));
            SafeAddRef(particleBossRockColDustLighting[i]);
        }
    }

    // ParticleBossSmash
    {
        pLayer = gameInstance->FindLayer(LEVEL_GLOBAL, TEXT("Layer_Particles_BossSmash"));
        if (nullptr == pLayer)
            return E_FAIL;

        auto GameObjects = pLayer->GetGameObjectList();
        auto iter = GameObjects.begin();

        particleBossSmash = static_cast<Particle*>(*(iter++));
        SafeAddRef(particleBossSmash);
    }


    // ParticleSmashDust
    {
        pLayer = gameInstance->FindLayer(LEVEL_GLOBAL, TEXT("Layer_Particles_BossSmashDust"));
        if (nullptr == pLayer)
            return E_FAIL;

        auto GameObjects = pLayer->GetGameObjectList();
        auto iter = GameObjects.begin();

        for (_int i = 0; i < 3; ++i)
        {
            particleBossSmashDust[i] = static_cast<Particle*>(*(iter++));
            SafeAddRef(particleBossSmashDust[i]);
        }
    }

    // MonsterSpawn
    {
        pLayer = gameInstance->FindLayer(LEVEL_GLOBAL, TEXT("Layer_Particles_MonsterDead"));
        if (nullptr == pLayer)
            return E_FAIL;

        auto GameObjects = pLayer->GetGameObjectList();
        auto iter = GameObjects.begin();

        for (_int i = 0; i < 10; ++i)
        {
            particleMonsterDeads[i] = static_cast<Particle*>(*(iter++));
            SafeAddRef(particleMonsterDeads[i]);
        }
    }
   
    // ParticleBossWalk
    {
        pLayer = gameInstance->FindLayer(LEVEL_GLOBAL, TEXT("Layer_Particles_BossWalk"));
        if (nullptr == pLayer)
            return E_FAIL;

        auto GameObjects = pLayer->GetGameObjectList();
        auto iter = GameObjects.begin();

        particleBossWalk = static_cast<Particle*>(*(iter++));
        SafeAddRef(particleBossWalk);
    }


    // FollowLightingDust
    {
        pLayer = gameInstance->FindLayer(LEVEL_GLOBAL, TEXT("Layer_Particles_FollowLightingDust"));
        if (nullptr == pLayer)
            return E_FAIL;

        auto GameObjects = pLayer->GetGameObjectList();
        auto iter = GameObjects.begin();

        for (_int i = 0; i < 20; ++i)
        {
            particleFollowLightingDust[i] = static_cast<Particle*>(*(iter++));
            SafeAddRef(particleFollowLightingDust[i]);
        }
    }

    // MonsterChase
    {
        pLayer = gameInstance->FindLayer(LEVEL_GLOBAL, TEXT("Layer_Particles_MonsterChase"));
        if (nullptr == pLayer)
            return E_FAIL;

        auto GameObjects = pLayer->GetGameObjectList();
        auto iter = GameObjects.begin();

        for (_int i = 0; i < 20; ++i)
        {
            particleMonsterChase[i] = static_cast<Particle*>(*(iter++));
            SafeAddRef(particleMonsterChase[i]);
        }
    }

	return S_OK;
}

void ParticleManager::Update(_float fTimeDelta)
{
    for (_int i = 0; i < 10; ++i)
    {
        if (nullptr != particleWallHits[i] && false == particleWallHits[i]->IsActivate())
        {
            particleWallHits[i]->ResetParticles();
            particleWallHits[i]->DeActivate();
        }

        if (nullptr != particleMonsterSpawns[i] && false == particleMonsterSpawns[i]->IsActivate())
        {
            particleMonsterSpawns[i]->ResetParticles();
            particleMonsterSpawns[i]->DeActivate();
        }

        if (nullptr != particleMonsterHits[i] && false == particleMonsterHits[i]->IsActivate())
        {
            particleMonsterHits[i]->ResetParticles();
            particleMonsterHits[i]->DeActivate();
        }

        if (nullptr != particleProjectileHits[i] && false == particleProjectileHits[i]->IsActivate())
        {
            particleProjectileHits[i]->ResetParticles();
            particleProjectileHits[i]->DeActivate();
        }

        if (nullptr != particleMonsterDeads[i] && false == particleMonsterDeads[i]->IsActivate())
        {
            particleMonsterDeads[i]->ResetParticles();
            particleMonsterDeads[i]->DeActivate();
        }

       /* if (nullptr != m_pParticleBossRock && false == m_pParticleBossRock->IsActivate())
        {
            m_pParticleBossRock->ResetParticles();
            m_pParticleBossRock->DeActivate();
        }*/
    }

    if (nullptr != particleBossSmash && false == particleBossSmash->IsActivate())
    {
        particleBossSmash->ResetParticles();
        particleBossSmash->DeActivate();
    }

    for (_int i = 0; i < 3; ++i)
    {
        if (nullptr != particleBossSmashDust[i] && false == particleBossSmashDust[i]->IsActivate())
        {
            particleBossSmashDust[i]->ResetParticles();
            particleBossSmashDust[i]->DeActivate();
        }
    }


    for (_int i = 0; i < 11; ++i)
    {
        if (nullptr != particleBossRockCol[i] && false == particleBossRockCol[i]->IsActivate())
        {
            particleBossRockCol[i]->ResetParticles();
            particleBossRockCol[i]->DeActivate();
        }

        if (nullptr != particleBossRockColDust[i] && false == particleBossRockColDust[i]->IsActivate())
        {
            particleBossRockColDust[i]->ResetParticles();
            particleBossRockColDust[i]->DeActivate();
        }

        if (nullptr != particleBossRockColDustLighting[i]  && false == particleBossRockColDustLighting[i]->IsActivate())
        {
            particleBossRockColDustLighting[i]->ResetParticles();
            particleBossRockColDustLighting[i]->DeActivate();
        }
    }
    
    

   

    for (_int i = 0; i < 20; ++i)
    {
        if (nullptr != particleFollowLightingDust[i] && false == particleFollowLightingDust[i]->IsActivate())
        {
            particleFollowLightingDust[i]->ResetParticles();
            particleFollowLightingDust[i]->DeActivate();
        }

    }

    for (_int i = 0; i < 30; ++i)
    {
        if (nullptr != particleMonsterChase[i] && false == particleMonsterChase[i]->IsActivate())
        {
            particleMonsterChase[i]->ResetParticles();
            particleMonsterChase[i]->DeActivate();
        }
    }

    // Test
    // m_pParticleBossSmash->UpdateParticleWorldPos(_vector{ 0.f, 3.f, 8.f, 1.f });
}

void ParticleManager::ActiveParticle(PARTICLE_TYPE eType, HIT_RESULT HitResult)
{
    switch (eType)
    {
    case Client::ParticleManager::WALL_HIT:
    {
        for (_int i = 0; i < 10; ++i)
        {
            if (nullptr == particleWallHits[i])
                continue;

            if (particleWallHits[i]->IsActivate())
                continue;

            particleWallHits[i]->Activate();

            _matrix WorldMatrix = XMMatrixIdentity();
            WorldMatrix.r[3] = XMVectorSet(HitResult.vHitPos.x, HitResult.vHitPos.y, HitResult.vHitPos.z, 1.f);

            particleWallHits[i]->UpdateParticleWorldMatrix(WorldMatrix);
            particleWallHits[i]->SetPivot(gameInstance->ConvertHitNormalToPivotPos(HitResult.vNormal) / 1.5f);
            break;
        }
    }
        break;
    case Client::ParticleManager::MONSTER_HIT:
    {
        for (_int i = 0; i < 10; ++i)
        {
            if (nullptr == particleMonsterHits[i])
                continue;

            if (particleMonsterHits[i]->IsActivate())
                continue;

            particleMonsterHits[i]->Activate();

            _matrix WorldMatrix = XMMatrixIdentity();
            WorldMatrix.r[3] = XMVectorSet(HitResult.vHitPos.x, HitResult.vHitPos.y, HitResult.vHitPos.z, 1.f);

            particleMonsterHits[i]->UpdateParticleWorldMatrix(WorldMatrix);
            // m_pParticleMonsterHits[i]->SetPivot(m_pGameInst->ConvertHitNormalToPivotPos(HitResult.vNormal));
            particleMonsterHits[i]->SetPivot(_vector{0.f, -2.f, 0.f, 0.f});
            break;
        }
    }
        break;
    case Client::ParticleManager::MONSTER_SPAWN:
    {
        for (_int i = 0; i < 10; ++i)
        {
            if (nullptr == particleMonsterSpawns[i])
                continue;

            if (particleMonsterSpawns[i]->IsActivate())
                continue;

            particleMonsterSpawns[i]->Activate();

            _matrix WorldMatrix = XMMatrixIdentity();
            WorldMatrix.r[3] = XMVectorSet(HitResult.vHitPos.x, HitResult.vHitPos.y, HitResult.vHitPos.z, 1.f);

            particleMonsterSpawns[i]->UpdateParticleWorldMatrix(WorldMatrix);
            // m_pParticleMonsterSpawns[i]->SetPivot(m_pGameInst->ConvertHitNormalToPivotPos(HitResult.vNormal));
            break;
        }
    }
    break;
    case ParticleManager::PROJETILE_HIT:
    {
        for (_int i = 0; i < 10; ++i)
        {
            if (nullptr == particleProjectileHits[i])
                continue;

            if (particleProjectileHits[i]->IsActivate())
                continue;

            particleProjectileHits[i]->Activate();

            _matrix WorldMatrix = XMMatrixIdentity();
            WorldMatrix.r[3] = XMVectorSet(HitResult.vHitPos.x, HitResult.vHitPos.y, HitResult.vHitPos.z, 1.f);

            _vector vLook = XMVector3Normalize(XMLoadFloat3(&HitResult.vNormal));
            vLook.m128_f32[3] = 0.f;

            _vector vRight = XMVector3Normalize(XMVector3Cross(vLook, _vector{0.f, 1.f, 0.f}));
            _vector vUp = XMVector3Normalize(XMVector3Cross(vRight, vLook));
            vRight = XMVector3Normalize(XMVector3Cross(vUp, vLook));

            WorldMatrix.r[0] = XMVectorSet(vRight.m128_f32[0], vRight.m128_f32[1], vRight.m128_f32[2], 0.f);
            WorldMatrix.r[1] = XMVectorSet(vUp.m128_f32[0], vUp.m128_f32[1], vUp.m128_f32[2], 0.f);
            WorldMatrix.r[2] = XMVectorSet(vLook.m128_f32[0], vLook.m128_f32[1], vLook.m128_f32[2], 0.f);

            particleProjectileHits[i]->UpdateParticleWorldMatrix(WorldMatrix);

            // m_pParticleMonsterSpawns[i]->SetPivot(m_pGameInst->ConvertHitNormalToPivotPos(HitResult.vNormal));

            particleProjectileHits[i]->SetPivot(_vector{0.f, 0.f, 0.f});

            break;
        }
    }
    break;
    case ParticleManager::BOSS_ROCK:
    {
        if (nullptr == particleBossRock)
            return;

        if (particleBossRock->IsActivate())
            return;

        particleBossRock->Activate();

        _matrix WorldMatrix = XMMatrixIdentity();
        WorldMatrix.r[3] = XMVectorSet(HitResult.vHitPos.x, HitResult.vHitPos.y, HitResult.vHitPos.z, 1.f);
        particleBossRock->UpdateParticleWorldMatrix(WorldMatrix);
    }
    break;
    case ParticleManager::BOSS_ROCK_DUST:
    {
        if (nullptr == particleBossRockDust)
            return;

        if (particleBossRockDust->IsActivate())
            return;

        particleBossRockDust->Activate();

        _matrix WorldMatrix = XMMatrixIdentity();
        WorldMatrix.r[3] = XMVectorSet(HitResult.vHitPos.x, HitResult.vHitPos.y, HitResult.vHitPos.z, 1.f);
        particleBossRockDust->UpdateParticleWorldMatrix(WorldMatrix);
    }
    break;
    case ParticleManager::BOSS_ROCK_COL:
    {
        for (_int i = 0; i < 11; ++i)
        {
            if (nullptr == particleBossRockCol[i] || particleBossRockCol[i]->IsActivate())
                return;

            particleBossRockCol[i]->Activate();
            _matrix WorldMatrix = XMMatrixIdentity();
            WorldMatrix.r[3] = XMVectorSet(HitResult.vHitPos.x, HitResult.vHitPos.y, HitResult.vHitPos.z, 1.f);
            particleBossRockCol[i]->UpdateParticleWorldMatrix(WorldMatrix);

            break;
        }
    }
    break;
    case ParticleManager::BOSS_ROCK_COL_DUST:
    {
        for (_int i = 0; i < 11; ++i)
        {
            if (nullptr == particleBossRockColDust[i] || particleBossRockColDust[i]->IsActivate())
                return;

            particleBossRockColDust[i]->Activate();

            _matrix WorldMatrix = XMMatrixIdentity();
            WorldMatrix.r[3] = XMVectorSet(HitResult.vHitPos.x, HitResult.vHitPos.y, HitResult.vHitPos.z, 1.f);
            particleBossRockColDust[i]->UpdateParticleWorldMatrix(WorldMatrix);

            break;
        }
    }
    break;
    case ParticleManager::BOSS_ROCK_COL_DUST_LIGHTING:
    {
        for (_int i = 0; i < 11; ++i)
        {
            if (nullptr == particleBossRockColDustLighting[i] || particleBossRockColDustLighting[i]->IsActivate())
                return;

            particleBossRockColDustLighting[i]->Activate();

            _matrix WorldMatrix = XMMatrixIdentity();
            WorldMatrix.r[3] = XMVectorSet(HitResult.vHitPos.x, HitResult.vHitPos.y, HitResult.vHitPos.z, 1.f);
            particleBossRockColDustLighting[i]->UpdateParticleWorldMatrix(WorldMatrix);

            break;
        }
    }
    break;
    case ParticleManager::BOSS_SMASH:
    {
        if (nullptr == particleBossSmash)
            return;

        if (particleBossSmash->IsActivate())
            return;

        particleBossSmash->Activate();
        
        _vector vWorldPos = XMVectorSet(HitResult.vHitPos.x, HitResult.vHitPos.y, HitResult.vHitPos.z, 1.f);
        particleBossSmash->UpdateParticleWorldPos(vWorldPos);
    }
    break;
    case ParticleManager::BOSS_SMASH_DUST:
    {
        for (_int i = 0; i < 3; ++i)
        {
            if (nullptr == particleBossSmashDust[i] || particleBossSmashDust[i]->IsActivate())
                continue;

            particleBossSmashDust[i]->Activate();
            _vector vWorldPos = XMVectorSet(HitResult.vHitPos.x, HitResult.vHitPos.y, HitResult.vHitPos.z, 1.f);
            particleBossSmashDust[i]->UpdateParticleWorldPos(vWorldPos);
            break;
        }
    }
    break;
    case ParticleManager::BOSS_WALK:
    {
        if (nullptr == particleBossWalk)
            return;

        if (particleBossWalk->IsActivate())
            return;

        particleBossWalk->Activate();
    }
    break;
    case ParticleManager::MONSTER_DEAD:
    {
        for(_int i = 0; i < 10; ++i)
        {
            if (nullptr == particleMonsterDeads[i])
                continue;

            if (particleMonsterDeads[i]->IsActivate())
                continue;

            particleMonsterDeads[i]->Activate();

            _matrix WorldMatrix = XMMatrixIdentity();
            WorldMatrix.r[3] = XMVectorSet(HitResult.vHitPos.x, HitResult.vHitPos.y, HitResult.vHitPos.z, 1.f);

            particleMonsterDeads[i]->UpdateParticleWorldMatrix(WorldMatrix);
            // m_pParticleMonsterDeads[i]->SetPivot(m_pGameInst->ConvertHitNormalToPivotPos(HitResult.vNormal));
            break;
        }
    }
    break;
    case ParticleManager::FOLLOW_LIGHTING_DUST:
    {
        for (_int i = 0; i < 20; ++i)
        {
            if (nullptr == particleFollowLightingDust[i])
                continue;

            if (particleFollowLightingDust[i]->IsActivate())
                continue;

            particleFollowLightingDust[i]->Activate();

            _matrix WorldMatrix = XMMatrixIdentity();
            WorldMatrix.r[3] = XMVectorSet(HitResult.vHitPos.x, HitResult.vHitPos.y, HitResult.vHitPos.z, 1.f);

            particleFollowLightingDust[i]->UpdateParticleWorldMatrix(WorldMatrix);
            break;
        }
    }
    break;
    case ParticleManager::MONSTER_CHASE:
    {
        for (_int i = 0; i < 30; ++i)
        {
            if (nullptr == particleMonsterChase[i] || particleMonsterChase[i]->IsActivate())
                continue;

            particleMonsterChase[i]->Activate();

            _matrix WorldMatrix = XMMatrixIdentity();
            WorldMatrix.r[3] = XMVectorSet(HitResult.vHitPos.x, HitResult.vHitPos.y, HitResult.vHitPos.z, 1.f);
            particleMonsterChase[i]->UpdateParticleWorldMatrix(WorldMatrix);
            break;
        }
    }
    break;
    case Client::ParticleManager::TYPE_END:
        break;
    default:
        break;
    }
}

// 활성화 되어 있는 첫번째 파티클을 찾아서 위치를 업데이트
void ParticleManager::UpdateParticlePos(PARTICLE_TYPE eType, _fvector vPos)
{
    switch (eType)
    {
    case Client::ParticleManager::WALL_HIT:
        break;
    case Client::ParticleManager::MONSTER_HIT:
        break;
    case Client::ParticleManager::MONSTER_SPAWN:
        break;
    case Client::ParticleManager::PROJETILE_HIT:
        break;
    case Client::ParticleManager::BOSS_ROCK:
    {
        if (particleBossRock->IsActivate())
            particleBossRock->UpdateParticleWorldPos(vPos);
    }
        break;
    case Client::ParticleManager::BOSS_ROCK_DUST:
    {
        if (particleBossRockDust->IsActivate())
            particleBossRockDust->UpdateParticleWorldPos(vPos);
    }
    break;
    case Client::ParticleManager::BOSS_SMASH:
    {
        // m_pParticleBossSmash->UpdateParticleWorldPos(vPos);
    }
        break;

    case Client::ParticleManager::TYPE_END:
        break;
    default:
        break;
    }
}

void ParticleManager::DeActivateParticle(PARTICLE_TYPE eType)
{
    switch (eType)
    {
    case Client::ParticleManager::WALL_HIT:
        break;
    case Client::ParticleManager::MONSTER_HIT:
        break;
    case Client::ParticleManager::MONSTER_SPAWN:
        break;
    case Client::ParticleManager::PROJETILE_HIT:
        break;
    case Client::ParticleManager::BOSS_ROCK:
    {
        if (particleBossRock->IsActivate())
        {
            particleBossRock->DeActivate();
            particleBossRock->ResetParticles();
        }
    }
        break;
    case Client::ParticleManager::BOSS_ROCK_DUST:
    {
        if (particleBossRockDust->IsActivate())
        {
            particleBossRockDust->DeActivate();
            particleBossRockDust->ResetParticles();
        }
    }
    break;
    case ParticleManager::BOSS_WALK:
    {
        particleBossWalk->DeActivate();
    }
    break;
    case Client::ParticleManager::TYPE_END:
        break;
    default:
        break;
    }
}

void ParticleManager::Free()
{
    __super::Free();


    for (_int i = 0; i < 30; ++i)
    {
        if (particleWallHits[i])
            SafeRelease(particleWallHits[i]);

        if (particleMonsterHits[i])
            SafeRelease(particleMonsterHits[i]);

        if (particleMonsterChase[i])
            SafeRelease(particleMonsterChase[i]);
    }

    for (_int i = 0; i < 50; ++i)
    {
        if (particleProjectileHits[i])
            SafeRelease(particleProjectileHits[i]);
    }

    for (_int i = 0; i < 20; ++i)
    {
        if (particleMonsterSpawns[i])
            SafeRelease(particleMonsterSpawns[i]);

        if (particleFollowLightingDust[i])
            SafeRelease(particleFollowLightingDust[i]);
    }

    for (_int i = 0; i < 11; ++i)
    {
        if (particleBossRockCol[i])
            SafeRelease(particleBossRockCol[i]);

        if (particleBossRockColDust[i])
            SafeRelease(particleBossRockColDust[i]);

        if (particleBossRockColDustLighting[i])
            SafeRelease(particleBossRockColDustLighting[i]);

    }

    for (_int i = 0; i < 10; ++i)
    {
        if (particleMonsterDeads[i])
            SafeRelease(particleMonsterDeads[i]);
    }

    for (_int i = 0; i < 3; ++i)
        if (particleBossSmashDust[i])
            SafeRelease(particleBossSmashDust[i]);

    SafeRelease(particleBossRock);
    SafeRelease(particleBossRockDust);
    SafeRelease(particleBossSmash);
    SafeRelease(particleBossWalk);
}

