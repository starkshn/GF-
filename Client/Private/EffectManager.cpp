#include "pch.h"
#include "EffectManager.h"
#include "GameInstance.h"
#include "Layer.h"
#include "PlayerBullet.h"
#include "StateObjectWeapon.h"

DEFINE_SINGLETON_ACCESS(EffectManager);


EffectManager::EffectManager()
    :
    gameInstance(GameInstance::GetInstance())
{
    
}

HRESULT EffectManager::Initialize()
{
    // WallHit
    {
        Layer* pLayer = gameInstance->FindLayer(LEVEL_GLOBAL, TEXT("Layer_Effect_ProjectileWallHit"));
        if (nullptr == pLayer)
            return E_FAIL;

        auto GameObjects = pLayer->GetGameObjectList();
        auto iter = GameObjects.begin();

        for (_int i = 0; i < 30; ++i)
        {
            effectProjectileWallHits[i] = static_cast<Effect*>(*(iter++));
            SafeAddRef(effectProjectileWallHits[i]);
        }
    }
    

    // WallHitFront
    {
        Layer* pLayer = gameInstance->FindLayer(LEVEL_GLOBAL, TEXT("Layer_Effect_ProjectileWallHitFront"));
        if (nullptr == pLayer)
            return E_FAIL;

        auto GameObjects = pLayer->GetGameObjectList();
        auto iter = GameObjects.begin();

        for (_int i = 0; i < 30; ++i)
        {
            effectProjectileWallHitFronts[i] = static_cast<Effect*>(*(iter++));
            SafeAddRef(effectProjectileWallHitFronts[i]);
        }
    }

    // WallHitSpot
    {
        Layer* pLayer = gameInstance->FindLayer(LEVEL_GLOBAL, TEXT("Layer_Effect_ProjectileWallHitSpot"));
        if (nullptr == pLayer)
            return E_FAIL;

        auto GameObjects = pLayer->GetGameObjectList();
        auto iter = GameObjects.begin();

        for (_int i = 0; i < 50; ++i)
        {
            effectProjectileWallHitSpots[i] = static_cast<Effect*>(*(iter++));
            SafeAddRef(effectProjectileWallHitSpots[i]);
        }
    }

    // MonsterHit
    {
        Layer* pLayer = gameInstance->FindLayer(LEVEL_GLOBAL, TEXT("Layer_Effect_ProjectileMonsterHit"));
        if (nullptr == pLayer)
            return E_FAIL;

        auto GameObjects = pLayer->GetGameObjectList();
        auto iter = GameObjects.begin();

        for (_int i = 0; i < 20; ++i)
        {
            effectProjectileMonsterHits[i] = static_cast<Effect*>(*(iter++));
            SafeAddRef(effectProjectileMonsterHits[i]);
        }
    }

    // Bullet
    {
        Layer* pLayer = gameInstance->FindLayer(LEVEL_GLOBAL, TEXT("Layer_Effect_Bullet"));
        if (nullptr == pLayer)
            return E_FAIL;

        auto GameObjects = pLayer->GetGameObjectList();
        auto iter = GameObjects.begin();

        for (_int i = 0; i < 50; ++i)
        {
            effectBullets[i] = static_cast<Effect*>(*(iter++));
            SafeAddRef(effectBullets[i]);
        }
    }

    // BulletTrail
    {
        Layer* pLayer = gameInstance->FindLayer(LEVEL_GLOBAL, TEXT("Layer_Effect_BulletTrail"));
        if (nullptr == pLayer)
            return E_FAIL;

        auto GameObjects = pLayer->GetGameObjectList();
        auto iter = GameObjects.begin();

        for (_int i = 0; i < 50; ++i)
        {
            effectBulletTrails[i] = static_cast<Effect*>(*(iter++));
            SafeAddRef(effectBulletTrails[i]);
        }
    }
    
    // Effect BossRockAlert
    {
        Layer* pLayer = gameInstance->FindLayer(LEVEL_GLOBAL, TEXT("Layer_Effect_BossRockAlert"));
        if (nullptr == pLayer)
            return E_FAIL;

        auto GameObjects = pLayer->GetGameObjectList();
        auto iter = GameObjects.begin();

        for (_int i = 0; i < 3; ++i)
        {
            effectBossRockAlert[i] = static_cast<Effect*>(*(iter++));
            SafeAddRef(effectBossRockAlert[i]);
        }
    }

    // Effect BossRockAlertFinal
    {
        Layer* pLayer = gameInstance->FindLayer(LEVEL_GLOBAL, TEXT("Layer_Effect_BossRockAlertFinal"));
        if (nullptr == pLayer)
            return E_FAIL;

        auto GameObjects = pLayer->GetGameObjectList();
        auto iter = GameObjects.begin();

        for (_int i = 0; i < 3; ++i)
        {
            effectBossRockAlertFinal[i] = static_cast<Effect*>(*(iter++));
            SafeAddRef(effectBossRockAlertFinal[i]);
        }
    }


    // EffectFollowLighting
    {
        Layer* pLayer = gameInstance->FindLayer(LEVEL_GLOBAL, TEXT("Layer_Effect_FollowLighting"));
        if (nullptr == pLayer)
            return E_FAIL;

        auto GameObjects = pLayer->GetGameObjectList();
        auto iter = GameObjects.begin();

        for (_int i = 0; i < 20; ++i)
        {
            effectFollowLightings[i] = static_cast<Effect*>(*(iter++));
            SafeAddRef(effectFollowLightings[i]);
        }
    }


    // EffectCircle1004
    {
        Layer* pLayer = gameInstance->FindLayer(LEVEL_GLOBAL, TEXT("Layer_Effect_Circle1004"));
        if (nullptr == pLayer)
            return E_FAIL;

        auto GameObjects = pLayer->GetGameObjectList();
        auto iter = GameObjects.begin();

        for (_int i = 0; i < 20; ++i)
        {
            effectCircle1004[i] = static_cast<Effect*>(*(iter++));
            SafeAddRef(effectCircle1004[i]);
        }
    }


    // EffectHit004
    {
        Layer* pLayer = gameInstance->FindLayer(LEVEL_GLOBAL, TEXT("Layer_Effect_Hit1004"));
        if (nullptr == pLayer)
            return E_FAIL;

        auto GameObjects = pLayer->GetGameObjectList();
        auto iter = GameObjects.begin();

        for (_int i = 0; i < 20; ++i)
        {
            effectHit1004[i] = static_cast<Effect*>(*(iter++));
            SafeAddRef(effectHit1004[i]);
        }
    }


    // EffectSphere004
    {
        Layer* pLayer = gameInstance->FindLayer(LEVEL_GLOBAL, TEXT("Layer_Effect_Sphere1004"));
        if (nullptr == pLayer)
            return E_FAIL;

        auto GameObjects = pLayer->GetGameObjectList();
        auto iter = GameObjects.begin();

        for (_int i = 0; i < 10; ++i)
        {
            effectSphere1004[i] = static_cast<Effect*>(*(iter++));
            SafeAddRef(effectSphere1004[i]);
        }
    }

    // EffectTestTrail
    {
        Layer* pLayer = gameInstance->FindLayer(LEVEL_GLOBAL, TEXT("Layer_Effect_TestTrail"));
        if (nullptr == pLayer)
            return E_FAIL;

        auto GameObjects = pLayer->GetGameObjectList();
        auto iter = GameObjects.begin();

        effectTestTrail = static_cast<Effect*>(*(iter++));
        SafeAddRef(effectTestTrail);
    }


    // Sword
    {
        Layer* pLayer = gameInstance->FindLayer(LEVEL_GLOBAL, TEXT("Layer_Effect_SwordTrail"));
        if (nullptr == pLayer)
            return E_FAIL;

        auto GameObjects = pLayer->GetGameObjectList();
        auto iter = GameObjects.begin();

        for (_int i = 0; i < 10; ++i)
        {
            effectSwordTrails[i] = static_cast<Effect*>(*(iter++));
            SafeAddRef(effectSwordTrails[i]);
        }
    }


    // Piercing
    {
        Layer* pLayer = gameInstance->FindLayer(LEVEL_GLOBAL, TEXT("Layer_Effect_PiercingTrail"));
        if (nullptr == pLayer)
            return E_FAIL;

        auto GameObjects = pLayer->GetGameObjectList();
        auto iter = GameObjects.begin();

        for (_int i = 0; i < 10; ++i)
        {
            effectPiercingTrails[i] = static_cast<Effect*>(*(iter++));
            SafeAddRef(effectPiercingTrails[i]);
        }
    }


    // PiercingSwing
    {
        Layer* pLayer = gameInstance->FindLayer(LEVEL_GLOBAL, TEXT("Layer_Effect_PiercingSwingTrail"));
        if (nullptr == pLayer)
            return E_FAIL;

        auto GameObjects = pLayer->GetGameObjectList();
        auto iter = GameObjects.begin();

        for (_int i = 0; i < 10; ++i)
        {
            effectPiercingSwingTrails[i] = static_cast<Effect*>(*(iter++));
            SafeAddRef(effectPiercingSwingTrails[i]);
        }
    }


    // Chase
    {
        /*CLayer* pLayer = m_pGameInst->FindLayer(LEVEL_GLOBAL, TEXT("Layer_Effect_ChaseTrail"));
        if (nullptr == pLayer)
            return E_FAIL;

        auto GameObjects = pLayer->GetGameObjectList();
        auto iter = GameObjects.begin();

        for (_int i = 0; i < 10; ++i)
        {
            m_pEffectChaseTrails[i] = static_cast<CEffect*>(*(iter++));
            SafeAddRef(m_pEffectChaseTrails[i]);
        }*/
    }

    // Monster03Fire
    {
        Layer* pLayer = gameInstance->FindLayer(LEVEL_GLOBAL, TEXT("Layer_Effect_Monster03Fire"));
        if (nullptr == pLayer)
            return E_FAIL;

        auto GameObjects = pLayer->GetGameObjectList();
        auto iter = GameObjects.begin();

        for (_int i = 0; i < 5; ++i)
        {
            effectMonster03Fire[i] = static_cast<Effect*>(*(iter++));
            SafeAddRef(effectMonster03Fire[i]);
        }
    }


    // Monster04Fire
    {
        Layer* pLayer = gameInstance->FindLayer(LEVEL_GLOBAL, TEXT("Layer_Effect_Monster04Fire"));
        if (nullptr == pLayer)
            return E_FAIL;

        auto GameObjects = pLayer->GetGameObjectList();
        auto iter = GameObjects.begin();

        for (_int i = 0; i < 5; ++i)
        {
            effectMonster04Fire[i] = static_cast<Effect*>(*(iter++));
            SafeAddRef(effectMonster04Fire[i]);
        }
    }

    // Player01 02 03 04 Trail
    {
        // 01
        {
            Layer* pLayer = gameInstance->FindLayer(LEVEL_GLOBAL, TEXT("Layer_Effect_Player01Trail"));
            if (nullptr == pLayer)
                return E_FAIL;

            auto GameObjects = pLayer->GetGameObjectList();
            auto iter = GameObjects.begin();

            for (_int i = 0; i < 30; ++i)
            {
                effectPlayer01Trail[i] = static_cast<Effect*>(*(iter++));
                SafeAddRef(effectPlayer01Trail[i]);
            }
        }

        // 02
        {
            Layer* pLayer = gameInstance->FindLayer(LEVEL_GLOBAL, TEXT("Layer_Effect_Player02Trail"));
            if (nullptr == pLayer)
                return E_FAIL;

            auto GameObjects = pLayer->GetGameObjectList();
            auto iter = GameObjects.begin();

            for (_int i = 0; i < 30; ++i)
            {
                effectPlayer02Trail[i] = static_cast<Effect*>(*(iter++));
                SafeAddRef(effectPlayer02Trail[i]);
            }
        }

        // 03
        {
            Layer* pLayer = gameInstance->FindLayer(LEVEL_GLOBAL, TEXT("Layer_Effect_Player03Trail"));
            if (nullptr == pLayer)
                return E_FAIL;

            auto GameObjects = pLayer->GetGameObjectList();
            auto iter = GameObjects.begin();

            for (_int i = 0; i < 30; ++i)
            {
                effectPlayer03Trail[i] = static_cast<Effect*>(*(iter++));
                SafeAddRef(effectPlayer03Trail[i]);
            }
        }

        // 04
        {
            Layer* pLayer = gameInstance->FindLayer(LEVEL_GLOBAL, TEXT("Layer_Effect_Player04Trail"));
            if (nullptr == pLayer)
                return E_FAIL;

            auto GameObjects = pLayer->GetGameObjectList();
            auto iter = GameObjects.begin();

            for (_int i = 0; i < 30; ++i)
            {
                effectPlayer04Trail[i] = static_cast<Effect*>(*(iter++));
                SafeAddRef(effectPlayer04Trail[i]);
            }
        }
    }


    // Monster 03 04 Trail
    {
        // 03
        {
            Layer* pLayer = gameInstance->FindLayer(LEVEL_GLOBAL, TEXT("Layer_Effect_Monster03Trail"));
            if (nullptr == pLayer)
                return E_FAIL;

            auto GameObjects = pLayer->GetGameObjectList();
            auto iter = GameObjects.begin();

            for (_int i = 0; i < 20; ++i)
            {
                effectMonster03Trail[i] = static_cast<Effect*>(*(iter++));
                SafeAddRef(effectMonster03Trail[i]);
            }

            // 04
            {
                Layer* pLayer = gameInstance->FindLayer(LEVEL_GLOBAL, TEXT("Layer_Effect_Monster04Trail"));
                if (nullptr == pLayer)
                    return E_FAIL;

                auto GameObjects = pLayer->GetGameObjectList();
                auto iter = GameObjects.begin();

                for (_int i = 0; i < 20; ++i)
                {
                    effectMonster04Trail[i] = static_cast<Effect*>(*(iter++));
                    SafeAddRef(effectMonster04Trail[i]);
                }
            }
        }
    }


    // Player Muzzle
    {
        _int iCnt = 5;
        // 01
        {
            Layer* pLayer = gameInstance->FindLayer(LEVEL_GLOBAL, TEXT("Layer_Effect_Player01Muzzle"));
            if (nullptr == pLayer)
                return E_FAIL;

            auto GameObjects = pLayer->GetGameObjectList();
            auto iter = GameObjects.begin();

            for (_int i = 0; i < iCnt; ++i)
            {
                effectPlayer01Muzzle[i] = static_cast<Effect*>(*(iter++));
                SafeAddRef(effectPlayer01Muzzle[i]);
            }
        }



        // 02
        {
            Layer* pLayer = gameInstance->FindLayer(LEVEL_GLOBAL, TEXT("Layer_Effect_Player02Muzzle"));
            if (nullptr == pLayer)
                return E_FAIL;

            auto GameObjects = pLayer->GetGameObjectList();
            auto iter = GameObjects.begin();

            for (_int i = 0; i < iCnt; ++i)
            {
                effectPlayer02Muzzle[i] = static_cast<Effect*>(*(iter++));
                SafeAddRef(effectPlayer02Muzzle[i]);
            }
        }



        // 03 
        {
            Layer* pLayer = gameInstance->FindLayer(LEVEL_GLOBAL, TEXT("Layer_Effect_Player03Muzzle"));
            if (nullptr == pLayer)
                return E_FAIL;

            auto GameObjects = pLayer->GetGameObjectList();
            auto iter = GameObjects.begin();

            for (_int i = 0; i < iCnt; ++i)
            {
                effectPlayer03Muzzle[i] = static_cast<Effect*>(*(iter++));
                SafeAddRef(effectPlayer03Muzzle[i]);
            }
        }


        // 04
        {
            Layer* pLayer = gameInstance->FindLayer(LEVEL_GLOBAL, TEXT("Layer_Effect_Player04Muzzle"));
            if (nullptr == pLayer)
                return E_FAIL;

            auto GameObjects = pLayer->GetGameObjectList();
            auto iter = GameObjects.begin();

            for (_int i = 0; i < iCnt; ++i)
            {
                effectPlayer04Muzzle[i] = static_cast<Effect*>(*(iter++));
                SafeAddRef(effectPlayer04Muzzle[i]);
            }
        }
    }

    // bullet hit
    {
        // 03
        {
            Layer* pLayer = gameInstance->FindLayer(LEVEL_GLOBAL, TEXT("Layer_Effect_BulletHit03"));
            if (nullptr == pLayer)
                return E_FAIL;

            auto GameObjects = pLayer->GetGameObjectList();
            auto iter = GameObjects.begin();

            for (_int i = 0; i < 5; ++i)
            {
                effectBulletHit03[i] = static_cast<Effect*>(*(iter++));
                SafeAddRef(effectBulletHit03[i]);
            }
        }

        // 04
        {
            Layer* pLayer = gameInstance->FindLayer(LEVEL_GLOBAL, TEXT("Layer_Effect_BulletHit04"));
            if (nullptr == pLayer)
                return E_FAIL;

            auto GameObjects = pLayer->GetGameObjectList();
            auto iter = GameObjects.begin();

            for (_int i = 0; i < 10; ++i)
            {
                effectBulletHit04[i] = static_cast<Effect*>(*(iter++));
                SafeAddRef(effectBulletHit04[i]);
            }
        }
    }


    // BossEye
    {
        Layer* pLayer = gameInstance->FindLayer(LEVEL_GLOBAL, TEXT("Layer_Effect_BossEye"));
        if (nullptr == pLayer)
            return E_FAIL;

        auto GameObjects = pLayer->GetGameObjectList();
        auto iter = GameObjects.begin();

        for (_int i = 0; i < 2; ++i)
        {
            effectBossEye[i] = static_cast<Effect*>(*(iter++));
            SafeAddRef(effectBossEye[i]);
        }
    }


    // EffectDoor
    {
        Layer* pLayer = gameInstance->FindLayer(LEVEL_GLOBAL, TEXT("Layer_Effect_Door"));
        if (nullptr == pLayer)
            return E_FAIL;

        auto GameObjects = pLayer->GetGameObjectList();
        auto iter = GameObjects.begin();

        for (_int i = 0; i < 1; ++i)
        {
            effectDoor = static_cast<Effect*>(*(iter++));
            SafeAddRef(effectDoor);
        }
    }


    // Layer_Effect_RoarNoise
    {
        Layer* pLayer = gameInstance->FindLayer(LEVEL_GLOBAL, TEXT("Layer_Effect_RoarNoise"));
        if (nullptr == pLayer)
            return E_FAIL;

        auto GameObjects = pLayer->GetGameObjectList();
        auto iter = GameObjects.begin();

        for (_int i = 0; i < 1; ++i)
        {
            effectRoarNoise = static_cast<Effect*>(*(iter++));
            SafeAddRef(effectRoarNoise);
        }
    }


    return S_OK;
}

