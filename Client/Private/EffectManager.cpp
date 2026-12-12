#include "pch.h"
#include "EffectManager.h"
#include "GameInstance.h"
#include "Layer.h"
#include "PlayerBullet.h"
#include "StateObjectWeapon.h"
#include "MonsterWeapon01.h"
#include "MonsterWeapon02.h"
#include "EffectTrail.h"

DEFINE_SINGLETON_ACCESS(EffectManager);


EffectManager::EffectManager()
    :
    gameInstance(GameInstance::GetInstance())
{
    
}

HRESULT EffectManager::Initialize(ID3D11Device* device)
{
    const auto createSolidTrail = [device](const unsigned char (&pixel)[4], ComPtr<ID3D11ShaderResourceView>& view) -> HRESULT
    {
        D3D11_TEXTURE2D_DESC desc = {};
        desc.Width = desc.Height = desc.MipLevels = desc.ArraySize = 1;
        desc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
        desc.SampleDesc.Count = 1;
        desc.Usage = D3D11_USAGE_IMMUTABLE;
        desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
        D3D11_SUBRESOURCE_DATA data = { pixel, sizeof(pixel), 0 };
        ComPtr<ID3D11Texture2D> texture;
        if (FAILED(device->CreateTexture2D(&desc, &data, texture.GetAddressOf())))
            return E_FAIL;
        return device->CreateShaderResourceView(texture.Get(), nullptr, view.ReleaseAndGetAddressOf());
    };
    const unsigned char white[4] = { 255, 255, 255, 255 };
    const unsigned char red[4] = { 255, 0, 0, 255 };
    if (FAILED(createSolidTrail(white, swordTrailTexture)) || FAILED(createSolidTrail(red, spearTrailTexture)))
        return E_FAIL;

    // WallHit
    {
        Layer* pLayer = gameInstance->FindLayer(LEVEL_GLOBAL, TEXT("Layer_Effect_ProjectileWallHit"));
        if (nullptr == pLayer)
            return E_FAIL;

        const auto& GameObjects = pLayer->GetObjects();
        auto iter = GameObjects.begin();

        for (_int i = 0; i < 30; ++i)
        {
            if (iter == GameObjects.end())
                return E_FAIL;
            effectProjectileWallHits[i] = static_pointer_cast<Effect>(*iter);
            ++iter;
        }
    }
    

    // WallHitFront
    {
        Layer* pLayer = gameInstance->FindLayer(LEVEL_GLOBAL, TEXT("Layer_Effect_ProjectileWallHitFront"));
        if (nullptr == pLayer)
            return E_FAIL;

        const auto& GameObjects = pLayer->GetObjects();
        auto iter = GameObjects.begin();

        for (_int i = 0; i < 30; ++i)
        {
            if (iter == GameObjects.end())
                return E_FAIL;
            effectProjectileWallHitFronts[i] = static_pointer_cast<Effect>(*iter);
            ++iter;
        }
    }

    // WallHitSpot
    {
        Layer* pLayer = gameInstance->FindLayer(LEVEL_GLOBAL, TEXT("Layer_Effect_ProjectileWallHitSpot"));
        if (nullptr == pLayer)
            return E_FAIL;

        const auto& GameObjects = pLayer->GetObjects();
        auto iter = GameObjects.begin();

        for (_int i = 0; i < 50; ++i)
        {
            if (iter == GameObjects.end())
                return E_FAIL;
            effectProjectileWallHitSpots[i] = static_pointer_cast<Effect>(*iter);
            ++iter;
        }
    }

    // MonsterHit
    {
        Layer* pLayer = gameInstance->FindLayer(LEVEL_GLOBAL, TEXT("Layer_Effect_ProjectileMonsterHit"));
        if (nullptr == pLayer)
            return E_FAIL;

        const auto& GameObjects = pLayer->GetObjects();
        auto iter = GameObjects.begin();

        for (_int i = 0; i < 20; ++i)
        {
            if (iter == GameObjects.end())
                return E_FAIL;
            effectProjectileMonsterHits[i] = static_pointer_cast<Effect>(*iter);
            ++iter;
        }
    }

    // Bullet
    {
        Layer* pLayer = gameInstance->FindLayer(LEVEL_GLOBAL, TEXT("Layer_Effect_Bullet"));
        if (nullptr == pLayer)
            return E_FAIL;

        const auto& GameObjects = pLayer->GetObjects();
        auto iter = GameObjects.begin();

        for (_int i = 0; i < 50; ++i)
        {
            if (iter == GameObjects.end())
                return E_FAIL;
            effectBullets[i] = static_pointer_cast<Effect>(*iter);
            ++iter;
        }
    }

    // BulletTrail
    {
        Layer* pLayer = gameInstance->FindLayer(LEVEL_GLOBAL, TEXT("Layer_Effect_BulletTrail"));
        if (nullptr == pLayer)
            return E_FAIL;

        const auto& GameObjects = pLayer->GetObjects();
        auto iter = GameObjects.begin();

        for (_int i = 0; i < 50; ++i)
        {
            if (iter == GameObjects.end())
                return E_FAIL;
            effectBulletTrails[i] = static_pointer_cast<Effect>(*iter);
            ++iter;
        }
    }
    
    // Effect BossRockAlert
    {
        Layer* pLayer = gameInstance->FindLayer(LEVEL_GLOBAL, TEXT("Layer_Effect_BossRockAlert"));
        if (nullptr == pLayer)
            return E_FAIL;

        const auto& GameObjects = pLayer->GetObjects();
        auto iter = GameObjects.begin();

        for (_int i = 0; i < 3; ++i)
        {
            if (iter == GameObjects.end())
                return E_FAIL;
            effectBossRockAlert[i] = static_pointer_cast<Effect>(*iter);
            ++iter;
        }
    }

    // Effect BossRockAlertFinal
    {
        Layer* pLayer = gameInstance->FindLayer(LEVEL_GLOBAL, TEXT("Layer_Effect_BossRockAlertFinal"));
        if (nullptr == pLayer)
            return E_FAIL;

        const auto& GameObjects = pLayer->GetObjects();
        auto iter = GameObjects.begin();

        for (_int i = 0; i < 3; ++i)
        {
            if (iter == GameObjects.end())
                return E_FAIL;
            effectBossRockAlertFinal[i] = static_pointer_cast<Effect>(*iter);
            ++iter;
        }
    }


    // EffectFollowLighting
    {
        Layer* pLayer = gameInstance->FindLayer(LEVEL_GLOBAL, TEXT("Layer_Effect_FollowLighting"));
        if (nullptr == pLayer)
            return E_FAIL;

        const auto& GameObjects = pLayer->GetObjects();
        auto iter = GameObjects.begin();

        for (_int i = 0; i < 20; ++i)
        {
            if (iter == GameObjects.end())
                return E_FAIL;
            effectFollowLightings[i] = static_pointer_cast<Effect>(*iter);
            ++iter;
        }
    }


    // EffectCircle1004
    {
        Layer* pLayer = gameInstance->FindLayer(LEVEL_GLOBAL, TEXT("Layer_Effect_Circle1004"));
        if (nullptr == pLayer)
            return E_FAIL;

        const auto& GameObjects = pLayer->GetObjects();
        auto iter = GameObjects.begin();

        for (_int i = 0; i < 20; ++i)
        {
            if (iter == GameObjects.end())
                return E_FAIL;
            effectCircle1004[i] = static_pointer_cast<Effect>(*iter);
            ++iter;
        }
    }


    // EffectHit004
    {
        Layer* pLayer = gameInstance->FindLayer(LEVEL_GLOBAL, TEXT("Layer_Effect_Hit1004"));
        if (nullptr == pLayer)
            return E_FAIL;

        const auto& GameObjects = pLayer->GetObjects();
        auto iter = GameObjects.begin();

        for (_int i = 0; i < 20; ++i)
        {
            if (iter == GameObjects.end())
                return E_FAIL;
            effectHit1004[i] = static_pointer_cast<Effect>(*iter);
            ++iter;
        }
    }


    // EffectSphere004
    {
        Layer* pLayer = gameInstance->FindLayer(LEVEL_GLOBAL, TEXT("Layer_Effect_Sphere1004"));
        if (nullptr == pLayer)
            return E_FAIL;

        const auto& GameObjects = pLayer->GetObjects();
        auto iter = GameObjects.begin();

        for (_int i = 0; i < 10; ++i)
        {
            if (iter == GameObjects.end())
                return E_FAIL;
            effectSphere1004[i] = static_pointer_cast<Effect>(*iter);
            ++iter;
        }
    }

    // EffectTestTrail
    {
        Layer* pLayer = gameInstance->FindLayer(LEVEL_GLOBAL, TEXT("Layer_Effect_TestTrail"));
        if (nullptr == pLayer)
            return E_FAIL;

        const auto& GameObjects = pLayer->GetObjects();
        auto iter = GameObjects.begin();

        if (iter == GameObjects.end())
            return E_FAIL;
        effectTestTrail = static_pointer_cast<Effect>(*iter);
        ++iter;
    }


    // Sword
    {
        Layer* pLayer = gameInstance->FindLayer(LEVEL_GLOBAL, TEXT("Layer_Effect_SwordTrail"));
        if (nullptr == pLayer)
            return E_FAIL;

        const auto& GameObjects = pLayer->GetObjects();
        auto iter = GameObjects.begin();

        for (_int i = 0; i < 10; ++i)
        {
            if (iter == GameObjects.end())
                return E_FAIL;
            effectSwordTrails[i] = static_pointer_cast<Effect>(*iter);
            ++iter;
        }
    }


    // Piercing
    {
        Layer* pLayer = gameInstance->FindLayer(LEVEL_GLOBAL, TEXT("Layer_Effect_PiercingTrail"));
        if (nullptr == pLayer)
            return E_FAIL;

        const auto& GameObjects = pLayer->GetObjects();
        auto iter = GameObjects.begin();

        for (_int i = 0; i < 10; ++i)
        {
            if (iter == GameObjects.end())
                return E_FAIL;
            effectPiercingTrails[i] = static_pointer_cast<Effect>(*iter);
            ++iter;
        }
    }


    // PiercingSwing
    {
        Layer* pLayer = gameInstance->FindLayer(LEVEL_GLOBAL, TEXT("Layer_Effect_PiercingSwingTrail"));
        if (nullptr == pLayer)
            return E_FAIL;

        const auto& GameObjects = pLayer->GetObjects();
        auto iter = GameObjects.begin();

        for (_int i = 0; i < 10; ++i)
        {
            if (iter == GameObjects.end())
                return E_FAIL;
            effectPiercingSwingTrails[i] = static_pointer_cast<Effect>(*iter);
            ++iter;
        }
    }


    // Chase
    {
        /*CLayer* pLayer = m_pGameInst->FindLayer(LEVEL_GLOBAL, TEXT("Layer_Effect_ChaseTrail"));
        if (nullptr == pLayer)
            return E_FAIL;

        const auto& GameObjects = pLayer->GetObjects();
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

        const auto& GameObjects = pLayer->GetObjects();
        auto iter = GameObjects.begin();

        for (_int i = 0; i < 5; ++i)
        {
            if (iter == GameObjects.end())
                return E_FAIL;
            effectMonster03Fire[i] = static_pointer_cast<Effect>(*iter);
            ++iter;
        }
    }


    // Monster04Fire
    {
        Layer* pLayer = gameInstance->FindLayer(LEVEL_GLOBAL, TEXT("Layer_Effect_Monster04Fire"));
        if (nullptr == pLayer)
            return E_FAIL;

        const auto& GameObjects = pLayer->GetObjects();
        auto iter = GameObjects.begin();

        for (_int i = 0; i < 5; ++i)
        {
            if (iter == GameObjects.end())
                return E_FAIL;
            effectMonster04Fire[i] = static_pointer_cast<Effect>(*iter);
            ++iter;
        }
    }

    // Player01 02 03 04 Trail
    {
        // 01
        {
            Layer* pLayer = gameInstance->FindLayer(LEVEL_GLOBAL, TEXT("Layer_Effect_Player01Trail"));
            if (nullptr == pLayer)
                return E_FAIL;

            const auto& GameObjects = pLayer->GetObjects();
            auto iter = GameObjects.begin();

            for (_int i = 0; i < 30; ++i)
            {
                if (iter == GameObjects.end())
                    return E_FAIL;
                effectPlayer01Trail[i] = static_pointer_cast<Effect>(*iter);
                ++iter;
            }
        }

        // 02
        {
            Layer* pLayer = gameInstance->FindLayer(LEVEL_GLOBAL, TEXT("Layer_Effect_Player02Trail"));
            if (nullptr == pLayer)
                return E_FAIL;

            const auto& GameObjects = pLayer->GetObjects();
            auto iter = GameObjects.begin();

            for (_int i = 0; i < 30; ++i)
            {
                if (iter == GameObjects.end())
                    return E_FAIL;
                effectPlayer02Trail[i] = static_pointer_cast<Effect>(*iter);
                ++iter;
            }
        }

        // 03
        {
            Layer* pLayer = gameInstance->FindLayer(LEVEL_GLOBAL, TEXT("Layer_Effect_Player03Trail"));
            if (nullptr == pLayer)
                return E_FAIL;

            const auto& GameObjects = pLayer->GetObjects();
            auto iter = GameObjects.begin();

            for (_int i = 0; i < 30; ++i)
            {
                if (iter == GameObjects.end())
                    return E_FAIL;
                effectPlayer03Trail[i] = static_pointer_cast<Effect>(*iter);
                ++iter;
            }
        }

        // 04
        {
            Layer* pLayer = gameInstance->FindLayer(LEVEL_GLOBAL, TEXT("Layer_Effect_Player04Trail"));
            if (nullptr == pLayer)
                return E_FAIL;

            const auto& GameObjects = pLayer->GetObjects();
            auto iter = GameObjects.begin();

            for (_int i = 0; i < 30; ++i)
            {
                if (iter == GameObjects.end())
                    return E_FAIL;
                effectPlayer04Trail[i] = static_pointer_cast<Effect>(*iter);
                ++iter;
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

            const auto& GameObjects = pLayer->GetObjects();
            auto iter = GameObjects.begin();

            for (_int i = 0; i < 20; ++i)
            {
                if (iter == GameObjects.end())
                    return E_FAIL;
                effectMonster03Trail[i] = static_pointer_cast<Effect>(*iter);
                ++iter;
            }

            // 04
            {
                Layer* pLayer = gameInstance->FindLayer(LEVEL_GLOBAL, TEXT("Layer_Effect_Monster04Trail"));
                if (nullptr == pLayer)
                    return E_FAIL;

                const auto& GameObjects = pLayer->GetObjects();
                auto iter = GameObjects.begin();

                for (_int i = 0; i < 20; ++i)
                {
                    if (iter == GameObjects.end())
                        return E_FAIL;
                    effectMonster04Trail[i] = static_pointer_cast<Effect>(*iter);
                    ++iter;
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

            const auto& GameObjects = pLayer->GetObjects();
            auto iter = GameObjects.begin();

            for (_int i = 0; i < iCnt; ++i)
            {
                if (iter == GameObjects.end())
                    return E_FAIL;
                effectPlayer01Muzzle[i] = static_pointer_cast<Effect>(*iter);
                ++iter;
            }
        }



        // 02
        {
            Layer* pLayer = gameInstance->FindLayer(LEVEL_GLOBAL, TEXT("Layer_Effect_Player02Muzzle"));
            if (nullptr == pLayer)
                return E_FAIL;

            const auto& GameObjects = pLayer->GetObjects();
            auto iter = GameObjects.begin();

            for (_int i = 0; i < iCnt; ++i)
            {
                if (iter == GameObjects.end())
                    return E_FAIL;
                effectPlayer02Muzzle[i] = static_pointer_cast<Effect>(*iter);
                ++iter;
            }
        }



        // 03 
        {
            Layer* pLayer = gameInstance->FindLayer(LEVEL_GLOBAL, TEXT("Layer_Effect_Player03Muzzle"));
            if (nullptr == pLayer)
                return E_FAIL;

            const auto& GameObjects = pLayer->GetObjects();
            auto iter = GameObjects.begin();

            for (_int i = 0; i < iCnt; ++i)
            {
                if (iter == GameObjects.end())
                    return E_FAIL;
                effectPlayer03Muzzle[i] = static_pointer_cast<Effect>(*iter);
                ++iter;
            }
        }


        // 04
        {
            Layer* pLayer = gameInstance->FindLayer(LEVEL_GLOBAL, TEXT("Layer_Effect_Player04Muzzle"));
            if (nullptr == pLayer)
                return E_FAIL;

            const auto& GameObjects = pLayer->GetObjects();
            auto iter = GameObjects.begin();

            for (_int i = 0; i < iCnt; ++i)
            {
                if (iter == GameObjects.end())
                    return E_FAIL;
                effectPlayer04Muzzle[i] = static_pointer_cast<Effect>(*iter);
                ++iter;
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

            const auto& GameObjects = pLayer->GetObjects();
            auto iter = GameObjects.begin();

            for (_int i = 0; i < 5; ++i)
            {
                if (iter == GameObjects.end())
                    return E_FAIL;
                effectBulletHit03[i] = static_pointer_cast<Effect>(*iter);
                ++iter;
            }
        }

        // 04
        {
            Layer* pLayer = gameInstance->FindLayer(LEVEL_GLOBAL, TEXT("Layer_Effect_BulletHit04"));
            if (nullptr == pLayer)
                return E_FAIL;

            const auto& GameObjects = pLayer->GetObjects();
            auto iter = GameObjects.begin();

            for (_int i = 0; i < 10; ++i)
            {
                if (iter == GameObjects.end())
                    return E_FAIL;
                effectBulletHit04[i] = static_pointer_cast<Effect>(*iter);
                ++iter;
            }
        }
    }


    // BossEye
    {
        Layer* pLayer = gameInstance->FindLayer(LEVEL_GLOBAL, TEXT("Layer_Effect_BossEye"));
        if (nullptr == pLayer)
            return E_FAIL;

        const auto& GameObjects = pLayer->GetObjects();
        auto iter = GameObjects.begin();

        for (_int i = 0; i < 2; ++i)
        {
            if (iter == GameObjects.end())
                return E_FAIL;
            effectBossEye[i] = static_pointer_cast<Effect>(*iter);
            ++iter;
        }
    }


    // EffectDoor
    {
        Layer* pLayer = gameInstance->FindLayer(LEVEL_GLOBAL, TEXT("Layer_Effect_Door"));
        if (nullptr == pLayer)
            return E_FAIL;

        const auto& GameObjects = pLayer->GetObjects();
        auto iter = GameObjects.begin();

        for (_int i = 0; i < 1; ++i)
        {
            if (iter == GameObjects.end())
                return E_FAIL;
            effectDoor = static_pointer_cast<Effect>(*iter);
            ++iter;
        }
    }


    // Layer_Effect_RoarNoise
    {
        Layer* pLayer = gameInstance->FindLayer(LEVEL_GLOBAL, TEXT("Layer_Effect_RoarNoise"));
        if (nullptr == pLayer)
            return E_FAIL;

        const auto& GameObjects = pLayer->GetObjects();
        auto iter = GameObjects.begin();

        for (_int i = 0; i < 1; ++i)
        {
            if (iter == GameObjects.end())
                return E_FAIL;
            effectRoarNoise = static_pointer_cast<Effect>(*iter);
            ++iter;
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
        if (auto effectOwner = effectBullets[i]->GetOwner())
        {
            PlayerBullet* pBullet = dynamic_cast<PlayerBullet*>(effectOwner.get());
            if (pBullet && pBullet->IsFire())
            {
                Collider* pCol = static_cast<Collider*>(effectOwner->GetComponent(TEXT("Com_Collider")));
                if (pCol->IsEndCollision())
                {
                    effectBullets[i]->ForceDeActive();
                    effectBullets[i]->SetOwner(nullptr);
                }
            }
        }

        if (auto effectOwner = effectBulletTrails[i]->GetOwner())
        {
            PlayerBullet* pBullet = dynamic_cast<PlayerBullet*>(effectOwner.get());
            if (pBullet && pBullet->IsFire())
            {
                Collider* pCol = static_cast<Collider*>(effectOwner->GetComponent(TEXT("Com_Collider")));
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

            auto* trailBuffer = dynamic_cast<VIBufferTrail*>(effectSwordTrails[i]->GetComponent(TEXT("Com_VIBuffer")));
            if (!trailBuffer)
                break;
            const bool isSoldier = dynamic_cast<MonsterWeapon01*>(pOwner) != nullptr;
            static_cast<EffectTrail*>(effectSwordTrails[i].get())->SetTrailTexture(isSoldier ? swordTrailTexture.Get() : nullptr);
            if (isSoldier)
                trailBuffer->SetLocalPositions(_float3(0.f, 1.25f, 0.f), _float3(0.f, 0.20f, 11.90f));
            else
                trailBuffer->SetLocalPositions(_float3(0.f, 2.5f, 0.f), _float3(0.f, -2.5f, 0.f));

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

            const bool isSpearman = dynamic_cast<MonsterWeapon02*>(pOwner) != nullptr;
            static_cast<EffectTrail*>(effectPiercingSwingTrails[i].get())->SetTrailTexture(isSpearman ? spearTrailTexture.Get() : nullptr);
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

void EffectManager::SetSwordTrailActive(GameObject* owner, bool active)
{
    if (!owner) return;
    for (auto& trail : effectSwordTrails)
    {
        if (!trail || !trail->IsActive() || trail->GetOwner().get() != owner) continue;
        if (!active)
        {
            trail->ForceDeActive();
            auto* buffer = dynamic_cast<VIBufferTrail*>(trail->GetComponent(TEXT("Com_VIBuffer")));
            if (buffer) buffer->ResetTrailBuffers();
            trail->SetOwner(nullptr);
        }
        return;
    }
    if (active) ActiveEffect(SWORD_TRAIL, HIT_RESULT{}, owner);
}

void EffectManager::SetSpearTrailActive(GameObject* owner, bool active)
{
    if (!owner) return;
    for (auto& trail : effectPiercingSwingTrails)
    {
        if (!trail || !trail->IsActive() || trail->GetOwner().get() != owner) continue;
        if (!active)
        {
            trail->ForceDeActive();
            auto* buffer = dynamic_cast<VIBufferTrail*>(trail->GetComponent(TEXT("Com_VIBuffer")));
            if (buffer) buffer->ResetTrailBuffers();
            trail->SetOwner(nullptr);
        }
        return;
    }
    if (active) ActiveEffect(PIERCING_SWING_TRAIL, HIT_RESULT{}, owner);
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

EffectManager::~EffectManager() = default;