void EffectManager::Update(_float fTimeDelta)
{
    CheckOwner();
}

void EffectManager::CheckOwner()
{
    //for (_int i = 0; i < 30; ++i)
    //{
    //    m_pEffectProjectileWallHits[i]->GetOwner();
    //    m_pEffectProjectileWallHitFronts[i]->GetOwner();
    //    m_pEffectProjectileWallHitSpots[i]->GetOwner();
    //}

    //for (_int i = 0; i < 20; ++i)
    //{
    //    m_pEffectProjectileMonsterHits[i]->GetOwner();
    //}

    for (_int i = 0; i < 50; ++i)
    {
        if (effectBullets[i]->GetOwner())
        {
            PlayerBullet* pBullet = static_cast<PlayerBullet*>(effectBullets[i]->GetOwner());
            if (pBullet && pBullet->IsFire())
            {
                Collider* pCol = static_cast<Collider*>(effectBullets[i]->GetOwner()->GetComponent(TEXT("Com_Collider")));
                if (pCol->IsEndCollision())
                {
                    effectBullets[i]->ForceDeActive();
                    effectBullets[i]->SetOwner(nullptr);
                }
            }
        }

        if (effectBulletTrails[i]->GetOwner())
        {
            PlayerBullet* pBullet = static_cast<PlayerBullet*>(effectBulletTrails[i]->GetOwner());
            if (pBullet && pBullet->IsFire())
            {
                Collider* pCol = static_cast<Collider*>(effectBulletTrails[i]->GetOwner()->GetComponent(TEXT("Com_Collider")));
                if (pCol->IsEndCollision())
                {
                    effectBulletTrails[i]->ForceDeActive();
                    effectBulletTrails[i]->SetOwner(nullptr);
                }
            }
        }
    }






    //for (_int i = 0; i < 3; ++i)
    //{
    //    m_pEffectBossRockAlert[i]->GetOwner();
    //    m_pEffectBossRockAlertFinal[i]->GetOwner();

    //}

    //for (_int i = 0; i < 20; ++i)
    //{
    //    m_pEffectFollowLightings[i]->GetOwner();
    //}
}

void EffectManager::ActiveEffect(EFFECT_TYPE eType, HIT_RESULT HitResult, GameObject* pOwner)
{
    switch (eType)
    {
    case Client::EffectManager::PROJECTILE_WALL_HIT:
    {
        for (_int i = 0; i < 30; ++i)
        {
            if (nullptr == effectProjectileWallHits[i])
                continue;

            if (effectProjectileWallHits[i]->IsActive())
                continue;

            Transform* pCom = static_cast<Transform*>(effectProjectileWallHits[i]->GetComponent(TEXT("Com_Transform")));
            if (nullptr == pCom)
                return;

            effectProjectileWallHits[i]->Active();
            CalNormal(pCom, HitResult);
            break;
        }
    }
        break;
    case EffectManager::PROJECTILE_WALL_HIT_FRONT:
    {
        for (_int i = 0; i < 30; ++i)
        {
            if (nullptr == effectProjectileWallHitFronts[i])
                continue;

            if (effectProjectileWallHitFronts[i]->IsActive())
                continue;

            Transform* pCom = static_cast<Transform*>(effectProjectileWallHitFronts[i]->GetComponent(TEXT("Com_Transform")));
            if (nullptr == pCom)
                return;

            effectProjectileWallHitFronts[i]->Active();
            CalNormalWallHitFront(pCom, HitResult);
            pCom->Scaling(3.f, 1.f, 1.f);

            break;
        }
    }
    break;
    case EffectManager::PROJECTILE_WALL_HIT_SPOT:
    {
        for (_int i = 0; i < 50; ++i)
        {
            if (nullptr == effectProjectileWallHitSpots[i])
                continue;

            if (effectProjectileWallHitSpots[i]->IsActive())
                continue;

            Transform* pCom = static_cast<Transform*>(effectProjectileWallHitSpots[i]->GetComponent(TEXT("Com_Transform")));
            if (nullptr == pCom)
                return;

            effectProjectileWallHitSpots[i]->Active();
            CalNormal(pCom, HitResult);
            break;
        }
    }
    break;
    case EffectManager::PROJECTILE_MONSTER_HIT:
    {
        for (_int i = 0; i < 20; ++i)
        {
            if (nullptr == effectProjectileMonsterHits[i])
                continue;

            if (effectProjectileMonsterHits[i]->IsActive())
                continue;

            Transform* pCom = static_cast<Transform*>(effectProjectileMonsterHits[i]->GetComponent(TEXT("Com_Transform")));
            if (nullptr == pCom)
                return;

            effectProjectileMonsterHits[i]->Active();
            CalNormal(pCom, HitResult);

            break;
        }
    }
    break;
    // 총알 자체에 대한 Effect    // TODO
    case EffectManager::BULLET:
    {
        for (_int i = 0; i < 50; ++i)
        {
            if (nullptr == effectBullets[i] || effectBullets[i]->IsActive())
                continue;

            Transform* pCom = static_cast<Transform*>(effectBullets[i]->GetComponent(TEXT("Com_Transform")));
            if (nullptr == pCom)
                return;

            // vLook
            _vector vLook = XMVector3Normalize(XMLoadFloat3(&HitResult.vNormal));
            vLook.m128_f32[3] = 0.f;

            _vector vRight = XMVector3Normalize(XMVector3Cross(vLook, _vector{ 0.f, 1.f, 0.f }));
            _vector vUp = XMVector3Normalize(XMVector3Cross(vRight, vLook));
            vRight = XMVector3Normalize(XMVector3Cross(vUp, vLook));


            pCom->SetTransformState(Transform::STATE_RIGHT, vRight);
            pCom->SetTransformState(Transform::STATE_UP, vUp);
            pCom->SetTransformState(Transform::STATE_LOOK, vLook);
            pCom->SetTransformState(Transform::STATE_POS, XMVectorSet(HitResult.vHitPos.x, HitResult.vHitPos.y, HitResult.vHitPos.z, 1.f));

            pCom->Scaling(0.25f, 0.25f, 0.25f);

            effectBullets[i]->Active();
            effectBullets[i]->Move();
            effectBullets[i]->SetMoveDir(vLook);

            if (pOwner) 
                effectBullets[i]->SetOwner(pOwner);

            break;
        }
    }
    break;
    case EffectManager::BULLET_TRAIL:
    {
        for (_int i = 0; i < 50; ++i)
        {
            if (nullptr == effectBulletTrails[i] || effectBulletTrails[i]->IsActive())
                continue;

            Transform* pCom = static_cast<Transform*>(effectBulletTrails[i]->GetComponent(TEXT("Com_Transform")));
            if (nullptr == pCom)
                return;

            // vLook
            _vector vLook = XMVector3Normalize(XMLoadFloat3(&HitResult.vNormal));
            vLook.m128_f32[3] = 0.f;

            _vector vRight = XMVector3Normalize(XMVector3Cross(vLook, _vector{ 0.f, 1.f, 0.f }));
            _vector vUp = XMVector3Normalize(XMVector3Cross(vRight, vLook));
            vRight = XMVector3Normalize(XMVector3Cross(vUp, vLook));

            pCom->SetTransformState(Transform::STATE_RIGHT, vLook);
            pCom->SetTransformState(Transform::STATE_UP, vUp);
            pCom->SetTransformState(Transform::STATE_LOOK, vRight);
            pCom->SetTransformState(Transform::STATE_POS, XMVectorSet(HitResult.vHitPos.x, HitResult.vHitPos.y, HitResult.vHitPos.z, 1.f));

            pCom->Scaling(10.f, 1.f, 1.f);
            effectBulletTrails[i]->Active();
            effectBulletTrails[i]->Move();
            effectBulletTrails[i]->SetMoveDir(vLook);

            if (pOwner)
                effectBulletTrails[i]->SetOwner(pOwner);

            break;
        }
    }
    break;
    case EffectManager::BOSS_ROCK_ALERT:
    {
        for (_int i = 0; i < 3; ++i)
        {
            if (nullptr == effectBossRockAlert[i] || effectBossRockAlert[i]->IsActive())
                continue;

            Transform* pCom = static_cast<Transform*>(effectBossRockAlert[i]->GetComponent(TEXT("Com_Transform")));
            if (nullptr == pCom)
                return;

            effectBossRockAlert[i]->Active();

            pCom->SetTransformState(Transform::STATE_RIGHT, _vector{ 1.f, 0.f, 0.f });
            pCom->SetTransformState(Transform::STATE_UP, _vector{ 0.f, 0.f, 1.f });
            pCom->SetTransformState(Transform::STATE_LOOK, _vector{ 0.f, 1.f, 0.f });
            pCom->SetTransformState(Transform::STATE_POS, XMVectorSet(HitResult.vHitPos.x, HitResult.vHitPos.y, HitResult.vHitPos.z, 1.f));
            break;
        }
    }
    break;
    case EffectManager::BOSS_ROCK_ALERT_FINAL:
    {
        for (_int i = 0; i < 3; ++i)
        {
            if (nullptr == effectBossRockAlertFinal[i] || effectBossRockAlertFinal[i]->IsActive())
                continue;

            Transform* pCom = static_cast<Transform*>(effectBossRockAlertFinal[i]->GetComponent(TEXT("Com_Transform")));
            if (nullptr == pCom)
                return;

            effectBossRockAlertFinal[i]->Active();

            pCom->SetTransformState(Transform::STATE_RIGHT, _vector{ 1.f, 0.f, 0.f });
            pCom->SetTransformState(Transform::STATE_UP, _vector{ 0.f, 0.f, 1.f });
            pCom->SetTransformState(Transform::STATE_LOOK, _vector{ 0.f, 1.f, 0.f });
            pCom->SetTransformState(Transform::STATE_POS, XMVectorSet(HitResult.vHitPos.x, HitResult.vHitPos.y, HitResult.vHitPos.z, 1.f));
            break;
        }
    }
    break;
    case EffectManager::FOLLOW_LIGHTING:
    {
        for (_int i = 0; i < 20; ++i)
        {
            if (nullptr == effectFollowLightings[i] || effectFollowLightings[i]->IsActive())
                continue;

            Transform* pCom = static_cast<Transform*>(effectFollowLightings[i]->GetComponent(TEXT("Com_Transform")));
            if (nullptr == pCom)
                return;

            effectFollowLightings[i]->Active();

            pCom->SetTransformState(Transform::STATE_RIGHT, _vector{ 1.f, 0.f, 0.f });
            pCom->SetTransformState(Transform::STATE_UP, _vector{ 0.f, 0.f, 1.f });
            pCom->SetTransformState(Transform::STATE_LOOK, _vector{ 0.f, 1.f, 0.f });
            pCom->SetTransformState(Transform::STATE_POS, XMVectorSet(HitResult.vHitPos.x, HitResult.vHitPos.y, HitResult.vHitPos.z, 1.f));

            break;
        }
    }
    break;
    case EffectManager::CIRCLE_1004:
    {
        for (_int i = 0; i < 20; ++i)
        {
            if (nullptr == effectCircle1004[i] || effectCircle1004[i]->IsActive())
                continue;

            Transform* pCom = static_cast<Transform*>(effectCircle1004[i]->GetComponent(TEXT("Com_Transform")));
            if (nullptr == pCom)
                return;

            effectCircle1004[i]->Active();


            CalNormalWallHitFront(pCom, HitResult);


           /* pCom->SetTransformState(CTransform::STATE_RIGHT, _vector{ 1.f, 0.f, 0.f });
            pCom->SetTransformState(CTransform::STATE_UP, _vector{ 0.f, 0.f, 1.f });
            pCom->SetTransformState(CTransform::STATE_LOOK, _vector{ 0.f, 1.f, 0.f });
            pCom->SetTransformState(CTransform::STATE_POS, XMVectorSet(HitResult.vHitPos.x, HitResult.vHitPos.y, HitResult.vHitPos.z, 1.f));*/

            break;
        }
    }
    break;
    case EffectManager::HIT_1004:
    {
        for (_int i = 0; i < 20; ++i)
        {

            if (nullptr == effectHit1004[i] || effectHit1004[i]->IsActive())
                continue;

            Transform* pCom = static_cast<Transform*>(effectHit1004[i]->GetComponent(TEXT("Com_Transform")));
            if (nullptr == pCom)
                return;

            effectHit1004[i]->Active();

            CalNormalWallHitFront(pCom, HitResult);

            // pCom->SetTransformState(CTransform::STATE_RIGHT, _vector{ 1.f, 0.f, 0.f });
            // pCom->SetTransformState(CTransform::STATE_UP, _vector{ 0.f, 0.f, 1.f });
            // pCom->SetTransformState(CTransform::STATE_LOOK, _vector{ 0.f, 1.f, 0.f });
            pCom->SetTransformState(Transform::STATE_POS, XMVectorSet(HitResult.vHitPos.x, HitResult.vHitPos.y, HitResult.vHitPos.z, 1.f));

            break;
        }
    }
    break;
    case EffectManager::SPHERE_1004:
    {
        for (_int i = 0; i < 10; ++i)
        {
            if (nullptr == effectSphere1004[i] || effectSphere1004[i]->IsActive())
                continue;

            Transform* pCom = static_cast<Transform*>(effectSphere1004[i]->GetComponent(TEXT("Com_Transform")));
            if (nullptr == pCom)
                return;

            effectSphere1004[i]->Active();

   /*         pCom->SetTransformState(CTransform::STATE_RIGHT, _vector{ 1.f, 0.f, 0.f });
            pCom->SetTransformState(CTransform::STATE_UP, _vector{ 0.f, 0.f, 1.f });
            pCom->SetTransformState(CTransform::STATE_LOOK, _vector{ 0.f, 1.f, 0.f });*/
            pCom->SetTransformState(Transform::STATE_POS, XMVectorSet(HitResult.vHitPos.x, HitResult.vHitPos.y, HitResult.vHitPos.z, 1.f));

            break;
        }
    }
    break;
    case EffectManager::TEST_TRAIL:
    {
        if (nullptr == effectTestTrail || effectTestTrail->IsActive())
            return;

        Transform* pCom = static_cast<Transform*>(effectTestTrail->GetComponent(TEXT("Com_Transform")));
        if (nullptr == pCom)
            return; 

        effectTestTrail->Active();

        /*         pCom->SetTransformState(CTransform::STATE_RIGHT, _vector{ 1.f, 0.f, 0.f });
                    pCom->SetTransformState(CTransform::STATE_UP, _vector{ 0.f, 0.f, 1.f });
                    pCom->SetTransformState(CTransform::STATE_LOOK, _vector{ 0.f, 1.f, 0.f });*/
        pCom->SetTransformState(Transform::STATE_POS, XMVectorSet(HitResult.vHitPos.x, HitResult.vHitPos.y, HitResult.vHitPos.z, 1.f));

        if (pOwner)
            effectTestTrail->SetOwner(pOwner);
    }
    break;
    case EffectManager::SWORD_TRAIL:
    {
        for (_int i = 0; i < 10; ++i)
        {
            if (nullptr == effectSwordTrails[i] || effectSwordTrails[i]->IsActive())
                continue;

            Transform* pCom = static_cast<Transform*>(effectSwordTrails[i]->GetComponent(TEXT("Com_Transform")));
            if (nullptr == pCom)
                break;

            effectSwordTrails[i]->Active();
            // pCom->SetTransformState(CTransform::STATE_POS, XMVectorSet(HitResult.vHitPos.x, HitResult.vHitPos.y, HitResult.vHitPos.z, 1.f));

            if (pOwner)
                effectSwordTrails[i]->SetOwner(pOwner);

            break;
        }
    }
    break;
    case EffectManager::PIERCING_TRAIL:
    {
        for (_int i = 0; i < 10; ++i)
        {
            if (nullptr == effectPiercingTrails[i] || effectPiercingTrails[i]->IsActive())
                continue;

            Transform* pCom = static_cast<Transform*>(effectPiercingTrails[i]->GetComponent(TEXT("Com_Transform")));
            if (nullptr == pCom)
                break;

            effectPiercingTrails[i]->Active();
            // pCom->SetTransformState(CTransform::STATE_POS, XMVectorSet(HitResult.vHitPos.x, HitResult.vHitPos.y, HitResult.vHitPos.z, 1.f));

            if (pOwner)
                effectPiercingTrails[i]->SetOwner(pOwner);

            break;
        }
    }
    break;
    case EffectManager::PIERCING_SWING_TRAIL:
    {
        for (_int i = 0; i < 10; ++i)
        {
            if (nullptr == effectPiercingSwingTrails[i] || effectPiercingSwingTrails[i]->IsActive())
                continue;

            Transform* pCom = static_cast<Transform*>(effectPiercingSwingTrails[i]->GetComponent(TEXT("Com_Transform")));
            if (nullptr == pCom)
                break;

            effectPiercingSwingTrails[i]->Active();
            // pCom->SetTransformState(CTransform::STATE_POS, XMVectorSet(HitResult.vHitPos.x, HitResult.vHitPos.y, HitResult.vHitPos.z, 1.f));

            if (pOwner)
                effectPiercingSwingTrails[i]->SetOwner(pOwner);

            break;
        }
    }
    break;
    case EffectManager::CHASE_TRAIL:
    {
        for (_int i = 0; i < 10; ++i)
        {
            if (nullptr == effectChaseTrails[i] || effectChaseTrails[i]->IsActive())
                continue;

            Transform* pCom = static_cast<Transform*>(effectChaseTrails[i]->GetComponent(TEXT("Com_Transform")));
            if (nullptr == pCom)
                break;

            effectChaseTrails[i]->Active();
            // pCom->SetTransformState(CTransform::STATE_POS, XMVectorSet(HitResult.vHitPos.x, HitResult.vHitPos.y, HitResult.vHitPos.z, 1.f));

            if (pOwner)
                effectChaseTrails[i]->SetOwner(pOwner);

            break;
        }
    }
    break;
    case EffectManager::MONSTER03_FIRE:
    {
        for (_int i = 0; i < 5; ++i)
        {
            if (nullptr == effectMonster03Fire[i] || effectMonster03Fire[i]->IsActive())
                continue;

            Transform* pCom = static_cast<Transform*>(effectMonster03Fire[i]->GetComponent(TEXT("Com_Transform")));
            if (nullptr == pCom)
                break;

            effectMonster03Fire[i]->Active();
            
            _vector vLook = XMVector3Normalize(XMLoadFloat3(&HitResult.vNormal));
            vLook.m128_f32[3] = 0.f;
            _vector vRight = XMVector3Normalize(XMVector3Cross(vLook, _vector{ 0.f, 1.f, 0.f }));
            _vector vUp = XMVector3Normalize(XMVector3Cross(vRight, vLook));
            vRight = XMVector3Normalize(XMVector3Cross(vUp, vLook));

            pCom->SetTransformState(Transform::STATE_RIGHT, vRight);
            pCom->SetTransformState(Transform::STATE_UP, vUp);
            pCom->SetTransformState(Transform::STATE_LOOK, vLook);
            pCom->SetTransformState(Transform::STATE_POS, XMVectorSet(HitResult.vHitPos.x, HitResult.vHitPos.y, HitResult.vHitPos.z, 1.f));

            if (pOwner)
                effectMonster03Fire[i]->SetOwner(pOwner);

            break;
        }
    }
    break;
    case EffectManager::MONSTER04_FIRE:
    {
        for (_int i = 0; i < 5; ++i)
        {
            if (nullptr == effectMonster04Fire[i] || effectMonster04Fire[i]->IsActive())
                continue;

            Transform* pCom = static_cast<Transform*>(effectMonster04Fire[i]->GetComponent(TEXT("Com_Transform")));
            if (nullptr == pCom)
                break;

            effectMonster04Fire[i]->Active();

            _vector vLook = XMVector3Normalize(XMLoadFloat3(&HitResult.vNormal));
            vLook.m128_f32[3] = 0.f;
            _vector vRight = XMVector3Normalize(XMVector3Cross(vLook, _vector{ 0.f, 1.f, 0.f }));
            _vector vUp = XMVector3Normalize(XMVector3Cross(vRight, vLook));
            vRight = XMVector3Normalize(XMVector3Cross(vUp, vLook));

            pCom->SetTransformState(Transform::STATE_RIGHT, vRight);
            pCom->SetTransformState(Transform::STATE_UP, vUp);
            pCom->SetTransformState(Transform::STATE_LOOK, vLook);
            pCom->SetTransformState(Transform::STATE_POS, XMVectorSet(HitResult.vHitPos.x, HitResult.vHitPos.y, HitResult.vHitPos.z, 1.f));

            if (pOwner)
                effectMonster04Fire[i]->SetOwner(pOwner);

            break;
        }
    }
    break;
    case EffectManager::PLAYER01_TRAIL:
    {
        for (_int i = 0; i < 30; ++i)
        {
            if (nullptr == effectPlayer01Trail[i] || effectPlayer01Trail[i]->IsActive())
                continue;

            Transform* pCom = static_cast<Transform*>(effectPlayer01Trail[i]->GetComponent(TEXT("Com_Transform")));
            if (nullptr == pCom)
                break;

            effectPlayer01Trail[i]->Active();

            if (pOwner)
                effectPlayer01Trail[i]->SetOwner(pOwner);

            break;
        }
    }
    break;
    case EffectManager::PLAYER02_TRAIL:
    {
        for (_int i = 0; i < 30; ++i)
        {
            if (nullptr == effectPlayer02Trail[i] || effectPlayer02Trail[i]->IsActive())
                continue;

            Transform* pCom = static_cast<Transform*>(effectPlayer02Trail[i]->GetComponent(TEXT("Com_Transform")));
            if (nullptr == pCom)
                break;

            effectPlayer02Trail[i]->Active();



            if (pOwner)
                effectPlayer02Trail[i]->SetOwner(pOwner);

            break;
        }
    }
    break;
    case EffectManager::PLAYER03_TRAIL:
    {
        for (_int i = 0; i < 30; ++i)
        {
            if (nullptr == effectPlayer03Trail[i] || effectPlayer03Trail[i]->IsActive())
                continue;

            Transform* pCom = static_cast<Transform*>(effectPlayer03Trail[i]->GetComponent(TEXT("Com_Transform")));
            if (nullptr == pCom)
                break;

            effectPlayer03Trail[i]->Active();



            if (pOwner)
                effectPlayer03Trail[i]->SetOwner(pOwner);

            break;
        }
    }
    break;
    case EffectManager::PLAYER04_TRAIL:
    {
        for (_int i = 0; i < 30; ++i)
        {
            if (nullptr == effectPlayer04Trail[i] || effectPlayer04Trail[i]->IsActive())
                continue;

            Transform* pCom = static_cast<Transform*>(effectPlayer04Trail[i]->GetComponent(TEXT("Com_Transform")));
            if (nullptr == pCom)
                break;

            effectPlayer04Trail[i]->Active();

            if (pOwner)
                effectPlayer04Trail[i]->SetOwner(pOwner);

            break;
        }
    }
    break;
    case EffectManager::MONSTER03_TRAIL:
    {
        for (_int i = 0; i < 10; ++i)
        {
            if (nullptr == effectMonster03Trail[i] || effectMonster03Trail[i]->IsActive())
                continue;

            Transform* pCom = static_cast<Transform*>(effectMonster03Trail[i]->GetComponent(TEXT("Com_Transform")));
            if (nullptr == pCom)
                break;

            effectMonster03Trail[i]->Active();

            if (pOwner)
                effectMonster03Trail[i]->SetOwner(pOwner);

            break;
        }
    }
    break;
    case EffectManager::MONSTER04_TRAIL:
    {
        for (_int i = 0; i < 10; ++i)
        {
            if (nullptr == effectMonster04Trail[i] || effectMonster04Trail[i]->IsActive())
                continue;

            Transform* pCom = static_cast<Transform*>(effectMonster04Trail[i]->GetComponent(TEXT("Com_Transform")));
            if (nullptr == pCom)
                break;

            effectMonster04Trail[i]->Active();

            if (pOwner)
                effectMonster04Trail[i]->SetOwner(pOwner);

            break;
        }
    }
    break;
    case EffectManager::BOSS_EYE:
    {
        for (_int i = 0; i < 2; ++i)
        {
            if (nullptr == effectBossEye[i] || effectBossEye[i]->IsActive())
                continue;

            Transform* pCom = static_cast<Transform*>(effectBossEye[i]->GetComponent(TEXT("Com_Transform")));
            if (nullptr == pCom)
                break;

            effectBossEye[i]->Active();

            if (pOwner)
                effectBossEye[i]->SetOwner(pOwner);

            break;
        }
    }
    break;
    case EffectManager::PLAYER01_MUZZLE:
    {
        for (_int i = 0; i < 5; ++i)
        {
            if (nullptr == effectPlayer01Muzzle[i] || effectPlayer01Muzzle[i]->IsActive())
                continue;

            Transform* pCom = static_cast<Transform*>(effectPlayer01Muzzle[i]->GetComponent(TEXT("Com_Transform")));
            if (nullptr == pCom)
                break;

            _vector vLook = XMVector3Normalize(XMLoadFloat3(&HitResult.vNormal));
            vLook.m128_f32[3] = 0.f;

            _vector vRight = XMVector3Normalize(XMVector3Cross(vLook, _vector{ 0.f, 1.f, 0.f }));
            _vector vUp = XMVector3Normalize(XMVector3Cross(vRight, vLook));
            vRight = XMVector3Normalize(XMVector3Cross(vUp, vLook));

            pCom->SetTransformState(Transform::STATE_RIGHT, vLook);
            pCom->SetTransformState(Transform::STATE_UP, vUp);
            pCom->SetTransformState(Transform::STATE_LOOK, vRight);
            pCom->SetTransformState(Transform::STATE_POS, XMVectorSet(HitResult.vHitPos.x, HitResult.vHitPos.y, HitResult.vHitPos.z, 1.f));

            effectPlayer01Muzzle[i]->Active();

            break;
        }
    }
    break;
    case EffectManager::PLAYER02_MUZZLE:
    {
        for (_int i = 0; i < 5; ++i)
        {
            if (nullptr == effectPlayer02Muzzle[i] || effectPlayer02Muzzle[i]->IsActive())
                continue;

            Transform* pCom = static_cast<Transform*>(effectPlayer02Muzzle[i]->GetComponent(TEXT("Com_Transform")));
            if (nullptr == pCom)
                break;

            _vector vLook = XMVector3Normalize(XMLoadFloat3(&HitResult.vNormal));
            vLook.m128_f32[3] = 0.f;

            _vector vRight = XMVector3Normalize(XMVector3Cross(vLook, _vector{ 0.f, 1.f, 0.f }));
            _vector vUp = XMVector3Normalize(XMVector3Cross(vRight, vLook));
            vRight = XMVector3Normalize(XMVector3Cross(vUp, vLook));

            pCom->SetTransformState(Transform::STATE_RIGHT, vLook);
            pCom->SetTransformState(Transform::STATE_UP, vUp);
            pCom->SetTransformState(Transform::STATE_LOOK, vRight);
            pCom->SetTransformState(Transform::STATE_POS, XMVectorSet(HitResult.vHitPos.x, HitResult.vHitPos.y, HitResult.vHitPos.z, 1.f));

            effectPlayer02Muzzle[i]->Active();
            break;
        }
    }
    break;
    case EffectManager::PLAYER03_MUZZLE:
    {
        for (_int i = 0; i < 5; ++i)
        {
            if (nullptr == effectPlayer03Muzzle[i] || effectPlayer03Muzzle[i]->IsActive())
                continue;

            Transform* pCom = static_cast<Transform*>(effectPlayer03Muzzle[i]->GetComponent(TEXT("Com_Transform")));
            if (nullptr == pCom)
                break;

            _vector vLook = XMVector3Normalize(XMLoadFloat3(&HitResult.vNormal));
            vLook.m128_f32[3] = 0.f;

            _vector vRight = XMVector3Normalize(XMVector3Cross(vLook, _vector{ 0.f, 1.f, 0.f }));
            _vector vUp = XMVector3Normalize(XMVector3Cross(vRight, vLook));
            vRight = XMVector3Normalize(XMVector3Cross(vUp, vLook));

            pCom->SetTransformState(Transform::STATE_RIGHT, vLook);
            pCom->SetTransformState(Transform::STATE_UP, vUp);
            pCom->SetTransformState(Transform::STATE_LOOK, vRight);
            pCom->SetTransformState(Transform::STATE_POS, XMVectorSet(HitResult.vHitPos.x, HitResult.vHitPos.y, HitResult.vHitPos.z, 1.f));

            effectPlayer03Muzzle[i]->Active();
            break;
        }
    }
    break;
    case EffectManager::PLAYER04_MUZZLE:
    {
        for (_int i = 0; i < 5; ++i)
        {
            if (nullptr == effectPlayer04Muzzle[i] || effectPlayer04Muzzle[i]->IsActive())
                continue;

            Transform* pCom = static_cast<Transform*>(effectPlayer04Muzzle[i]->GetComponent(TEXT("Com_Transform")));
            if (nullptr == pCom)
                break;

            _vector vLook = XMVector3Normalize(XMLoadFloat3(&HitResult.vNormal));
            vLook.m128_f32[3] = 0.f;

            _vector vRight = XMVector3Normalize(XMVector3Cross(vLook, _vector{ 0.f, 1.f, 0.f }));
            _vector vUp = XMVector3Normalize(XMVector3Cross(vRight, vLook));
            vRight = XMVector3Normalize(XMVector3Cross(vUp, vLook));

            pCom->SetTransformState(Transform::STATE_RIGHT, vLook);
            pCom->SetTransformState(Transform::STATE_UP, vUp);
            pCom->SetTransformState(Transform::STATE_LOOK, vRight);
            pCom->SetTransformState(Transform::STATE_POS, XMVectorSet(HitResult.vHitPos.x, HitResult.vHitPos.y, HitResult.vHitPos.z, 1.f));

            effectPlayer04Muzzle[i]->Active();
            break;
        }
    }
    break;
    case EffectManager::BULLET_HIT03:
    {
        for (_int i = 0; i < 5; ++i)
        {
            if (nullptr == effectBulletHit03[i] || effectBulletHit03[i]->IsActive())
                continue;

            Transform* pCom = static_cast<Transform*>(effectBulletHit03[i]->GetComponent(TEXT("Com_Transform")));
            if (nullptr == pCom)
                break;

            _vector vLook = XMVector3Normalize(XMLoadFloat3(&HitResult.vNormal));
            vLook.m128_f32[3] = 0.f;

            _vector vRight = XMVector3Normalize(XMVector3Cross(vLook, _vector{ 0.f, 1.f, 0.f }));
            _vector vUp = XMVector3Normalize(XMVector3Cross(vRight, vLook));
            vRight = XMVector3Normalize(XMVector3Cross(vUp, vLook));

            pCom->SetTransformState(Transform::STATE_RIGHT, vLook);
            pCom->SetTransformState(Transform::STATE_UP, vUp);
            pCom->SetTransformState(Transform::STATE_LOOK, vRight);
            pCom->SetTransformState(Transform::STATE_POS, XMVectorSet(HitResult.vHitPos.x, HitResult.vHitPos.y, HitResult.vHitPos.z, 1.f));

            effectBulletHit03[i]->Active();
            break;
        }
    }
    break;
    case EffectManager::BULLET_HIT04:
    {
        for (_int i = 0; i < 10; ++i)
        {
            if (nullptr == effectBulletHit04[i] || effectBulletHit04[i]->IsActive())
                continue;

            Transform* pCom = static_cast<Transform*>(effectBulletHit04[i]->GetComponent(TEXT("Com_Transform")));
            if (nullptr == pCom)
                break;

            _vector vLook = XMVector3Normalize(XMLoadFloat3(&HitResult.vNormal));
            vLook.m128_f32[3] = 0.f;

            _vector vRight = XMVector3Normalize(XMVector3Cross(vLook, _vector{ 0.f, 1.f, 0.f }));
            _vector vUp = XMVector3Normalize(XMVector3Cross(vRight, vLook));
            vRight = XMVector3Normalize(XMVector3Cross(vUp, vLook));

            pCom->SetTransformState(Transform::STATE_RIGHT, vLook);
            pCom->SetTransformState(Transform::STATE_UP, vUp);
            pCom->SetTransformState(Transform::STATE_LOOK, vRight);
            pCom->SetTransformState(Transform::STATE_POS, XMVectorSet(HitResult.vHitPos.x, HitResult.vHitPos.y, HitResult.vHitPos.z, 1.f));

            effectBulletHit04[i]->Active();
            break;
        }
    }
    break;

    case EffectManager::EFFECT_DOOR:
    {
        if (nullptr == effectDoor || effectDoor->IsActive())
            return;

        Transform* pCom = static_cast<Transform*>(effectDoor->GetComponent(TEXT("Com_Transform")));
        if (nullptr == pCom)
            break;

        _vector vLook = XMVector3Normalize(XMLoadFloat3(&HitResult.vNormal));
        vLook.m128_f32[3] = 0.f;

        _vector vRight = XMVector3Normalize(XMVector3Cross(vLook, _vector{ 0.f, 1.f, 0.f }));
        _vector vUp = XMVector3Normalize(XMVector3Cross(vRight, vLook));
        vRight = XMVector3Normalize(XMVector3Cross(vUp, vLook));

        pCom->SetTransformState(Transform::STATE_RIGHT, vLook);
        pCom->SetTransformState(Transform::STATE_UP, vUp);
        pCom->SetTransformState(Transform::STATE_LOOK, vRight);
        pCom->SetTransformState(Transform::STATE_POS, XMVectorSet(HitResult.vHitPos.x, HitResult.vHitPos.y, HitResult.vHitPos.z, 1.f));

        effectDoor->Active();
        break;
    }
    break;

    case EffectManager::ROAR_NOISE:
    {
        if (nullptr == effectRoarNoise || effectRoarNoise->IsActive())
            return;

        Transform* pCom = static_cast<Transform*>(effectRoarNoise->GetComponent(TEXT("Com_Transform")));
        if (nullptr == pCom)
            break;

        _vector vLook = XMVector3Normalize(XMLoadFloat3(&HitResult.vNormal));
        vLook.m128_f32[3] = 0.f;

        _vector vRight = XMVector3Normalize(XMVector3Cross(vLook, _vector{ 0.f, 1.f, 0.f }));
        _vector vUp = XMVector3Normalize(XMVector3Cross(vRight, vLook));
        vRight = XMVector3Normalize(XMVector3Cross(vUp, vLook));

        pCom->SetTransformState(Transform::STATE_RIGHT, vLook);
        pCom->SetTransformState(Transform::STATE_UP, vUp);
        pCom->SetTransformState(Transform::STATE_LOOK, vRight);
        pCom->SetTransformState(Transform::STATE_POS, XMVectorSet(HitResult.vHitPos.x, HitResult.vHitPos.y, HitResult.vHitPos.z, 1.f));

        effectRoarNoise->Active();
        break;
    }
    break;

    case Client::EffectManager::TYPE_END:
        break;
    default:
        break;
    }
}

void EffectManager::DeActiveEffect(EFFECT_TYPE eType)
{
    switch (eType)
    {
    case Client::EffectManager::PROJECTILE_WALL_HIT:
        break;
    case Client::EffectManager::PROJECTILE_WALL_HIT_FRONT:
        break;
    case Client::EffectManager::PROJECTILE_WALL_HIT_SPOT:
        break;
    case Client::EffectManager::PROJECTILE_MONSTER_HIT:
        break;
    case Client::EffectManager::BULLET:
        break;
    case Client::EffectManager::BULLET_TRAIL:
        break;
    case Client::EffectManager::BOSS_ROCK_ALERT:
        break;
    case Client::EffectManager::TYPE_END:
        break;
    case EffectManager::EFFECT_DOOR:
    {
        effectDoor->DeActive();
    }
    default:
        break;
    }
}

// pCom은 Effect 객체의 Transform, Hit은 언리얼 엔진의 HIT 구조체를 모방하였습니다.
void EffectManager::CalNormal(Transform* pCom, HIT_RESULT Hit)
{
    pCom->SetTransformState(Transform::STATE_POS, XMVectorSet(Hit.vHitPos.x, Hit.vHitPos.y, Hit.vHitPos.z, 1.f));

    _vector vLook = XMVector3Normalize(XMLoadFloat3(&Hit.vNormal));
    vLook.m128_f32[3] = 0.f;

    if (XMVector3Equal(vLook, XMVectorSet(0.f, 1.f, 0.f, 0.f)))
    {
        // vLook이 Y축 방향이면, vRight를 X축 방향 벡터로 설정
        _vector vRight = XMVectorSet(1.f, 0.f, 0.f, 0.f); // 기본 X축 방향
        _vector vUp = XMVector3Normalize(XMVector3Cross(vRight, vLook));    // vUp은 vRight와 vLook의 외적
        vRight = XMVector3Normalize(XMVector3Cross(vLook, vUp));            // vRight를 재정의하여 직교 관계 유지

        pCom->SetTransformState(Transform::STATE_RIGHT, vRight);
        pCom->SetTransformState(Transform::STATE_UP, vUp);
        pCom->SetTransformState(Transform::STATE_LOOK, vLook);
    }
    else if (XMVector3Equal(vLook, XMVectorSet(0.f, -1.f, 0.f, 0.f)))
    {
        // vLook이 Y축 방향이면, vRight를 X축 방향 벡터로 설정
        _vector vRight = XMVectorSet(1.f, 0.f, 0.f, 0.f); // 기본 X축 방향
        _vector vUp = XMVector3Normalize(XMVector3Cross(vRight, vLook)); // vUp은 vRight와 vLook의 외적
        vRight = XMVector3Normalize(XMVector3Cross(vLook, vUp)); // vRight를 재정의하여 직교 관계 유지

        pCom->SetTransformState(Transform::STATE_RIGHT, vRight);
        pCom->SetTransformState(Transform::STATE_UP, vUp);
        pCom->SetTransformState(Transform::STATE_LOOK, vLook);
    }
    else
    {
        _vector vRight = XMVector3Normalize(XMVector3Cross(vLook, _vector{ 0.f, 1.f, 0.f }));
        _vector vUp = XMVector3Normalize(XMVector3Cross(vRight, vLook));
        vRight = XMVector3Normalize(XMVector3Cross(vUp, vLook));

        pCom->SetTransformState(Transform::STATE_RIGHT, vRight);
        pCom->SetTransformState(Transform::STATE_UP, vUp);
        pCom->SetTransformState(Transform::STATE_LOOK, vLook);
    }
}

void EffectManager::CalNormalWallHitFront(Transform* pCom, HIT_RESULT Hit)
{
    pCom->SetTransformState(Transform::STATE_POS, XMVectorSet(Hit.vHitPos.x, Hit.vHitPos.y, Hit.vHitPos.z, 1.f));

    _vector vLook = XMVector3Normalize(XMLoadFloat3(&Hit.vNormal));
    vLook.m128_f32[3] = 0.f;

    if (XMVector3Equal(vLook, XMVectorSet(0.f, 1.f, 0.f, 0.f)))
    {
        // vLook이 Y축 방향이면, vRight를 X축 방향 벡터로 설정
        _vector vRight = XMVectorSet(1.f, 0.f, 0.f, 0.f); // 기본 X축 방향
        _vector vUp = XMVector3Normalize(XMVector3Cross(vRight, vLook)); // vUp은 vRight와 vLook의 외적
        vRight = XMVector3Normalize(XMVector3Cross(vLook, vUp)); // vRight를 재정의하여 직교 관계 유지

        pCom->SetTransformState(Transform::STATE_RIGHT, vLook);
        pCom->SetTransformState(Transform::STATE_UP, vUp);
        pCom->SetTransformState(Transform::STATE_LOOK, vRight);
    }
    else if (XMVector3Equal(vLook, XMVectorSet(0.f, -1.f, 0.f, 0.f)))
    {
        // vLook이 Y축 방향이면, vRight를 X축 방향 벡터로 설정
        _vector vRight = XMVectorSet(1.f, 0.f, 0.f, 0.f); // 기본 X축 방향
        _vector vUp = XMVector3Normalize(XMVector3Cross(vRight, vLook)); // vUp은 vRight와 vLook의 외적
        vRight = XMVector3Normalize(XMVector3Cross(vLook, vUp)); // vRight를 재정의하여 직교 관계 유지

        pCom->SetTransformState(Transform::STATE_RIGHT, vLook);
        pCom->SetTransformState(Transform::STATE_UP, vUp);
        pCom->SetTransformState(Transform::STATE_LOOK, vRight);
    }
    else
    {
        _vector vRight = XMVector3Normalize(XMVector3Cross(vLook, _vector{ 0.f, 1.f, 0.f }));
        _vector vUp = XMVector3Normalize(XMVector3Cross(vRight, vLook));
        vRight = XMVector3Normalize(XMVector3Cross(vUp, vLook));

        pCom->SetTransformState(Transform::STATE_RIGHT, vLook);
        pCom->SetTransformState(Transform::STATE_UP, vUp);
        pCom->SetTransformState(Transform::STATE_LOOK, vRight);
    }
}

void EffectManager::Free()
{
    __super::Free();

    for (_int i = 0; i < 50; ++i)
    {
        if (effectProjectileWallHitSpots[i])
            SafeRelease(effectProjectileWallHitSpots[i]);

        if (effectBulletTrails[i])
            SafeRelease(effectBulletTrails[i]);

        if (effectBullets[i])
            SafeRelease(effectBullets[i]);
    }


    for (_int i = 0; i < 30; ++i)
    {
        if (effectProjectileWallHits[i])
            SafeRelease(effectProjectileWallHits[i]);

        if (effectProjectileWallHitFronts[i])
            SafeRelease(effectProjectileWallHitFronts[i]);
    }


    for (_int i = 0; i < 20; ++i)
    {
        if (effectFollowLightings[i])
            SafeRelease(effectFollowLightings[i]);

        if (effectCircle1004[i])
            SafeRelease(effectCircle1004[i]);

        if (effectHit1004[i])
            SafeRelease(effectHit1004[i]);

        if (effectProjectileMonsterHits[i])
            SafeRelease(effectProjectileMonsterHits[i]);
    }
    

    for (_int i = 0; i < 10; ++i)
    {
        if (effectSphere1004[i])
            SafeRelease(effectSphere1004[i]);
    }

    for (_int i = 0; i < 3; ++i)
    {
        if (effectBossRockAlert[i])
            SafeRelease(effectBossRockAlert[i]);

        if (effectBossRockAlertFinal[i])
            SafeRelease(effectBossRockAlertFinal[i]);
    }


    if (effectTestTrail)
        SafeRelease(effectTestTrail);

    for (_int i = 0; i < 2; ++i)
    {
        if (effectBossEye[i])
            SafeRelease(effectBossEye[i]);
    }

    SafeRelease(effectDoor);

    SafeRelease(effectRoarNoise);
}
