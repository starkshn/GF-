#include "pch.h"
#include "LevelGamePlay.h"
#include "GameControls.h"
#include "GameInstance.h"
#include "CameraFree.h"
#include "Collider.h"


#include "Player.h"
#include "PlayerBody.h"
#include "Model.h"
#include "Transform.h"
#include "WallAABB.h"

#include "ParticleManager.h"
#include "EffectManager.h"
#include "MonsterManager.h"

#ifdef _DEBUG
#include "imgui.h"
#include "imgui_impl_win32.h"
#include "imgui_impl_dx11.h"
#endif

#include "Trigger.h"
#include "SpawnTrigger.h"
#include "Spawner.h"
#include "InterMove.h"
#include "LevelLoading.h"
#include "Effect.h"

#include "ProjectileTrail.h"
#include "EffectMuzzle.h"
#include "BulletHit.h"

#include "TorchFire.h"

// =================================
// UI
// =================================
#include "UIParent.h"
#include "UIPanel.h"
#include "UIElement.h"
#include "UIFont.h"
#include "UIHPBar.h"
#include "UIBG.h"
#include "UITex.h"
#include "UIDamageFont.h"
#include "LoadingColor.h"
#include "UITexPerspective.h"

LevelGamePlay::LevelGamePlay(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    : Level{ pDevice, pContext }
{

}

HRESULT LevelGamePlay::Initialize()
{
    auto pObj = gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, LEVEL_GLOBAL, TEXT("Layer_Loading_UI"));
    pObj->SetActive(false);

    gameInstance->PlayBGM(TEXT("MainBGM.mp3"), 0.2f);

    // 로딩바 준비
    {
        auto pObj = static_cast<UIObject*>(gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, LEVEL_GLOBAL, TEXT("Layer_LoadingBar")));
        pObj->SetActive(false);
    }

    // 로딩바 안의 색 준비
    {
        auto pObj = static_cast<UIObject*>(gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, LEVEL_GLOBAL, TEXT("Layer_LoadingColor")));
        pObj->SetActive(false);
    }

    if (FAILED(ReadyLights()))
        return E_FAIL;

    if (FAILED(ReadyLayerParticlesFromGlobal(TEXT("Layer_Particles"))))
        return E_FAIL;

    if (FAILED(ReadyPlayerInfoUI()))
    {
        SHOW_ERROR_MESSAGE("ReadyPlayerInfoUI Error");
        return E_FAIL;
    }

    if (FAILED(ReadyPlayerGunUI()))
    {
        SHOW_ERROR_MESSAGE("ReadyPlayerGunUI Error");
        return E_FAIL;
    }

    if (FAILED(ReadyTestS()))
    {
        SHOW_ERROR_MESSAGE("ReadyTestS Error");
        return E_FAIL;
    }

    if (FAILED(ReadyUIVertical()))
    {
        SHOW_ERROR_MESSAGE("eadyUIVertical Error");
        return E_FAIL;
    }

    if (FAILED(ReadyLayerFromGlobalPlayer(TEXT("A"))))
        return E_FAIL;

    if (FAILED(ReadyLayerToonSphere(TEXT("Layer_ToonSphere"))))
        return E_FAIL;

    if (FAILED(ReadyLayerCameraFromGlobalFree(TEXT("B"))))
        return E_FAIL;

    if (FAILED(ReadyShadowCamera()))
        return E_FAIL;

    if (FAILED(ReadyLayerTerrain(TEXT("Layer_Terrain"))))
        return E_FAIL;

    if (FAILED(ReadyLayerFromGlobalMonsters(TEXT("Layer_Monster01"))))
        return E_FAIL;

    if (FAILED(ReadyLayerSkyBox(TEXT("Layer_SkyBox"))))
        return E_FAIL;

    if (FAILED(ReadyLayerStages(TEXT("Layer_Stage01"))))
        return E_FAIL;


    if (FAILED(ReadyLayerSpawnTriggersFromGlobal(TEXT("Layer_SpawnTrigger"))))
        return E_FAIL;

    // ==============================================================================================
    // Projectile
    // ==============================================================================================
    {
        if (FAILED(ReadyLayerProjectilesFromGlobal(TEXT("Layer_Projectile"))))
            return E_FAIL;
    }

    // ==============================================================================================
    // Particles
    // ==============================================================================================
    {
        if (FAILED(ReadyLayerParticleWallHitFromGlobal(TEXT("Layer_Particles_WallHit"))))
            return E_FAIL;

        if (FAILED(ReadyLayerParticleMonsterSpawnFromGlobal(TEXT("Layer_Particles_MonsterSpawn"))))
            return E_FAIL;

        if (FAILED(ReadyLayerParticleMonsterHitFromGlobal(TEXT("Layer_Particles_MonsterHit"))))
            return E_FAIL;

        if (FAILED(ReadyLayerParticleProjectileHitFromGlobal(TEXT("Layer_Particles_ProjectileHit"))))
            return E_FAIL;

        if (FAILED(ReadyLayerParticleBossRockFromBlobal(TEXT("Layer_Particles_BossRock"))))
            return E_FAIL;

        if (FAILED(ReadyLayerParticleBossRockDustFromBlobal(TEXT("Layer_Particles_BossRockDust"))))
            return E_FAIL;

        if (FAILED(ReadyLayerParticleBossRockColFromBlobal(TEXT("Layer_Particles_BossRockCol"))))
            return E_FAIL;

        if (FAILED(ReadyLayerParticleBossRockColDustFromBlobal(TEXT("Layer_Particles_BossRockColDust"))))
            return E_FAIL;

        if (FAILED(ReadyLayerParticleBossRockColDustLightingFromBlobal(TEXT("Layer_Particles_BossRockColDustLighting"))))
            return E_FAIL;

        if (FAILED(ReadyLayerParticleBossSmashFromBlobal(TEXT("Layer_Particles_BossSmash"))))
            return E_FAIL;

        if (FAILED(ReadyLayerParticleBossSmashDustFromBlobal(TEXT("Layer_Particles_BossSmashDust"))))
            return E_FAIL;

        if (FAILED(ReadyLayerParticleMonsterDeadFromBlobal(TEXT("Layer_Particles_MonsterDead"))))
            return E_FAIL;

        if (FAILED(ReadyLayerParticleBossWalkFromBlobal(TEXT("Layer_Particles_BossWalk"))))
            return E_FAIL;

        if (FAILED(ReadyLayerParticleFollowLightingDustFromBlobal(TEXT("Layer_Particles_FollowLightingDust"))))
            return E_FAIL;

        if (FAILED(ReadyLayerParticleMonsterChase(TEXT("Layer_Particles_MonsterChase"))))
            return E_FAIL;
    }

    // ==============================================================================================
    // Effects
    // ==============================================================================================
    {
        if (FAILED(ReadyLayerEffectProjectileWallHitFromGlobal(TEXT("Layer_Effect_ProjectileWallHit"))))
            return E_FAIL;

        if (FAILED(ReadyLayerEffectProjectileWallHitFrontFromGlobal(TEXT("Layer_Effect_ProjectileWallHitFront"))))
            return E_FAIL;

        if (FAILED(ReadyLayerEffectProjectileMonsterHitFromGlobal(TEXT("Layer_Effect_ProjectileMonsterHit"))))
            return E_FAIL;

        if (FAILED(ReadyLayerEffectProjectileWallHitSpotFromGlobal(TEXT("Layer_Effect_ProjectileWallHitSpot"))))
            return E_FAIL;

        if (FAILED(ReadyLayerEffectBulletFromGlobal(TEXT("Layer_Effect_Bullet"))))
            return E_FAIL;

        if (FAILED(ReadyLayerEffectBulletTrailFromGlobal(TEXT("Layer_Effect_BulletTrail"))))
            return E_FAIL;

        if (FAILED(ReadyLayerEffectBossRockAlertFromGlobal(TEXT("Layer_Effect_BossRockAlert"))))
            return E_FAIL;

        if (FAILED(ReadyLayerEffectBossRockAlertFinalFromGlobal(TEXT("Layer_Effect_BossRockAlertFinal"))))
            return E_FAIL;


        if (FAILED(ReadyLayerEffectFollowLightingFromGlobal(TEXT("Layer_Effect_FollowLighting"))))
            return E_FAIL;

        if (FAILED(ReadyLayerEffectCircle1004(TEXT("Layer_Effect_Circle1004"))))
            return E_FAIL;

        if (FAILED(ReadyLayerEffectHit1004(TEXT("Layer_Effect_Hit1004"))))
            return E_FAIL;

        if (FAILED(ReadyLayerEffectSphere(TEXT("Layer_Effect_Sphere1004"))))
            return E_FAIL;

        if (FAILED(ReadyLayerEffectTrail(TEXT("Layer_Effect_TestTrail"))))
            return E_FAIL;

        if (FAILED(ReadyLayerEffectSwordTrail(TEXT("Layer_Effect_SwordTrail"))))
            return E_FAIL;

        if (FAILED(ReadyLayerEffectPiercingTrail(TEXT("Layer_Effect_PiercingTrail"))))
            return E_FAIL;

        if (FAILED(ReadyLayerEffectPiercingSwingTrail(TEXT("Layer_Effect_PiercingSwingTrail"))))
            return E_FAIL;

        if (FAILED(ReadyLayerEffectChaseTrail(TEXT("Layer_Effect_ChaseTrail"))))
            return E_FAIL;

        if (FAILED(ReadyLayerEffectMonster03Fire(TEXT("Layer_Effect_Monster03Fire"))))
        {
            SHOW_ERROR_MESSAGE("ReadyLayerEffectMonster03Fire Error");
            return E_FAIL;
        }

        if (FAILED(ReadyLayerEffectMonster04Fire(TEXT("Layer_Effect_Monster04Fire"))))
        {
            SHOW_ERROR_MESSAGE("ReadyLayerEffectMonster04Fire Error");
            return E_FAIL;
        }

        if (FAILED(ReadyLayerEffectPlayer01Trail(TEXT("Layer_Effect_Player01Trail"))))
        {
            SHOW_ERROR_MESSAGE("ReadyLayerEffectPlayer01Trail Error");
            return E_FAIL;
        }

        if (FAILED(ReadyLayerEffectPlayer02Trail(TEXT("Layer_Effect_Player02Trail"))))
        {
            SHOW_ERROR_MESSAGE("ReadyLayerEffectPlayer02Trail Error");
            return E_FAIL;
        }

        if (FAILED(ReadyLayerEffectPlayer03Trail(TEXT("Layer_Effect_Player03Trail"))))
        {
            SHOW_ERROR_MESSAGE("ReadyLayerEffectPlayer03Trail Error");
            return E_FAIL;
        }

        if (FAILED(ReadyLayerEffectPlayer04Trail(TEXT("Layer_Effect_Player04Trail"))))
        {
            SHOW_ERROR_MESSAGE("ReadyLayerEffectPlayer04Trail Error");
            return E_FAIL;
        }

        if (FAILED(ReadyLayerEffectMonster03Trail(TEXT("Layer_Effect_Monster03Trail"))))
        {
            SHOW_ERROR_MESSAGE("ReadyLayerEffectMonster03Trail Error");
            return E_FAIL;
        }

        if (FAILED(ReadyLayerEffectMonster04Trail(TEXT("Layer_Effect_Monster04Trail"))))
        {
            SHOW_ERROR_MESSAGE("ReadyLayerEffectMonster04Trail Error");
            return E_FAIL;
        }

        if (FAILED(ReadyLayerEffectBossEye(TEXT("Layer_Effect_BossEye"))))
        {
            SHOW_ERROR_MESSAGE("ReadyLayerEffectBossEye Error");
            return E_FAIL;
        }

        if (FAILED(ReadyLayerEffectPlayer01muzzle(TEXT("Layer_Effect_Player01Muzzle"))))
        {
            SHOW_ERROR_MESSAGE("ReadyLayerEffectPlayer01muzzle Error");
            return E_FAIL;
        }


        if (FAILED(ReadyLayerEffectPlayer02muzzle(TEXT("Layer_Effect_Player02Muzzle"))))
        {
            SHOW_ERROR_MESSAGE("ReadyLayerEffectPlayer02muzzle Error");
            return E_FAIL;
        }


        if (FAILED(ReadyLayerEffectPlayer03muzzle(TEXT("Layer_Effect_Player03Muzzle"))))
        {
            SHOW_ERROR_MESSAGE("ReadyLayerEffectPlayer03muzzle Error");
            return E_FAIL;
        }


        if (FAILED(ReadyLayerEffectPlayer04muzzle(TEXT("Layer_Effect_Player04Muzzle"))))
        {
            SHOW_ERROR_MESSAGE("ReadyLayerEffectPlayer04muzzle Error");
            return E_FAIL;
        }

        if (FAILED(ReadyLayerEffectBulletHit03(TEXT("Layer_Effect_BulletHit03"))))
        {
            SHOW_ERROR_MESSAGE("ReadyLayerEffectBulletHit03 Error");
            return E_FAIL;
        }

        if (FAILED(ReadyLayerEffectBulletHit04(TEXT("Layer_Effect_BulletHit04"))))
        {
            SHOW_ERROR_MESSAGE("ReadyLayerEffectBulletHit04 Error");
            return E_FAIL;
        }

        if (FAILED(ReadyLayerEffectDoor(TEXT("Layer_Effect_Door"))))
        {
            SHOW_ERROR_MESSAGE("ReadyLayerEffectBulletHit04 Error");
            return E_FAIL;
        }

        if (FAILED(ReadyLayerEffectRoarNoise(TEXT("Layer_Effect_RoarNoise"))))
        {
            SHOW_ERROR_MESSAGE("ReadyLayerEffectRoarNoise Error");
            return E_FAIL;
        }
    }

    // UI
    {
        if (FAILED(ReadyTestPanel(TEXT("Layer_UI_TestPanel"))))
        {
            SHOW_ERROR_MESSAGE("Layer_UI_TestPanel Error");
            return E_FAIL;
        }


        if (FAILED(ReadyMiniMap()))
        {
            SHOW_ERROR_MESSAGE("ReadyMiniMap Error");
            return E_FAIL;
        }

        if (FAILED(ReadyPlayerSkillEffectUI()))
        {
            SHOW_ERROR_MESSAGE("ReadyPlayerSkillEffectUI Error");
            return E_FAIL;
        }

        if (FAILED(ReadyPlayerKeyUI()))
        {
            SHOW_ERROR_MESSAGE("ReadyPlayerKeyUI Error");
            return E_FAIL;
        }

        if (FAILED(ReadyDamageUIFont()))
        {
            SHOW_ERROR_MESSAGE("ReadyDamageUIFont Error");
            return E_FAIL;
        }

        if (FAILED(ReadyDoorUI()))
        {
            SHOW_ERROR_MESSAGE("ReadyDoorUI Error");
            return E_FAIL;
        }
    }

    if (FAILED(LoadAABB()))
        return E_FAIL;

    if (FAILED(LoadSpawnTriggers()))
        return E_FAIL;

    if (FAILED(LoadInterMove()))
        return E_FAIL;

    if (FAILED(ReadyManagers()))
        return E_FAIL;

    if (FAILED(LoadPointLights()))
        return E_FAIL;

    if (FAILED(LoadUITrigger()))
        return E_FAIL;

#ifdef _DEBUG

    player = dynamic_cast<Player*>(gameInstance->FindLastObjectInLayer(LEVEL_GAMEPLAY, LEVEL_GAMEPLAY, TEXT("A")));
    playerTransformCom = static_cast<Transform*>(player->GetComponent(TEXT("Com_Transform")));

    if (nullptr != player)
    {
        Model* pModel = player->GetModelByModelName("1201_Right");
        if (nullptr != pModel) playerModels.push_back(pModel);

        pModel = player->GetModelByModelName("1004_Right");
        if (nullptr != pModel) playerModels.push_back(pModel);

        pModel = player->GetModelByModelName("1503_Right");
        if (nullptr != pModel) playerModels.push_back(pModel);

        pModel = player->GetModelByModelName("1058_Right");
        if (nullptr != pModel) playerModels.push_back(pModel);

        // TODO 다른 모델들도 추가
    }

    if (nullptr == playerTransformCom)
        return E_FAIL;

    curCamera = dynamic_cast<CameraFree*>(gameInstance->FindLastObjectInLayer(LEVEL_GAMEPLAY, LEVEL_GAMEPLAY, TEXT("B")));
    if (nullptr == curCamera)
        return E_FAIL;

    // ImGui lifetime is owned by MainApp.

#endif

    return S_OK;
}

void LevelGamePlay::Update(const _float& fTimeDelta)
{
    ParticleManager::GetInstance()->Update(fTimeDelta);
    EffectManager::GetInstance()->Update(fTimeDelta);
    MonsterManager::GetInstance()->Update(fTimeDelta);

    static _bool temp = false;
    if (gameInputEnabled && (GetKeyState(VK_RETURN) & 0x8000))
    {
        auto pObj = gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, LEVEL_GLOBAL, TEXT("Layer_Loading_UI"));
        pObj->SetActive(true);
        gameInstance->StopBGM();

        {
            {
                auto pObj = static_cast<UIObject*>(gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, LEVEL_GLOBAL, TEXT("Layer_LoadingBar")));
                pObj->SetActive(true);
            }

            {
                auto pObj = static_cast<UIObject*>(gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, LEVEL_GLOBAL, TEXT("Layer_LoadingColor")));
                pObj->SetActive(true);
            }
        }

        gameInstance->SetPlayerUIVisible(false);

        MonsterManager::GetInstance()->Clear();
        EffectManager::GetInstance()->DeActiveEffect(EffectManager::EFFECT_DOOR);

        gameInstance->OpenLevel(LEVEL_LOADING, LevelLoading::Create(device.Get(), deviceContext.Get(), LEVEL_BOSS));

        temp = true;


    }
    else if (moveBossLevel)
    {
        auto pObj = gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, LEVEL_GLOBAL, TEXT("Layer_Loading_UI"));
        pObj->SetActive(true);
        gameInstance->StopBGM();

        {
            {
                auto pObj = static_cast<UIObject*>(gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, LEVEL_GLOBAL, TEXT("Layer_LoadingBar")));
                pObj->SetActive(true);
            }

            {
                auto pObj = static_cast<UIObject*>(gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, LEVEL_GLOBAL, TEXT("Layer_LoadingColor")));
                pObj->SetActive(true);

                static_cast<LoadingColor*>(pObj)->SetTotLoadCnt(0);
                static_cast<LoadingColor*>(pObj)->SetcurLoadCnt(0);
            }
        }

        gameInstance->SetPlayerUIVisible(false);


        MonsterManager::GetInstance()->Clear();
        EffectManager::GetInstance()->DeActiveEffect(EffectManager::EFFECT_DOOR);

        gameInstance->OpenLevel(LEVEL_LOADING, LevelLoading::Create(device.Get(), deviceContext.Get(), LEVEL_BOSS));
        temp = true;


    }

#ifdef  _DEBUG

    if (false == temp)
    {
        if (playerAttach && !curCamera->IsLocked())
        {
            playerTransformCom->SetTransformState(Transform::STATE_POS, XMLoadFloat4(gameInstance->GetCameraPosition()));
            playerTransformCom->SetTransformState(Transform::STATE_LOOK, XMLoadFloat4(gameInstance->GetCameraState(Engine::CAMERA_STATE::LOOK)));
            playerTransformCom->SetTransformState(Transform::STATE_UP, XMLoadFloat4(gameInstance->GetCameraState(Engine::CAMERA_STATE::UP)));
            playerTransformCom->SetTransformState(Transform::STATE_RIGHT, XMLoadFloat4(gameInstance->GetCameraState(Engine::CAMERA_STATE::RIGHT)));
        }
    }


#endif


}

HRESULT LevelGamePlay::Render()
{


#ifdef _DEBUG
    SetWindowText(g_hWnd, TEXT("게임 플레이 레벨입니다."));
    if (showPlayerCollider && player)
    {
        auto* collider = dynamic_cast<Collider*>(player->GetComponent(TEXT("Com_Collider")));
        if (collider)
            collider->Render(XMVectorSet(0.15f, 0.35f, 1.f, 1.f));
    }


#endif

    return S_OK;
}

HRESULT LevelGamePlay::ReadyLights()
{
    LIGHT_DESC	LightDesc{};


    ZeroMemory(&LightDesc, sizeof LightDesc);

    LightDesc.eType = LIGHT_DESC::TYPE_DIRECTIONAL;
    LightDesc.vDirection = _float4{ 0.6f, -1.f, -0.4f, 0.f };
    LightDesc.vDiffuse = _float4(0.76f, 0.78f, 0.82f, 1.f);
    LightDesc.vAmbient = _float4(0.25f, 0.25f, 0.25f, 1.f);
    LightDesc.vSpecular = _float4(0.04f, 0.04f, 0.04f, 0.f);

    if (FAILED(gameInstance->AddLight(LightDesc)))
        return E_FAIL;


   /* ZeroMemory(&LightDesc, sizeof LightDesc);

    LightDesc.eType = LIGHT_DESC::TYPE_POINT;
    LightDesc.vPosition = _float4(0.f, 3.f, 0.f, 0.f);
    LightDesc.fRange = 3.f;
    LightDesc.vDiffuse = _float4(1.f, 0.f, 0.f, 1.f);
    LightDesc.vAmbient = _float4(0.4f, 0.1f, 0.1f, 1.f);
    LightDesc.vSpecular = LightDesc.vDiffuse;

    if (FAILED(m_pGameInstance->AddLight(LightDesc)))
        return E_FAIL;

    ZeroMemory(&LightDesc, sizeof LightDesc);

    LightDesc.eType = LIGHT_DESC::TYPE_POINT;
    LightDesc.vPosition = _float4(-5.f, 3.f, 0.f, 0.f);
    LightDesc.fRange = 3.f;
    LightDesc.vDiffuse = _float4(0.f, 1.f, 0.f, 1.f);
    LightDesc.vAmbient = _float4(0.1f, 0.4f, 0.1f, 1.f);
    LightDesc.vSpecular = LightDesc.vDiffuse;

    if (FAILED(m_pGameInstance->AddLight(LightDesc)))
        return E_FAIL;*/





    return S_OK;
}

HRESULT LevelGamePlay::ReadyLayerToonSphere(const _wstring& strLayerTag)
{
    GameObject::GAMEOBJECT_DESC desc{};
    desc.strObjectTag = "ToonSphere";
    desc.iLevelIndex = LEVEL_GAMEPLAY;
    desc.bUseSpawnPos = true;
    desc.vSpawnPos = _float3(0.f, 1.5f, 3.f);
    return gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ToonSphere"), LEVEL_GAMEPLAY, strLayerTag, &desc);
}

HRESULT LevelGamePlay::ReadyLayerFromGlobalPlayer(const _wstring& strLayerTag)
{
    ContainerObject::CONTAINER_OBJECT_DESC Desc = {};
    Desc.iNumPartObjects = StateObjectContainer::PARTOBJECT::PART_END;
    Desc.fSpeedPerSec = 5.f;
    Desc.fRotSpeedPerSec = XMConvertToRadians(90.f);
    Desc.strObjectTag = "Player";
    Desc.iLevelIndex = LEVEL_GAMEPLAY;


    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Player"), LEVEL_GAMEPLAY, strLayerTag, &Desc))) return E_FAIL;

    return S_OK;
}

HRESULT LevelGamePlay::ReadyLayerStages(const _wstring& strLayerTag)
{
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GAMEPLAY, TEXT("Prototype_GameObject_Stage01"), LEVEL_GAMEPLAY, strLayerTag)))  return E_FAIL;

    return S_OK;
}

HRESULT LevelGamePlay::ReadyLayerTerrain(const _wstring& strLayerTag)
{
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GAMEPLAY, TEXT("Prototype_GameObject_Terrain"), LEVEL_GAMEPLAY, strLayerTag, nullptr))) return E_FAIL;

    return S_OK;
}

HRESULT LevelGamePlay::ReadyLayerCameraFromGlobalFree(const _wstring& strLayerTag)
{
    CameraFree::CAMERA_FREE_DESC		Desc{};

    Desc.fSpeedPerSec       = 10.f;
    Desc.fRotSpeedPerSec    = XMConvertToRadians(180.f);
    Desc.fMouseSensor       = 0.1f;
    Desc.fFovY              = XMConvertToRadians(60.f);
    Desc.fAspectRatio       = static_cast<_float>(g_iWinSizeX) / g_iWinSizeY;

    // near의 값은 0이 되면 안된다. 0보다큰 값으로 설정해야 원근 투영시 제대로 계산된다. 241128
    Desc.fNear              = 0.1f;
    Desc.fFar               = 1000.f;
    Desc.vEye               = _float3(0.f, 2.f, -7.f);
    Desc.vAt                = _float3(0.f, 0.f, 0.f);
    Desc.iLevelIndex        = LEVEL_GAMEPLAY;


    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Camera_Free"), LEVEL_GAMEPLAY, strLayerTag, &Desc))) return E_FAIL;

    return S_OK;
}

HRESULT LevelGamePlay::ReadyShadowCamera()
{
    gameInstance->SetUpShadowTransformMatrix(Shadow::D3DTS_VIEW, XMMatrixLookAtLH(XMVectorSet(-30.f, 50.f, 20.f, 1.f), XMVectorSet(0.f, 0.f, 0.f, 1.f), XMVectorSet(0.f, 1.f, 0.f, 0.f)));

    gameInstance->SetUpShadowTransformMatrix(Shadow::D3DTS_PROJ, XMMatrixPerspectiveFovLH(XMConvertToRadians(60.f), static_cast<_float>(g_iWinSizeX) / g_iWinSizeY, 0.1f, 1000.f));

    return S_OK;
}

HRESULT LevelGamePlay::ReadyLayerFromGlobalMonsters(const _wstring& strLayerTag)
{
    // if (FAILED(m_pGameInstance->AddGameObjectToLayer(LEVEL_GAMEPLAY, TEXT("Prototype_GameObject_Monster01"), LEVEL_GAMEPLAY, strLayerTag, nullptr))) return E_FAIL;
    // if (FAILED(m_pGameInstance->AddGameObjectToLayer(LEVEL_GAMEPLAY, TEXT("Prototype_GameObject_Monster02"), LEVEL_GAMEPLAY, strLayerTag, nullptr))) return E_FAIL;
    // if (FAILED(m_pGameInstance->AddGameObjectToLayer(LEVEL_GAMEPLAY, TEXT("Prototype_GameObject_Monster03"), LEVEL_GAMEPLAY, strLayerTag, nullptr))) return E_FAIL;
    // if (FAILED(m_pGameInstance->AddGameObjectToLayer(LEVEL_GAMEPLAY, TEXT("Prototype_GameObject_Monster04"), LEVEL_GAMEPLAY, strLayerTag, nullptr))) return E_FAIL;
    // if (FAILED(m_pGameInstance->AddGameObjectToLayer(LEVEL_GAMEPLAY, TEXT("Prototype_GameObject_Monster05"), LEVEL_GAMEPLAY, strLayerTag, nullptr))) return E_FAIL;
    // if (FAILED(m_pGameInstance->AddGameObjectToLayer(LEVEL_GAMEPLAY, TEXT("Prototype_GameObject_Monster06"), LEVEL_GAMEPLAY, strLayerTag, nullptr))) return E_FAIL;

    return S_OK;
}

HRESULT LevelGamePlay::ReadyLayerSkyBox(const _wstring& strLayerTag)
{
    GameObject::GAMEOBJECT_DESC Desc = {};
    Desc.iLevelIndex = LEVEL_GAMEPLAY;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_SkyBox"), LEVEL_GAMEPLAY, strLayerTag, &Desc)))
        return E_FAIL;

    return S_OK;
}

HRESULT LevelGamePlay::ReadyLayerSpawnTriggersFromGlobal(const _wstring& strLayerTag)
{
    // if (FAILED(m_pGameInstance->AddGameObjectToLayer(LEVEL_GAMEPLAY, TEXT("Prototype_GameObject_SpawnTrigger"), LEVEL_GAMEPLAY, strLayerTag, nullptr))) return E_FAIL;

    return S_OK;
}

HRESULT LevelGamePlay::ReadyLayerParticlesFromGlobal(const _wstring& strLayerTag)
{
    // PLAYER GUN FIRE
    {
        GameObject::GAMEOBJECT_DESC Desc = {};
        Desc.strObjectTag = "PlayerGunFire";

        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_PlayerGunFire"), LEVEL_GLOBAL, strLayerTag, &Desc)))
            return E_FAIL;
    }

    // MONSTER HIT
    {
        GameObject::GAMEOBJECT_DESC Desc = {};
        Desc.strObjectTag = "MonsterHit";

        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterHit"), LEVEL_GLOBAL, strLayerTag, &Desc)))
            return E_FAIL;
    }

    return S_OK;
}

HRESULT LevelGamePlay::ReadyLayerParticleWallHitFromGlobal(const _wstring& strLayerTag)
{
    {
        GameObject::GAMEOBJECT_DESC Desc = {};
        Desc.strObjectTag = "WallHit";

        // 30
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_WallHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_WallHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_WallHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_WallHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_WallHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_WallHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_WallHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_WallHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_WallHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_WallHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;

        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_WallHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_WallHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_WallHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_WallHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_WallHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_WallHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_WallHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_WallHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_WallHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_WallHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;

        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_WallHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_WallHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_WallHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_WallHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_WallHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_WallHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_WallHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_WallHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_WallHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_WallHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    }

    return S_OK;
}

HRESULT LevelGamePlay::ReadyLayerParticleMonsterSpawnFromGlobal(const _wstring& strLayerTag)
{
    {
        GameObject::GAMEOBJECT_DESC Desc = {};
        Desc.strObjectTag = "ParticleMonsterSpawn";

        // 20
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterSpawn"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterSpawn"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterSpawn"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterSpawn"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterSpawn"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterSpawn"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterSpawn"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterSpawn"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterSpawn"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterSpawn"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;

        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterSpawn"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterSpawn"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterSpawn"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterSpawn"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterSpawn"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterSpawn"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterSpawn"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterSpawn"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterSpawn"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterSpawn"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    }

    return S_OK;
}

HRESULT LevelGamePlay::ReadyLayerParticleMonsterHitFromGlobal(const _wstring& strLayerTag)
{
    {
        GameObject::GAMEOBJECT_DESC Desc = {};
        Desc.strObjectTag = "ParticleMonsterHit";

        // 30
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;

        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;

        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;

    }

    return S_OK;
}

HRESULT LevelGamePlay::ReadyLayerParticleProjectileHitFromGlobal(const _wstring& strLayerTag)
{
    GameObject::GAMEOBJECT_DESC Desc = {};
    Desc.strObjectTag = "ParticleProjectileHit";

    // 50
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_ProjectileHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_ProjectileHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_ProjectileHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_ProjectileHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_ProjectileHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_ProjectileHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_ProjectileHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_ProjectileHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_ProjectileHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_ProjectileHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;

    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_ProjectileHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_ProjectileHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_ProjectileHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_ProjectileHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_ProjectileHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_ProjectileHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_ProjectileHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_ProjectileHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_ProjectileHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_ProjectileHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;

    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_ProjectileHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_ProjectileHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_ProjectileHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_ProjectileHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_ProjectileHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_ProjectileHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_ProjectileHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_ProjectileHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_ProjectileHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_ProjectileHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;

    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_ProjectileHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_ProjectileHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_ProjectileHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_ProjectileHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_ProjectileHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_ProjectileHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_ProjectileHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_ProjectileHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_ProjectileHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_ProjectileHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;

    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_ProjectileHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_ProjectileHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_ProjectileHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_ProjectileHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_ProjectileHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_ProjectileHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_ProjectileHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_ProjectileHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_ProjectileHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_ProjectileHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;

    return S_OK;
}

HRESULT LevelGamePlay::ReadyLayerParticleBossRockFromBlobal(const _wstring& strLayerTag)
{
    GameObject::GAMEOBJECT_DESC Desc = {};
    Desc.strObjectTag = "ParticleBossRock";

    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_BossRock"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    return S_OK;
}

HRESULT LevelGamePlay::ReadyLayerParticleBossRockDustFromBlobal(const _wstring& strLayerTag)
{
    GameObject::GAMEOBJECT_DESC Desc = {};
    Desc.strObjectTag = "ParticleBossRockDust";

    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_BossRockDust"), LEVEL_GLOBAL, strLayerTag, &Desc)))
        return E_FAIL;

    return S_OK;
}

HRESULT LevelGamePlay::ReadyLayerParticleBossRockColFromBlobal(const _wstring& strLayerTag)
{
    GameObject::GAMEOBJECT_DESC Desc = {};
    Desc.strObjectTag = "ParticleBossRockCol";

    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_BossRockCol"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;

    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_BossRockCol"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_BossRockCol"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_BossRockCol"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_BossRockCol"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_BossRockCol"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_BossRockCol"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_BossRockCol"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_BossRockCol"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_BossRockCol"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_BossRockCol"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;


    return S_OK;
}

HRESULT LevelGamePlay::ReadyLayerParticleBossRockColDustFromBlobal(const _wstring& strLayerTag)
{
    GameObject::GAMEOBJECT_DESC Desc = {};
    Desc.strObjectTag = "ParticleBossRockColDust";

    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_BossRockColDust"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;

    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_BossRockColDust"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_BossRockColDust"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_BossRockColDust"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_BossRockColDust"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_BossRockColDust"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_BossRockColDust"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_BossRockColDust"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_BossRockColDust"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_BossRockColDust"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_BossRockColDust"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;


    return S_OK;
}

HRESULT LevelGamePlay::ReadyLayerParticleBossRockColDustLightingFromBlobal(const _wstring& strLayerTag)
{
    GameObject::GAMEOBJECT_DESC Desc = {};
    Desc.strObjectTag = "ParticleBossRockColDustLighting";

    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_BossRockColDustLighting"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;

    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_BossRockColDustLighting"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_BossRockColDustLighting"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_BossRockColDustLighting"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_BossRockColDustLighting"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_BossRockColDustLighting"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_BossRockColDustLighting"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_BossRockColDustLighting"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_BossRockColDustLighting"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_BossRockColDustLighting"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_BossRockColDustLighting"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;


    return S_OK;
}

HRESULT LevelGamePlay::ReadyLayerParticleBossSmashFromBlobal(const _wstring& strLayerTag)
{
    GameObject::GAMEOBJECT_DESC Desc = {};
    Desc.strObjectTag = "ParticleBossSmash";

    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_BossSmash"), LEVEL_GLOBAL, strLayerTag, &Desc)))
        return E_FAIL;

    return S_OK;
}

HRESULT LevelGamePlay::ReadyLayerParticleBossSmashDustFromBlobal(const _wstring& strLayerTag)
{
    GameObject::GAMEOBJECT_DESC Desc = {};
    Desc.strObjectTag = "ParticleBossSmashDust";

    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_BossSmashDust"), LEVEL_GLOBAL, strLayerTag, &Desc)))
        return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_BossSmashDust"), LEVEL_GLOBAL, strLayerTag, &Desc)))
        return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_BossSmashDust"), LEVEL_GLOBAL, strLayerTag, &Desc)))
        return E_FAIL;

    return S_OK;
}

HRESULT LevelGamePlay::ReadyLayerParticleBossWalkFromBlobal(const _wstring& strLayerTag)
{
    GameObject::GAMEOBJECT_DESC Desc = {};
    Desc.strObjectTag = "ParticleBossWalk";

    // 10개
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_BossWalk"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;

    return S_OK;
}

HRESULT LevelGamePlay::ReadyLayerParticleMonsterDeadFromBlobal(const _wstring& strLayerTag)
{
    GameObject::GAMEOBJECT_DESC Desc = {};
    Desc.strObjectTag = "ParticleMonsterDead";

    // 10개
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterDead"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterDead"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterDead"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterDead"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterDead"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterDead"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterDead"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterDead"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterDead"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterDead"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;

    return S_OK;
}

HRESULT LevelGamePlay::ReadyLayerParticleFollowLightingDustFromBlobal(const _wstring& strLayerTag)
{
    GameObject::GAMEOBJECT_DESC Desc = {};
    Desc.strObjectTag = "ParticleFollowLightingDust";

    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_FollowLightingDust"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_FollowLightingDust"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_FollowLightingDust"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_FollowLightingDust"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_FollowLightingDust"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_FollowLightingDust"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_FollowLightingDust"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_FollowLightingDust"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_FollowLightingDust"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_FollowLightingDust"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_FollowLightingDust"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_FollowLightingDust"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_FollowLightingDust"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_FollowLightingDust"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_FollowLightingDust"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_FollowLightingDust"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_FollowLightingDust"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_FollowLightingDust"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_FollowLightingDust"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_FollowLightingDust"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;

    return S_OK;
}

HRESULT LevelGamePlay::ReadyLayerParticleMonsterChase(const _wstring& strLayerTag)
{
    GameObject::GAMEOBJECT_DESC Desc = {};
    Desc.strObjectTag = "ParticleMonsterChase";

    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterChase"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterChase"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterChase"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterChase"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterChase"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterChase"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterChase"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterChase"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterChase"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterChase"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterChase"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterChase"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterChase"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterChase"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterChase"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterChase"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterChase"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterChase"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterChase"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterChase"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterChase"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterChase"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterChase"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterChase"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterChase"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterChase"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterChase"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterChase"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterChase"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterChase"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;

    return S_OK;
}

HRESULT LevelGamePlay::ReadyLayerEffectProjectileWallHitFromGlobal(const _wstring& strLayerTag)
{
    Effect::EFFECT_DESC Desc = {};
    Desc.bUseFrameEffect = false;
    Desc.fMaxLifeTime = 0.3f;
    Desc.strObjectTag = "EffectProjectileWallHit";
    Desc.fSpeedPerSec = 0.f;
    Desc.fRotSpeedPerSec = 0.f;
    Desc.bUseSpawnPos = false;
    Desc.iLevelIndex = LEVEL_GLOBAL;

    // 30
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHit"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHit"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHit"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHit"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHit"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHit"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHit"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHit"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHit"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHit"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;

    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHit"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHit"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHit"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHit"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHit"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHit"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHit"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHit"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHit"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHit"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;

    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHit"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHit"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHit"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHit"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHit"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHit"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHit"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHit"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHit"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHit"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;


    return S_OK;
}

HRESULT LevelGamePlay::ReadyLayerEffectProjectileWallHitFrontFromGlobal(const _wstring& strLayerTag)
{
    {
        Effect::EFFECT_DESC Desc = {};
        Desc.bUseFrameEffect = false;
        Desc.fMaxLifeTime = 0.3f;
        Desc.strObjectTag = "EffectProjectileWallHitFront";
        Desc.fSpeedPerSec = 0.f;
        Desc.fRotSpeedPerSec = 0.f;
        Desc.bUseSpawnPos = false;
        Desc.iLevelIndex = LEVEL_GLOBAL;

        // 30
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHitFront"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHitFront"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHitFront"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHitFront"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHitFront"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHitFront"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHitFront"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHitFront"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHitFront"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHitFront"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;

        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHitFront"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHitFront"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHitFront"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHitFront"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHitFront"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHitFront"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHitFront"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHitFront"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHitFront"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHitFront"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;

        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHitFront"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHitFront"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHitFront"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHitFront"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHitFront"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHitFront"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHitFront"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHitFront"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHitFront"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHitFront"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    }

    return S_OK;
}

HRESULT LevelGamePlay::ReadyLayerEffectProjectileWallHitSpotFromGlobal(const _wstring& strLayerTag)
{
    Effect::EFFECT_DESC Desc = {};
    Desc.bUseFrameEffect = false;
    Desc.fMaxLifeTime = 1.5f;
    Desc.strObjectTag = "EffectProjectileWallHitSpot";
    Desc.fSpeedPerSec = 0.f;
    Desc.fRotSpeedPerSec = 0.f;
    Desc.bUseSpawnPos = false;
    Desc.iLevelIndex = LEVEL_GLOBAL;

    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHitSpot"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHitSpot"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHitSpot"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHitSpot"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHitSpot"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHitSpot"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHitSpot"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHitSpot"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHitSpot"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHitSpot"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;

    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHitSpot"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHitSpot"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHitSpot"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHitSpot"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHitSpot"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHitSpot"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHitSpot"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHitSpot"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHitSpot"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHitSpot"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;

    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHitSpot"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHitSpot"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHitSpot"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHitSpot"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHitSpot"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHitSpot"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHitSpot"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHitSpot"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHitSpot"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHitSpot"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;

    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHitSpot"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHitSpot"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHitSpot"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHitSpot"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHitSpot"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHitSpot"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHitSpot"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHitSpot"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHitSpot"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHitSpot"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;

    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHitSpot"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHitSpot"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHitSpot"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHitSpot"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHitSpot"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHitSpot"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHitSpot"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHitSpot"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHitSpot"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHitSpot"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;



    return S_OK;
}

HRESULT LevelGamePlay::ReadyLayerEffectProjectileMonsterHitFromGlobal(const _wstring& strLayerTag)
{
    Effect::EFFECT_DESC Desc = {};
    Desc.bUseFrameEffect = false;
    Desc.fMaxLifeTime = 0.25f;
    Desc.strObjectTag = "EffectProjectileMonsterHit";
    Desc.fSpeedPerSec = 0.f;
    Desc.fRotSpeedPerSec = 0.f;
    Desc.bUseSpawnPos = false;
    Desc.iLevelIndex = LEVEL_GLOBAL;

    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileMonsterHit"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileMonsterHit"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileMonsterHit"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileMonsterHit"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileMonsterHit"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileMonsterHit"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileMonsterHit"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileMonsterHit"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileMonsterHit"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileMonsterHit"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;

    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileMonsterHit"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileMonsterHit"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileMonsterHit"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileMonsterHit"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileMonsterHit"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileMonsterHit"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileMonsterHit"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileMonsterHit"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileMonsterHit"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileMonsterHit"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;

    return S_OK;
}

HRESULT LevelGamePlay::ReadyLayerEffectBulletFromGlobal(const _wstring& strLayerTag)
{
    Effect::EFFECT_DESC Desc = {};
    Desc.bUseFrameEffect = false;
    Desc.fMaxLifeTime = 5.f;
    Desc.strObjectTag = "EffectBullet";
    Desc.fSpeedPerSec = 80.f;
    Desc.fRotSpeedPerSec = 0.f;
    Desc.bUseSpawnPos = false;
    Desc.iLevelIndex = LEVEL_GLOBAL;

    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Bullet"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Bullet"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Bullet"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Bullet"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Bullet"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Bullet"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Bullet"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Bullet"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Bullet"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Bullet"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;


    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Bullet"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Bullet"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Bullet"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Bullet"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Bullet"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Bullet"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Bullet"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Bullet"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Bullet"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Bullet"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;


    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Bullet"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Bullet"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Bullet"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Bullet"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Bullet"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Bullet"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Bullet"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Bullet"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Bullet"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Bullet"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;


    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Bullet"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Bullet"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Bullet"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Bullet"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Bullet"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Bullet"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Bullet"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Bullet"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Bullet"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Bullet"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;


    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Bullet"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Bullet"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Bullet"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Bullet"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Bullet"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Bullet"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Bullet"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Bullet"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Bullet"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Bullet"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;

    return S_OK;
}

HRESULT LevelGamePlay::ReadyLayerEffectBulletTrailFromGlobal(const _wstring& strLayerTag)
{
    Effect::EFFECT_DESC Desc = {};
    Desc.bUseFrameEffect = false;
    Desc.fMaxLifeTime = 5.f;
    Desc.strObjectTag = "EffectBulletTrail";
    Desc.fSpeedPerSec = 60.f;
    Desc.fRotSpeedPerSec = 0.f;
    Desc.bUseSpawnPos = false;
    Desc.iLevelIndex = LEVEL_GLOBAL;

    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_BulletTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_BulletTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_BulletTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_BulletTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_BulletTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_BulletTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_BulletTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_BulletTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_BulletTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_BulletTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;

    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_BulletTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_BulletTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_BulletTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_BulletTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_BulletTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_BulletTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_BulletTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_BulletTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_BulletTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_BulletTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;

    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_BulletTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_BulletTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_BulletTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_BulletTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_BulletTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_BulletTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_BulletTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_BulletTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_BulletTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_BulletTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;

    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_BulletTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_BulletTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_BulletTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_BulletTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_BulletTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_BulletTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_BulletTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_BulletTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_BulletTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_BulletTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;

    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_BulletTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_BulletTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_BulletTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_BulletTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_BulletTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_BulletTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_BulletTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_BulletTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_BulletTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_BulletTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;


    return S_OK;
}

HRESULT LevelGamePlay::ReadyLayerEffectBossRockAlertFromGlobal(const _wstring& strLayerTag)
{
    Effect::EFFECT_DESC Desc = {};
    Desc.bUseFrameEffect = false;
    Desc.fMaxLifeTime = 3.5f;
    Desc.strObjectTag = "EffectBossRockAlert";
    Desc.fSpeedPerSec = 0.f;
    Desc.fRotSpeedPerSec = 0.f;
    Desc.bUseSpawnPos = false;
    Desc.iLevelIndex = LEVEL_GLOBAL;

    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_BossRockAlert"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_BossRockAlert"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_BossRockAlert"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;

    return S_OK;
}

HRESULT LevelGamePlay::ReadyLayerEffectBossRockAlertFinalFromGlobal(const _wstring& strLayerTag)
{
    Effect::EFFECT_DESC Desc = {};
    Desc.bUseFrameEffect = false;
    Desc.fMaxLifeTime = 3.5f;
    Desc.strObjectTag = "EffectBossRockAlertFinal";
    Desc.fSpeedPerSec = 0.f;
    Desc.fRotSpeedPerSec = 0.f;
    Desc.bUseSpawnPos = false;
    Desc.iLevelIndex = LEVEL_GLOBAL;

    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_BossRockAlertFinal"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_BossRockAlertFinal"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_BossRockAlertFinal"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;

    return S_OK;
}

HRESULT LevelGamePlay::ReadyLayerEffectFollowLightingFromGlobal(const _wstring& strLayerTag)
{
    Effect::EFFECT_DESC Desc = {};
    Desc.bUseFrameEffect = false;
    Desc.fMaxLifeTime = 1.5f;
    Desc.strObjectTag = "EffectFollowLighting";
    Desc.fSpeedPerSec = 0.f;
    Desc.fRotSpeedPerSec = 0.f;
    Desc.bUseSpawnPos = false;
    Desc.iLevelIndex = LEVEL_GLOBAL;

    // 20개
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_FollowLighting"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_FollowLighting"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_FollowLighting"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_FollowLighting"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_FollowLighting"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_FollowLighting"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_FollowLighting"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_FollowLighting"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_FollowLighting"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_FollowLighting"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_FollowLighting"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_FollowLighting"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_FollowLighting"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_FollowLighting"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_FollowLighting"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_FollowLighting"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_FollowLighting"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_FollowLighting"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_FollowLighting"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_FollowLighting"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;

    return S_OK;
}

HRESULT LevelGamePlay::ReadyLayerEffectTrail(const _wstring& strLayerTag)
{
    Effect::EFFECT_DESC Desc = {};
    Desc.bUseFrameEffect = false;
    Desc.fMaxLifeTime = 1.5f;
    Desc.strObjectTag = "EffectTestTrail";
    Desc.fSpeedPerSec = 0.f;
    Desc.fRotSpeedPerSec = 0.f;
    Desc.bUseSpawnPos = false;
    Desc.iLevelIndex = LEVEL_GLOBAL;

    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_TestTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;

    return S_OK;
}

HRESULT LevelGamePlay::ReadyLayerEffectSwordTrail(const _wstring& strLayerTag)
{
    Effect::EFFECT_DESC Desc = {};
    Desc.bUseFrameEffect = false;
    Desc.fMaxLifeTime = 0.5f;
    Desc.strObjectTag = "EffectSwordTrail";
    Desc.fSpeedPerSec = 0.f;
    Desc.fRotSpeedPerSec = 0.f;
    Desc.bUseSpawnPos = false;
    Desc.iLevelIndex = LEVEL_GLOBAL;

    // Sword
    {
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_SwordTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_SwordTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_SwordTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_SwordTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_SwordTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_SwordTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_SwordTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_SwordTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_SwordTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_SwordTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    }

    return S_OK;
}

HRESULT LevelGamePlay::ReadyLayerEffectPiercingTrail(const _wstring& strLayerTag)
{
    Effect::EFFECT_DESC Desc = {};
    Desc.bUseFrameEffect = false;
    Desc.fMaxLifeTime = 0.5f;
    Desc.strObjectTag = "EffectPiercingTrail";
    Desc.fSpeedPerSec = 0.f;
    Desc.fRotSpeedPerSec = 0.f;
    Desc.bUseSpawnPos = false;
    Desc.iLevelIndex = LEVEL_GLOBAL;


    {
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_PiercingTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_PiercingTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_PiercingTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_PiercingTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_PiercingTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_PiercingTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_PiercingTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_PiercingTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_PiercingTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_PiercingTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;

    }

    return S_OK;
}

HRESULT LevelGamePlay::ReadyLayerEffectPiercingSwingTrail(const _wstring& strLayerTag)
{
    Effect::EFFECT_DESC Desc = {};
    Desc.bUseFrameEffect = false;
    Desc.fMaxLifeTime = 3.f;
    Desc.strObjectTag = "EffectPiercingSwingTrail";
    Desc.fSpeedPerSec = 0.f;
    Desc.fRotSpeedPerSec = 0.f;
    Desc.bUseSpawnPos = false;
    Desc.iLevelIndex = LEVEL_GLOBAL;

    {
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_PiercingSwingTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_PiercingSwingTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_PiercingSwingTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_PiercingSwingTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_PiercingSwingTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_PiercingSwingTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_PiercingSwingTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_PiercingSwingTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_PiercingSwingTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_PiercingSwingTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    }

    return S_OK;
}

HRESULT LevelGamePlay::ReadyLayerEffectChaseTrail(const _wstring& strLayerTag)
{
    /*CEffect::EFFECT_DESC Desc = {};
    Desc.bUseFrameEffect = false;
    Desc.fMaxLifeTime = 1.5f;
    Desc.strObjectTag = "EffectChaseTrail";
    Desc.fSpeedPerSec = 0.f;
    Desc.fRotSpeedPerSec = 0.f;
    Desc.bUseSpawnPos = false;
    Desc.iLevelIndex = LEVEL_GLOBAL;

    {
        if (FAILED(m_pGameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ChaseTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(m_pGameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ChaseTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(m_pGameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ChaseTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(m_pGameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ChaseTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(m_pGameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ChaseTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(m_pGameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ChaseTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(m_pGameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ChaseTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(m_pGameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ChaseTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(m_pGameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ChaseTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
        if (FAILED(m_pGameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ChaseTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    }*/


    return S_OK;
}

HRESULT LevelGamePlay::ReadyLayerEffectBossEye(const _wstring& starLayerTag)
{
    Effect::EFFECT_DESC Desc = {};
    Desc.bUseFrameEffect = false;
    Desc.fMaxLifeTime = 999999.f;
    Desc.strObjectTag = "EffectBossEyeTrail";
    Desc.fSpeedPerSec = 0.f;
    Desc.fRotSpeedPerSec = 0.f;
    Desc.bUseSpawnPos = false;
    Desc.iLevelIndex = LEVEL_GLOBAL;

    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_BossEyeTrail"), Desc.iLevelIndex, starLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_BossEyeTrail"), Desc.iLevelIndex, starLayerTag, &Desc))) return E_FAIL;

    return S_OK;
}

HRESULT LevelGamePlay::ReadyLayerEffectMonster03Fire(const _wstring& strLayerTag)
{
    Effect::EFFECT_DESC Desc = {};
    Desc.bUseFrameEffect = false;
    Desc.fMaxLifeTime = 0.3f;
    Desc.strObjectTag = "EffectMonster03Fire";
    Desc.fSpeedPerSec = 0.f;
    Desc.fRotSpeedPerSec = 0.f;
    Desc.bUseSpawnPos = false;
    Desc.iLevelIndex = LEVEL_GLOBAL;

    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Monster03Fire"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Monster03Fire"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Monster03Fire"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Monster03Fire"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Monster03Fire"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;

    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Monster03Fire"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Monster03Fire"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Monster03Fire"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Monster03Fire"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Monster03Fire"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;

    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Monster03Fire"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Monster03Fire"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Monster03Fire"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Monster03Fire"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Monster03Fire"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;

    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Monster03Fire"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Monster03Fire"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Monster03Fire"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Monster03Fire"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Monster03Fire"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;


    return S_OK;
}

HRESULT LevelGamePlay::ReadyLayerEffectMonster04Fire(const _wstring& strLayerTag)
{
    Effect::EFFECT_DESC Desc = {};
    Desc.bUseFrameEffect = false;
    Desc.fMaxLifeTime = 0.2f;
    Desc.strObjectTag = "EffectMonster04Fire";
    Desc.fSpeedPerSec = 0.f;
    Desc.fRotSpeedPerSec = 0.f;
    Desc.bUseSpawnPos = false;
    Desc.iLevelIndex = LEVEL_GLOBAL;

    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Monster04Fire"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Monster04Fire"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Monster04Fire"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Monster04Fire"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Monster04Fire"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;

    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Monster04Fire"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Monster04Fire"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Monster04Fire"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Monster04Fire"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Monster04Fire"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;


    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Monster04Fire"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Monster04Fire"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Monster04Fire"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Monster04Fire"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Monster04Fire"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;


    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Monster04Fire"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Monster04Fire"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Monster04Fire"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Monster04Fire"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Monster04Fire"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;

    return S_OK;
}

HRESULT LevelGamePlay::ReadyLayerEffectPlayer01Trail(const _wstring& strLayerTag)
{
    ProjectileTrail::PROJECTILE_TRAIL_DESC  Desc = {};
    Desc.bUseFrameEffect = false;
    Desc.fMaxLifeTime = 2.f;
    Desc.strObjectTag = "EffectPlayer01Trail";
    Desc.fSpeedPerSec = 0.f;
    Desc.fRotSpeedPerSec = 0.f;
    Desc.bUseSpawnPos = false;
    Desc.iLevelIndex = LEVEL_GLOBAL;
    Desc.eTrailType = PROJECTILE_TRAIL_TYPE::PLAYER01;


    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;

    return S_OK;
}

HRESULT LevelGamePlay::ReadyLayerEffectPlayer02Trail(const _wstring& strLayerTag)
{
    ProjectileTrail::PROJECTILE_TRAIL_DESC  Desc = {};
    Desc.bUseFrameEffect = false;
    Desc.fMaxLifeTime = 2.f;
    Desc.strObjectTag = "EffectPlayer02Trail";
    Desc.fSpeedPerSec = 0.f;
    Desc.fRotSpeedPerSec = 0.f;
    Desc.bUseSpawnPos = false;
    Desc.iLevelIndex = LEVEL_GLOBAL;
    Desc.eTrailType = PROJECTILE_TRAIL_TYPE::PLAYER02;

    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;

    return S_OK;
}

HRESULT LevelGamePlay::ReadyLayerEffectPlayer03Trail(const _wstring& strLayerTag)
{
    ProjectileTrail::PROJECTILE_TRAIL_DESC  Desc = {};
    Desc.bUseFrameEffect = false;
    Desc.fMaxLifeTime = 2.f;
    Desc.strObjectTag = "EffectPlayer03Trail";
    Desc.fSpeedPerSec = 0.f;
    Desc.fRotSpeedPerSec = 0.f;
    Desc.bUseSpawnPos = false;
    Desc.iLevelIndex = LEVEL_GLOBAL;
    Desc.eTrailType = PROJECTILE_TRAIL_TYPE::PLAYER03;

    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;

    return S_OK;
}

HRESULT LevelGamePlay::ReadyLayerEffectPlayer04Trail(const _wstring& strLayerTag)
{
    ProjectileTrail::PROJECTILE_TRAIL_DESC  Desc = {};
    Desc.bUseFrameEffect = false;
    Desc.fMaxLifeTime = 2.f;
    Desc.strObjectTag = "EffectPlayer04Trail";
    Desc.fSpeedPerSec = 0.f;
    Desc.fRotSpeedPerSec = 0.f;
    Desc.bUseSpawnPos = false;
    Desc.iLevelIndex = LEVEL_GLOBAL;
    Desc.eTrailType = PROJECTILE_TRAIL_TYPE::PLAYER04;

    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;

    return S_OK;
}

HRESULT LevelGamePlay::ReadyLayerEffectMonster03Trail(const _wstring& strLayerTag)
{
    ProjectileTrail::PROJECTILE_TRAIL_DESC  Desc = {};
    Desc.bUseFrameEffect = false;
    Desc.fMaxLifeTime = 2.f;
    Desc.strObjectTag = "EffectMonster03Trail";
    Desc.fSpeedPerSec = 0.f;
    Desc.fRotSpeedPerSec = 0.f;
    Desc.bUseSpawnPos = false;
    Desc.iLevelIndex = LEVEL_GLOBAL;

    Desc.eTrailType = PROJECTILE_TRAIL_TYPE::MONSTER03;

    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;

    return S_OK;
}

HRESULT LevelGamePlay::ReadyLayerEffectMonster04Trail(const _wstring& strLayerTag)
{
    ProjectileTrail::PROJECTILE_TRAIL_DESC  Desc = {};
    Desc.bUseFrameEffect = false;
    Desc.fMaxLifeTime = 2.f;
    Desc.strObjectTag = "EffectMonster04Trail";
    Desc.fSpeedPerSec = 0.f;
    Desc.fRotSpeedPerSec = 0.f;
    Desc.bUseSpawnPos = false;
    Desc.iLevelIndex = LEVEL_GLOBAL;
    Desc.eTrailType = PROJECTILE_TRAIL_TYPE::MONSTER04;

    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;

    return S_OK;
}

HRESULT LevelGamePlay::ReadyLayerEffectPlayer01muzzle(const _wstring& strLayerTag)
{
    EffectMuzzle::MUZZLE_EFFECT_DESC Desc = {};
    Desc.bUseFrameEffect = false;
    Desc.fMaxLifeTime = 0.1f;
    Desc.strObjectTag = "EffectMuzzlePlayer01";
    Desc.fSpeedPerSec = 0.f;
    Desc.fRotSpeedPerSec = 0.f;
    Desc.bUseSpawnPos = false;
    Desc.iLevelIndex = LEVEL_GLOBAL;
    Desc.eMuzzleType = MUZZLE_EFFECT_TYPE::PLAYER01;

    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Muzzle"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Muzzle"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Muzzle"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Muzzle"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Muzzle"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;

    return S_OK;
}

HRESULT LevelGamePlay::ReadyLayerEffectPlayer02muzzle(const _wstring& strLayerTag)
{
    EffectMuzzle::MUZZLE_EFFECT_DESC Desc = {};
    Desc.bUseFrameEffect = false;
    Desc.fMaxLifeTime = 0.1f;
    Desc.strObjectTag = "EffectMuzzlePlayer02";
    Desc.fSpeedPerSec = 0.f;
    Desc.fRotSpeedPerSec = 0.f;
    Desc.bUseSpawnPos = false;
    Desc.iLevelIndex = LEVEL_GLOBAL;
    Desc.eMuzzleType = MUZZLE_EFFECT_TYPE::PLAYER02;

    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Muzzle"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Muzzle"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Muzzle"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Muzzle"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Muzzle"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;

    return S_OK;
}

HRESULT LevelGamePlay::ReadyLayerEffectPlayer03muzzle(const _wstring& strLayerTag)
{
    EffectMuzzle::MUZZLE_EFFECT_DESC Desc = {};
    Desc.bUseFrameEffect = false;
    Desc.fMaxLifeTime = 0.1f;
    Desc.strObjectTag = "EffectMuzzlePlayer03";
    Desc.fSpeedPerSec = 0.f;
    Desc.fRotSpeedPerSec = 0.f;
    Desc.bUseSpawnPos = false;
    Desc.iLevelIndex = LEVEL_GLOBAL;
    Desc.eMuzzleType = MUZZLE_EFFECT_TYPE::PLAYER03;

    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Muzzle"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Muzzle"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Muzzle"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Muzzle"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Muzzle"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;

    return S_OK;
}

HRESULT LevelGamePlay::ReadyLayerEffectPlayer04muzzle(const _wstring& strLayerTag)
{
    EffectMuzzle::MUZZLE_EFFECT_DESC Desc = {};
    Desc.bUseFrameEffect = false;
    Desc.fMaxLifeTime = 0.1f;
    Desc.strObjectTag = "EffectMuzzlePlayer04";
    Desc.fSpeedPerSec = 0.f;
    Desc.fRotSpeedPerSec = 0.f;
    Desc.bUseSpawnPos = false;
    Desc.iLevelIndex = LEVEL_GLOBAL;
    Desc.eMuzzleType = MUZZLE_EFFECT_TYPE::PLAYER04;

    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Muzzle"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Muzzle"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Muzzle"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Muzzle"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Muzzle"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;

    return S_OK;
}

HRESULT LevelGamePlay::ReadyLayerEffectBulletHit03(const _wstring& strLayerTag)
{
    BulletHit::BULLET_HIT_DESC  Desc = {};
    Desc.bUseFrameEffect = false;
    Desc.fMaxLifeTime = 0.3f;
    Desc.strObjectTag = "EffectBulletHit03";
    Desc.fSpeedPerSec = 0.f;
    Desc.fRotSpeedPerSec = 0.f;
    Desc.bUseSpawnPos = false;
    Desc.iLevelIndex = LEVEL_GLOBAL;
    Desc.eHitType = BULLET_HIT_TYPE::PLAYER03;

    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_BulletHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_BulletHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_BulletHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_BulletHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_BulletHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;


    return S_OK;
}

HRESULT LevelGamePlay::ReadyLayerEffectBulletHit04(const _wstring& strLayerTag)
{
    BulletHit::BULLET_HIT_DESC  Desc = {};
    Desc.bUseFrameEffect = false;
    Desc.fMaxLifeTime = 0.20f;
    Desc.strObjectTag = "EffectBulletHit04";
    Desc.fSpeedPerSec = 0.f;
    Desc.fRotSpeedPerSec = 0.f;
    Desc.bUseSpawnPos = false;
    Desc.iLevelIndex = LEVEL_GLOBAL;
    Desc.eHitType = BULLET_HIT_TYPE::PLAYER04;

    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_BulletHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_BulletHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_BulletHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_BulletHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_BulletHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_BulletHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_BulletHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_BulletHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_BulletHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_BulletHit"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;


    return S_OK;
}

HRESULT LevelGamePlay::ReadyLayerEffectCircle1004(const _wstring& strLayerTag)
{

    Effect::EFFECT_DESC Desc = {};
    Desc.bUseFrameEffect = false;
    Desc.fMaxLifeTime = 0.25f;
    Desc.strObjectTag = "EffectCircle1004";
    Desc.fSpeedPerSec = 0.f;
    Desc.fRotSpeedPerSec = 0.f;
    Desc.bUseSpawnPos = false;
    Desc.iLevelIndex = LEVEL_GLOBAL;

    // 20개
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Circle1004"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Circle1004"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Circle1004"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Circle1004"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Circle1004"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Circle1004"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Circle1004"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Circle1004"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Circle1004"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Circle1004"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Circle1004"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Circle1004"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Circle1004"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Circle1004"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Circle1004"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Circle1004"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Circle1004"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Circle1004"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Circle1004"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Circle1004"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;

    return S_OK;
}

HRESULT LevelGamePlay::ReadyLayerEffectHit1004(const _wstring& strLayerTag)
{
    Effect::EFFECT_DESC Desc = {};
    Desc.bUseFrameEffect = false;
    Desc.fMaxLifeTime = 0.25f;
    Desc.strObjectTag = "EffectHit1004";
    Desc.fSpeedPerSec = 0.f;
    Desc.fRotSpeedPerSec = 0.f;
    Desc.bUseSpawnPos = false;
    Desc.iLevelIndex = LEVEL_GLOBAL;

    // 20개
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Hit1004"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Hit1004"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Hit1004"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Hit1004"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Hit1004"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Hit1004"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Hit1004"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Hit1004"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Hit1004"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Hit1004"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Hit1004"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Hit1004"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Hit1004"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Hit1004"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Hit1004"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Hit1004"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Hit1004"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Hit1004"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Hit1004"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Hit1004"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;

    return S_OK;
}

HRESULT LevelGamePlay::ReadyLayerEffectSphere(const _wstring& strLayerTag)
{
    Effect::EFFECT_DESC Desc = {};
    Desc.bUseFrameEffect = false;
    Desc.fMaxLifeTime = 0.25f;
    Desc.strObjectTag = "EffectSphere1004";
    Desc.fSpeedPerSec = 0.f;
    Desc.fRotSpeedPerSec = 0.f;
    Desc.bUseSpawnPos = false;
    Desc.iLevelIndex = LEVEL_GLOBAL;

    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_EffectSphere1004"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_EffectSphere1004"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_EffectSphere1004"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_EffectSphere1004"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_EffectSphere1004"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_EffectSphere1004"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_EffectSphere1004"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_EffectSphere1004"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_EffectSphere1004"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;
    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_EffectSphere1004"), Desc.iLevelIndex, strLayerTag, &Desc))) return E_FAIL;



    return S_OK;
}

HRESULT LevelGamePlay::ReadyLayerEffectDoor(const _wstring& strLayerTag)
{
    Effect::EFFECT_DESC Desc = {};
    Desc.bUseFrameEffect = false;
    Desc.fMaxLifeTime = 2.f;
    Desc.strObjectTag = "EffectDoor";
    Desc.fSpeedPerSec = 0.f;
    Desc.fRotSpeedPerSec = 0.f;
    Desc.bUseSpawnPos = false;
    Desc.iLevelIndex = LEVEL_GLOBAL;

    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_EffectDoor"), Desc.iLevelIndex, strLayerTag, &Desc)))
        return E_FAIL;

    return S_OK;
}

HRESULT LevelGamePlay::ReadyLayerEffectRoarNoise(const _wstring& strLayerTag)
{
    Effect::EFFECT_DESC Desc = {};
    Desc.bUseFrameEffect = false;
    Desc.fMaxLifeTime = 1.75f;
    Desc.strObjectTag = "EffectRoarNoise";
    Desc.fSpeedPerSec = 0.f;
    Desc.fRotSpeedPerSec = 0.f;
    Desc.bUseSpawnPos = false;
    Desc.iLevelIndex = LEVEL_GLOBAL;

    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_RoarNoise"), Desc.iLevelIndex, strLayerTag, &Desc)))
        return E_FAIL;

    return S_OK;
}

HRESULT LevelGamePlay::ReadyLayerProjectilesFromGlobal(const _wstring& strLayerTag)
{
    // if (FAILED(m_pGameInstance->AddGameObjectToLayer(LEVEL_GAMEPLAY, TEXT("Prototype_GameObject_PlayerBullet"), LEVEL_GAMEPLAY, strLayerTag, nullptr))) return E_FAIL;

    return S_OK;
}

HRESULT LevelGamePlay::ReadyManagers()
{
    if (FAILED(ParticleManager::GetInstance()->Initialize()))
        return E_FAIL;

    if (FAILED(EffectManager::GetInstance()->Initialize(device.Get())))
        return E_FAIL;

    if (FAILED(MonsterManager::GetInstance()->Initialize()))
        return E_FAIL;

    return S_OK;
}

// Layer : Layer_UI_TestPanel
HRESULT LevelGamePlay::ReadyTestPanel(const _wstring& strLayerTag)
{
    //CUIParent::UI_DEFAULT_INFO Desc = {};
    //Desc.eShowType = UI_SHOW_TYPE::UI_ORTHO; // 직교
    //Desc.eUIType = UI_TYPE::UI_PANEL;

    //Desc.fSSizeX = 400;
    //Desc.fSSizeY = 100;

    //Desc.fSX = (Desc.fSSizeX * 0.5f);
    //Desc.fSY = g_iWinSizeY - Desc.fSSizeY;

    //Desc.bUseSpawnPos = false;
    //Desc.fSpeedPerSec = 0.f;
    //Desc.fSpeedPerSec = 0.f;
    //Desc.strObjectTag = "TestPanel";

    //if (FAILED(m_pGameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_UI_TestPanel"), LEVEL_GAMEPLAY, strLayerTag, &Desc))) return E_FAIL;
    //CUIPanel* pObj = static_cast<CUIPanel*>(m_pGameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, LEVEL_GAMEPLAY, TEXT("Layer_UI_TestPanel")));
    //if (pObj) m_pGameInstance->AddPanelUIToManager(Desc.strObjectTag, pObj);
    return S_OK;
}

HRESULT LevelGamePlay::ReadyPlayerInfoUI()
{
    // PlayerInfoBG
    _wstring strLayerTag = TEXT("Layer_UI_PlayerInfoBG");

    UIParent::UI_DEFAULT_INFO PanelDesc = {};
    PanelDesc.eShowType = UI_SHOW_TYPE::UI_ORTHO; // 직교
    PanelDesc.eUIType = UI_TYPE::UI_PANEL;
    PanelDesc.fSSizeX = 500;
    PanelDesc.fSSizeY = 120;
    PanelDesc.fSX = (PanelDesc.fSSizeX * 0.5f);
    PanelDesc.fSY = g_iWinSizeY - PanelDesc.fSSizeY + 50.f;
    PanelDesc.bUseSpawnPos = false;
    PanelDesc.fSpeedPerSec = 0.f;
    PanelDesc.fSpeedPerSec = 0.f;
    PanelDesc.strObjectTag = "UIPlayerInfoBG";
    PanelDesc.iDepth = 5;

    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_UI_PlayerInfoBG"), LEVEL_GLOBAL, strLayerTag, &PanelDesc))) return E_FAIL;
    UIPanel* pObj = static_cast<UIPanel*>(gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, LEVEL_GLOBAL, strLayerTag));
    if (pObj)
        gameInstance->AddPanelUIToManager(PanelDesc.strObjectTag, pObj);
    else
        return E_FAIL;

    gameInstance->AddPlayerUI(pObj);

    // 250, 600

    // PlayerTex
    {
        _wstring strLayerTag = TEXT("Layer_UI_PlayerTex");

        UIParent::UI_DEFAULT_INFO Desc = {};
        Desc.eShowType = UI_SHOW_TYPE::UI_ORTHO; // 직교
        Desc.eUIType = UI_TYPE::UI_TEX;
        Desc.fSSizeX = 200;
        Desc.fSSizeY = 200;
        Desc.fSX = 0;
        Desc.fSY = 0;
        Desc.bUseSpawnPos = false;
        Desc.fSpeedPerSec = 0.f;
        Desc.fSpeedPerSec = 0.f;
        Desc.strObjectTag = "UIPlayerTex";
        Desc.iDepth = 0;

        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_UI_PlayerTex"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
        UIElement* pObj = static_cast<UIElement*>(gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, LEVEL_GLOBAL, strLayerTag));
        if (pObj)
            gameInstance->AddElementUIToManager(Desc.strObjectTag, pObj);
        else
            return E_FAIL;

        gameInstance->AddPlayerUI(pObj);


        gameInstance->AddElementToPanel(PanelDesc.strObjectTag, Desc.strObjectTag, -Desc.fSSizeX * 0.5f - 50.f, -70.f);
    }

    // PlayerHPBarBGBlue
    {
        _wstring strLayerTag = TEXT("Layer_UI_PlayerBPBarBG");
        UIParent::UI_DEFAULT_INFO Desc = {};
        Desc.eShowType = UI_SHOW_TYPE::UI_ORTHO; // 직교
        Desc.eUIType = UI_TYPE::UI_PANEL;
        Desc.fSSizeX = 230;
        Desc.fSSizeY = 25;
        Desc.fSX = 0;
        Desc.fSY = 0;
        Desc.bUseSpawnPos = false;
        Desc.fSpeedPerSec = 0.f;
        Desc.fSpeedPerSec = 0.f;
        Desc.strObjectTag = "UIPlayerBPBarBGBlue";
        Desc.iDepth = 1;

        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_UI_PlayerHPBarBG"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
        UIElement* pObj = static_cast<UIElement*>(gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, LEVEL_GLOBAL, strLayerTag));
        if (pObj)
            gameInstance->AddElementUIToManager(Desc.strObjectTag, pObj);
        else
            return E_FAIL;
        gameInstance->AddPlayerUI(pObj);


        gameInstance->AddElementToPanel(PanelDesc.strObjectTag, Desc.strObjectTag, 65.f, -15.f);
    }

    // PlayerHPBarBGGreen
    {
        _wstring strLayerTag = TEXT("Layer_UI_PlayerBPBarBG");
        UIParent::UI_DEFAULT_INFO Desc = {};
        Desc.eShowType = UI_SHOW_TYPE::UI_ORTHO; // 직교
        Desc.eUIType = UI_TYPE::UI_PANEL;
        Desc.fSSizeX = 230;
        Desc.fSSizeY = 25;
        Desc.fSX = 0;
        Desc.fSY = 0;
        Desc.bUseSpawnPos = false;
        Desc.fSpeedPerSec = 0.f;
        Desc.fSpeedPerSec = 0.f;
        Desc.strObjectTag = "UIPlayerBPBarBGGreen";
        Desc.iDepth = 1;

        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_UI_PlayerHPBarBG"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
        UIElement* pObj = static_cast<UIElement*>(gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, LEVEL_GLOBAL, strLayerTag));
        if (pObj)
            gameInstance->AddElementUIToManager(Desc.strObjectTag, pObj);
        else
            return E_FAIL;

        gameInstance->AddPlayerUI(pObj);


        gameInstance->AddElementToPanel(PanelDesc.strObjectTag, Desc.strObjectTag, 45.f, 0.f);
    }

    // 크로스헤어
    {
        auto ViewDesc = gameInstance->GetViewPortDesc();

        UIParent::UI_DEFAULT_INFO Desc = {};
        Desc.eShowType = UI_SHOW_TYPE::UI_ORTHO; // 직교
        Desc.eUIType = UI_TYPE::UI_TEX;
        Desc.fSSizeX = 50;
        Desc.fSSizeY = 50;
        Desc.fSX = ViewDesc.Width / 2;
        Desc.fSY = ViewDesc.Height / 2;
        Desc.bUseSpawnPos = false;
        Desc.fSpeedPerSec = 0.f;
        Desc.fSpeedPerSec = 0.f;
        Desc.strObjectTag = "UIPlayerCrossHair";
        Desc.iDepth = 0;

        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_UI_CrossHair"), LEVEL_GLOBAL, strLayerTag, &Desc)))
            return E_FAIL;

        auto pCur = static_cast<UIElement*>(gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, LEVEL_GLOBAL, strLayerTag));

        gameInstance->AddElementUIToManager(Desc.strObjectTag, pCur);
        gameInstance->AddPlayerUI(pCur);
    }


#pragma region "UIPlayerHPFontBlue"
    // PlayerUIFont
    {
        _wstring strLayerTag = TEXT("Layer_UI_PlayerHPBlue");
        UIFont::UI_FONT_DESC Desc = {};
        Desc.eShowType = UI_SHOW_TYPE::UI_ORTHO; // 직교
        Desc.eUIType = UI_TYPE::UI_PANEL;
        Desc.fSSizeX = 15;
        Desc.fSSizeY = 15;
        Desc.fSX = 0;
        Desc.fSY = 0;
        Desc.bUseSpawnPos = false;
        Desc.fSpeedPerSec = 0.f;
        Desc.fSpeedPerSec = 0.f;
        Desc.iDepth = 1;
        Desc.eFontColor = UIFont::FONT_BLUE;

        _float fWidth = 190.f;
        _float fHeight = -23.f;
        _float fOffset = 12.f;

        // UIPlayerHPBlueOne
        {
            Desc.strObjectTag = "UIPlayerHPBlueFirst";

            if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_UI_Font"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
            UIElement* pObj = static_cast<UIElement*>(gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, LEVEL_GLOBAL, strLayerTag));
            if (pObj)
                gameInstance->AddElementUIToManager(Desc.strObjectTag, pObj);
            else
                return E_FAIL;

            gameInstance->AddPlayerUI(pObj);

            gameInstance->AddElementToPanel(PanelDesc.strObjectTag, Desc.strObjectTag, fWidth, fHeight);
        }

        // UIPlayerHPBlueTwo
        {
            Desc.strObjectTag = "UIPlayerHPBlueTwo";

            if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_UI_Font"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
            UIElement* pObj = static_cast<UIElement*>(gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, LEVEL_GLOBAL, strLayerTag));
            if (pObj)
                gameInstance->AddElementUIToManager(Desc.strObjectTag, pObj);
            else
                return E_FAIL;
            gameInstance->AddPlayerUI(pObj);

            gameInstance->AddElementToPanel(PanelDesc.strObjectTag, Desc.strObjectTag, fWidth += fOffset, fHeight);
        }

        // UIPlayerHPBlueThree
        {
            Desc.strObjectTag = "UIPlayerHPBlueThree";

            if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_UI_Font"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
            UIElement* pObj = static_cast<UIElement*>(gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, LEVEL_GLOBAL, strLayerTag));
            if (pObj)
                gameInstance->AddElementUIToManager(Desc.strObjectTag, pObj);
            else
                return E_FAIL;
            gameInstance->AddPlayerUI(pObj);

            gameInstance->AddElementToPanel(PanelDesc.strObjectTag, Desc.strObjectTag, fWidth += fOffset, fHeight);

        }


        // UIPlayerHPBlueFour
        {
            Desc.strObjectTag = "UIPlayerHPBlueFour";

            if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_UI_Font"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
            UIElement* pObj = static_cast<UIElement*>(gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, LEVEL_GLOBAL, strLayerTag));
            if (pObj)
                gameInstance->AddElementUIToManager(Desc.strObjectTag, pObj);
            else
                return E_FAIL;
            gameInstance->AddPlayerUI(pObj);

            gameInstance->AddElementToPanel(PanelDesc.strObjectTag, Desc.strObjectTag, fWidth += fOffset, fHeight);
        }

        // UIPlayerHPBlueFive
        {
            Desc.strObjectTag = "UIPlayerHPBlueFive";

            if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_UI_Font"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
            UIElement* pObj = static_cast<UIElement*>(gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, LEVEL_GLOBAL, strLayerTag));
            if (pObj)
                gameInstance->AddElementUIToManager(Desc.strObjectTag, pObj);
            else
                return E_FAIL;
            gameInstance->AddPlayerUI(pObj);

            gameInstance->AddElementToPanel(PanelDesc.strObjectTag, Desc.strObjectTag, fWidth += fOffset, fHeight);
        }


        // UIPlayerHPBlueSix
        {
            Desc.strObjectTag = "UIPlayerHPBlueSix";

            if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_UI_Font"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
            UIElement* pObj = static_cast<UIElement*>(gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, LEVEL_GLOBAL, strLayerTag));
            if (pObj)
                gameInstance->AddElementUIToManager(Desc.strObjectTag, pObj);
            else
                return E_FAIL;
            gameInstance->AddPlayerUI(pObj);

            gameInstance->AddElementToPanel(PanelDesc.strObjectTag, Desc.strObjectTag, fWidth += fOffset, fHeight);
        }

        // UIPlayerHPBlueSeven
        {
            Desc.strObjectTag = "UIPlayerHPBlueSeven";

            if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_UI_Font"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
            UIElement* pObj = static_cast<UIElement*>(gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, LEVEL_GLOBAL, strLayerTag));
            if (pObj)
                gameInstance->AddElementUIToManager(Desc.strObjectTag, pObj);
            else
                return E_FAIL;
            gameInstance->AddPlayerUI(pObj);

            gameInstance->AddElementToPanel(PanelDesc.strObjectTag, Desc.strObjectTag, fWidth += fOffset, fHeight);
        }
    }
#pragma endregion

#pragma region "UIPlayerHPFontGreen"

    // PlayerUIFontGreen
    {
        _wstring strLayerTag = TEXT("Layer_UI_PlayerHPGreen");
        UIFont::UI_FONT_DESC Desc = {};
        Desc.eShowType = UI_SHOW_TYPE::UI_ORTHO; // 직교
        Desc.eUIType = UI_TYPE::UI_PANEL;
        Desc.fSSizeX = 15;
        Desc.fSSizeY = 15;
        Desc.fSX = 0;
        Desc.fSY = 0;
        Desc.bUseSpawnPos = false;
        Desc.fSpeedPerSec = 0.f;
        Desc.fSpeedPerSec = 0.f;
        Desc.iDepth = 1;
        Desc.eFontColor = UIFont::FONT_GREEN;


        _float fWidth = 170.f;
        _float fHeight = -5.f;
        _float fOffset = 12.f;


        // UIPlayerHPBlueOne
        {
            Desc.strObjectTag = "UIPlayerHPGreenFirst";

            if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_UI_Font"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
            UIElement* pObj = static_cast<UIElement*>(gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, LEVEL_GLOBAL, strLayerTag));
            if (pObj)
                gameInstance->AddElementUIToManager(Desc.strObjectTag, pObj);
            else
                return E_FAIL;
            gameInstance->AddPlayerUI(pObj);

            gameInstance->AddElementToPanel(PanelDesc.strObjectTag, Desc.strObjectTag, fWidth, fHeight);
        }

        // UIPlayerHPBlueTwo
        {
            Desc.strObjectTag = "UIPlayerHPGreenTwo";

            if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_UI_Font"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
            UIElement* pObj = static_cast<UIElement*>(gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, LEVEL_GLOBAL, strLayerTag));
            if (pObj)
                gameInstance->AddElementUIToManager(Desc.strObjectTag, pObj);
            else
                return E_FAIL;
            gameInstance->AddPlayerUI(pObj);

            gameInstance->AddElementToPanel(PanelDesc.strObjectTag, Desc.strObjectTag, fWidth += fOffset, fHeight);
        }

        // UIPlayerHPBlueThree
        {
            Desc.strObjectTag = "UIPlayerHPGreenThree";

            if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_UI_Font"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
            UIElement* pObj = static_cast<UIElement*>(gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, LEVEL_GLOBAL, strLayerTag));
            if (pObj)
                gameInstance->AddElementUIToManager(Desc.strObjectTag, pObj);
            else
                return E_FAIL;
            gameInstance->AddPlayerUI(pObj);

            gameInstance->AddElementToPanel(PanelDesc.strObjectTag, Desc.strObjectTag, fWidth += fOffset, fHeight);

        }


        // UIPlayerHPBlueFour
        {
            Desc.strObjectTag = "UIPlayerHPGreenFour";

            if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_UI_Font"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
            UIElement* pObj = static_cast<UIElement*>(gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, LEVEL_GLOBAL, strLayerTag));
            if (pObj)
                gameInstance->AddElementUIToManager(Desc.strObjectTag, pObj);
            else
                return E_FAIL;
            gameInstance->AddPlayerUI(pObj);

            gameInstance->AddElementToPanel(PanelDesc.strObjectTag, Desc.strObjectTag, fWidth += fOffset, fHeight);
        }

        // UIPlayerHPBlueFive
        {
            Desc.strObjectTag = "UIPlayerHPGreenFive";

            if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_UI_Font"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
            UIElement* pObj = static_cast<UIElement*>(gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, LEVEL_GLOBAL, strLayerTag));
            if (pObj)
                gameInstance->AddElementUIToManager(Desc.strObjectTag, pObj);
            else
                return E_FAIL;
            gameInstance->AddPlayerUI(pObj);

            gameInstance->AddElementToPanel(PanelDesc.strObjectTag, Desc.strObjectTag, fWidth += fOffset, fHeight);
        }


        // UIPlayerHPBlueSix
        {
            Desc.strObjectTag = "UIPlayerHPGreenSix";

            if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_UI_Font"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
            UIElement* pObj = static_cast<UIElement*>(gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, LEVEL_GLOBAL, strLayerTag));
            if (pObj)
                gameInstance->AddElementUIToManager(Desc.strObjectTag, pObj);
            else
                return E_FAIL;
            gameInstance->AddPlayerUI(pObj);

            gameInstance->AddElementToPanel(PanelDesc.strObjectTag, Desc.strObjectTag, fWidth += fOffset, fHeight);
        }

        // UIPlayerHPBlueSeven
        {
            Desc.strObjectTag = "UIPlayerHPGreenSeven";

            if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_UI_Font"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
            UIElement* pObj = static_cast<UIElement*>(gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, LEVEL_GLOBAL, strLayerTag));
            if (pObj)
                gameInstance->AddElementUIToManager(Desc.strObjectTag, pObj);
            else
                return E_FAIL;
            gameInstance->AddPlayerUI(pObj);

            gameInstance->AddElementToPanel(PanelDesc.strObjectTag, Desc.strObjectTag, fWidth += fOffset, fHeight);
        }
    }
#pragma endregion

#pragma region "PlayerHpBar"
    // PlayerHpBar
    {
        _wstring strLayerTag = TEXT("Layer_UI_PlayerBPBar");

        UIHPBar::UI_HP_BAR_DESC Desc = {};
        Desc.eShowType = UI_SHOW_TYPE::UI_ORTHO; // 직교
        Desc.eUIType = UI_TYPE::UI_PANEL;
        Desc.fSX = 0;
        Desc.fSY = 0;
        Desc.bUseSpawnPos = false;
        Desc.fSpeedPerSec = 0.f;
        Desc.fSpeedPerSec = 0.f;
        Desc.iDepth = 0;
        Desc.eHPType = UIHPBar::HP_PLAYER;
        Desc.fMaxHPBarVal = 100.f;

        // PlayerHPBarBlue
        {
            Desc.fSSizeX = 230;
            Desc.fSSizeY = 25;
            Desc.strObjectTag = "UIPlayerBPBarBlue";
            Desc.eHPBarColor = UIHPBar::HP_BLUE;

            if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_UI_HPBar"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
            UIElement* pObj = static_cast<UIElement*>(gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, LEVEL_GLOBAL, strLayerTag));
            if (pObj)
                gameInstance->AddElementUIToManager(Desc.strObjectTag, pObj);
            else
                return E_FAIL;
            gameInstance->AddPlayerUI(pObj);


            gameInstance->AddElementToPanel(PanelDesc.strObjectTag, Desc.strObjectTag, 65.f, -15.f);
        }

        // PlayerHPBarGreen
        {
            Desc.fSSizeX = 230;
            Desc.fSSizeY = 25;
            Desc.strObjectTag = "UIPlayerBPBarGreen";
            Desc.eHPBarColor = UIHPBar::HP_GREEN;

            if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_UI_HPBar"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
            UIElement* pObj = static_cast<UIElement*>(gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, LEVEL_GLOBAL, strLayerTag));
            if (pObj)
                gameInstance->AddElementUIToManager(Desc.strObjectTag, pObj);
            else
                return E_FAIL;

            gameInstance->AddPlayerUI(pObj);

            gameInstance->AddElementToPanel(PanelDesc.strObjectTag, Desc.strObjectTag, 45.f, 0.f);
        }
    }
#pragma endregion




    return S_OK;
}

HRESULT LevelGamePlay::ReadyPlayerGunUI()
{

    _uint iNumViewPorts = 1;
    D3D11_VIEWPORT ViewportDesc = {};
    deviceContext->RSGetViewports(&iNumViewPorts, &ViewportDesc);

    _float fBGY = ViewportDesc.Height - 100.f;
    _float fBGX = ViewportDesc.Width;

    // GunInfoBG
    {
        _wstring strLayerTag = TEXT("Layer_UI_PlayerGunInfoBG");

        UIBG::UI_BG_DESC PanelDesc = {};
        PanelDesc.eShowType = UI_SHOW_TYPE::UI_ORTHO; // 직교
        PanelDesc.eUIType = UI_TYPE::UI_PANEL;

        PanelDesc.bUseSpawnPos = false;
        PanelDesc.fSpeedPerSec = 0.f;
        PanelDesc.fSpeedPerSec = 0.f;
        PanelDesc.iDepth = 5;
        PanelDesc.eBGType = UIBG::UI_BG_TYPE::PLAYER_GUN_INFO;

        PanelDesc.fSSizeX = 250.f;
        PanelDesc.fSSizeY = 100.f;

        PanelDesc.fSX = fBGX - PanelDesc.fSSizeX * 0.5f - 30.f;
        PanelDesc.fSY = fBGY;

        PanelDesc.strObjectTag = "UIPlayerGunInfoBG";

        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_UI_BG"), LEVEL_GLOBAL, strLayerTag, &PanelDesc))) return E_FAIL;

        UIPanel* pObj = static_cast<UIPanel*>(gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, LEVEL_GLOBAL, strLayerTag));
        if (pObj)
            gameInstance->AddPanelUIToManager(PanelDesc.strObjectTag, pObj);
        else
            return E_FAIL;

        gameInstance->AddPlayerUI(pObj);


        {

        }


        // 1 2 3
        {
            _float fSizeX = 50.f;
            _float fSizeY = 50.f;
            _float fOffSetY = 60.f;

            UITex::UI_TEX_DESC Desc = {};
            Desc.eShowType = UI_SHOW_TYPE::UI_ORTHO; // 직교
            Desc.eUIType = UI_TYPE::UI_TEX;
            Desc.fSSizeX = fSizeX;
            Desc.fSSizeY = fSizeY;
            Desc.fSX = 0.f;
            Desc.fSY = 0.f;
            Desc.bUseSpawnPos = false;
            Desc.fSpeedPerSec = 0.f;
            Desc.fSpeedPerSec = 0.f;
            Desc.iDepth = 0;

            // Number1
            {

                Desc.eUITexType = UITex::UI_TEX_TYPE::PLAYER_GUN_KEY_NUMBER_1;
                Desc.strObjectTag = "UIPlayerGunNumber1";

                if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_UI_Tex"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
                UIElement* pObj = static_cast<UIElement*>(gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, LEVEL_GLOBAL, strLayerTag));
                if (pObj)
                    gameInstance->AddElementUIToManager(Desc.strObjectTag, pObj);
                else
                    return E_FAIL;
                gameInstance->AddPlayerUI(pObj);

                gameInstance->AddElementToPanel(PanelDesc.strObjectTag, Desc.strObjectTag, 0.f, fOffSetY);
            }

            // Number2
            {
                Desc.eUITexType = UITex::UI_TEX_TYPE::PLAYER_GUN_KEY_NUMBER_2;
                Desc.strObjectTag = "UIPlayerGunNumber2";

                if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_UI_Tex"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
                UIElement* pObj = static_cast<UIElement*>(gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, LEVEL_GLOBAL, strLayerTag));
                if (pObj)
                    gameInstance->AddElementUIToManager(Desc.strObjectTag, pObj);
                else
                    return E_FAIL;
                gameInstance->AddPlayerUI(pObj);

                gameInstance->AddElementToPanel(PanelDesc.strObjectTag, Desc.strObjectTag, 50.f, fOffSetY);
            }

            // Number3
            {
                Desc.eUITexType = UITex::UI_TEX_TYPE::PLAYER_GUN_KEY_NUMBER_3;
                Desc.strObjectTag = "UIPlayerGunNumber3";

                if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_UI_Tex"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
                UIElement* pObj = static_cast<UIElement*>(gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, LEVEL_GLOBAL, strLayerTag));
                if (pObj)
                    gameInstance->AddElementUIToManager(Desc.strObjectTag, pObj);
                else
                    return E_FAIL;
                gameInstance->AddPlayerUI(pObj);

                gameInstance->AddElementToPanel(PanelDesc.strObjectTag, Desc.strObjectTag, 100.f, fOffSetY);
            }
        }

        // WeaponImg
        {
            UITex::UI_TEX_DESC Desc = {};
            Desc.eShowType = UI_SHOW_TYPE::UI_ORTHO; // 직교
            Desc.eUIType = UI_TYPE::UI_TEX;
            Desc.fSSizeX = 120;
            Desc.fSSizeY = 120;
            Desc.fSX = 0.f;
            Desc.fSY = 0.f;
            Desc.bUseSpawnPos = false;
            Desc.fSpeedPerSec = 0.f;
            Desc.fSpeedPerSec = 0.f;
            Desc.iDepth = 0;

            // 1202
            {
                Desc.eUITexType = UITex::UI_TEX_TYPE::PLAYER_GUN_TEX;
                Desc.strObjectTag = "UIPlayerGunTex";

                if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_UI_Tex"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
                UIElement* pObj = static_cast<UIElement*>(gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, LEVEL_GLOBAL, strLayerTag));
                if (pObj)
                    gameInstance->AddElementUIToManager(Desc.strObjectTag, pObj);
                else
                    return E_FAIL;
                gameInstance->AddPlayerUI(pObj);

                gameInstance->AddElementToPanel(PanelDesc.strObjectTag, Desc.strObjectTag, 0.f, 0.f);
            }
        }

        // Gun Bullet Font
        {
            UIFont::UI_FONT_DESC Desc = {};
            Desc.eShowType = UI_SHOW_TYPE::UI_ORTHO; // 직교
            Desc.eUIType = UI_TYPE::UI_PANEL;

            Desc.fSX = 0;
            Desc.fSY = 0;
            Desc.bUseSpawnPos = false;
            Desc.fSpeedPerSec = 0.f;
            Desc.fSpeedPerSec = 0.f;
            Desc.iDepth = 1;
            Desc.eFontColor = UIFont::FONT_DEFAULT;
            Desc.fFontScalingSP = 100.f;

            _float fSX = 0.f;
            _float fSY = -50.f;
            _float fSXAcc = -50.f;
            _float Acc = 30.f;

            // UIPlayerBulletFont
            {
                // First
                {
                    Desc.fSSizeX = 30;
                    Desc.fSSizeY = 30;
                    Desc.strObjectTag = "UIPlayerBulletFontFirst";

                    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_UI_Font"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
                    UIElement* pObj = static_cast<UIElement*>(gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, LEVEL_GLOBAL, strLayerTag));
                    if (pObj)
                        gameInstance->AddElementUIToManager(Desc.strObjectTag, pObj);
                    else
                        return E_FAIL;
                    gameInstance->AddElementToPanel(PanelDesc.strObjectTag, Desc.strObjectTag, fSXAcc, fSY);

                    gameInstance->AddPlayerUI(pObj);

                }

                // Two
                {
                    Desc.fSSizeX = 30;
                    Desc.fSSizeY = 30;
                    Desc.strObjectTag = "UIPlayerBulletFontTwo";

                    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_UI_Font"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
                    UIElement* pObj = static_cast<UIElement*>(gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, LEVEL_GLOBAL, strLayerTag));
                    if (pObj)
                        gameInstance->AddElementUIToManager(Desc.strObjectTag, pObj);
                    else
                        return E_FAIL;

                    gameInstance->AddElementToPanel(PanelDesc.strObjectTag, Desc.strObjectTag, fSXAcc += Acc, fSY);

                    gameInstance->AddPlayerUI(pObj);
                }

                _float fAccThree = 20.f;
                // Three // Slash
                {
                    Desc.fSSizeX = 25;
                    Desc.fSSizeY = 25;
                    Desc.strObjectTag = "UIPlayerBulletFontThree";

                    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_UI_Font"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
                    UIElement* pObj = static_cast<UIElement*>(gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, LEVEL_GLOBAL, strLayerTag));
                    if (pObj)
                        gameInstance->AddElementUIToManager(Desc.strObjectTag, pObj);
                    else
                        return E_FAIL;
                    gameInstance->AddPlayerUI(pObj);

                    gameInstance->AddElementToPanel(PanelDesc.strObjectTag, Desc.strObjectTag, fSXAcc += 25.f, fSY);
                }

                // Four
                {
                    Desc.fSSizeX = 25;
                    Desc.fSSizeY = 25;
                    Desc.strObjectTag = "UIPlayerBulletFontFour";

                    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_UI_Font"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
                    UIElement* pObj = static_cast<UIElement*>(gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, LEVEL_GLOBAL, strLayerTag));
                    if (pObj)
                        gameInstance->AddElementUIToManager(Desc.strObjectTag, pObj);
                    else
                        return E_FAIL;
                    gameInstance->AddPlayerUI(pObj);

                    gameInstance->AddElementToPanel(PanelDesc.strObjectTag, Desc.strObjectTag, fSXAcc += fAccThree, fSY);
                }

                // Five
                {
                    Desc.fSSizeX = 25;
                    Desc.fSSizeY = 25;
                    Desc.strObjectTag = "UIPlayerBulletFontFive";

                    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_UI_Font"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
                    UIElement* pObj = static_cast<UIElement*>(gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, LEVEL_GLOBAL, strLayerTag));
                    if (pObj)
                        gameInstance->AddElementUIToManager(Desc.strObjectTag, pObj);
                    else
                        return E_FAIL;
                    gameInstance->AddPlayerUI(pObj);

                    gameInstance->AddElementToPanel(PanelDesc.strObjectTag, Desc.strObjectTag, fSXAcc += fAccThree, fSY);
                }

                // Six
                {
                    Desc.fSSizeX = 25;
                    Desc.fSSizeY = 25;
                    Desc.strObjectTag = "UIPlayerBulletFontSix";

                    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_UI_Font"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
                    UIElement* pObj = static_cast<UIElement*>(gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, LEVEL_GLOBAL, strLayerTag));
                    if (pObj)
                        gameInstance->AddElementUIToManager(Desc.strObjectTag, pObj);
                    else
                        return E_FAIL;

                    gameInstance->AddPlayerUI(pObj);

                    gameInstance->AddElementToPanel(PanelDesc.strObjectTag, Desc.strObjectTag, fSXAcc += fAccThree, fSY);
                }
            }
        }
    }

    // SkillInfoBG
    {
        _wstring strLayerTag = TEXT("Layer_UI_PlayerSkillBG");

        UIBG::UI_BG_DESC PanelDesc = {};
        PanelDesc.eShowType = UI_SHOW_TYPE::UI_ORTHO; // 직교
        PanelDesc.eUIType = UI_TYPE::UI_PANEL;
        PanelDesc.bUseSpawnPos = false;
        PanelDesc.fSpeedPerSec = 0.f;
        PanelDesc.fSpeedPerSec = 0.f;
        PanelDesc.iDepth = 5;
        PanelDesc.eBGType = UIBG::UI_BG_TYPE::PLAYER_SKILL;
        PanelDesc.fSSizeX = 100.f;
        PanelDesc.fSSizeY = 100.f;
        PanelDesc.fSX = fBGX - 320.f;
        PanelDesc.fSY = fBGY;
        PanelDesc.strObjectTag = "UIPlayerSkillBG";

        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_UI_BG"), LEVEL_GLOBAL, strLayerTag, &PanelDesc))) return E_FAIL;

        UIPanel* pObj = static_cast<UIPanel*>(gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, LEVEL_GLOBAL, strLayerTag));
        if (pObj)
            gameInstance->AddPanelUIToManager(PanelDesc.strObjectTag, pObj);
        else
            return E_FAIL;
        gameInstance->AddPlayerUI(pObj);


        // Tex
        {
            UITex::UI_TEX_DESC Desc = {};
            Desc.eShowType = UI_SHOW_TYPE::UI_ORTHO; // 직교
            Desc.eUIType = UI_TYPE::UI_TEX;
            Desc.fSSizeX = 70;
            Desc.fSSizeY = 70;
            Desc.fSX = 0.f;
            Desc.fSY = 0.f;
            Desc.bUseSpawnPos = false;
            Desc.fSpeedPerSec = 0.f;
            Desc.fSpeedPerSec = 0.f;
            Desc.iDepth = 1;

            // Dash BG
            {
                Desc.eUITexType = UITex::UI_TEX_TYPE::PLAYER_SKILL_DASH_BG;
                Desc.strObjectTag = "UIPlayerSkillDashBG";

                if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_UI_Tex"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
                UIElement* pObj = static_cast<UIElement*>(gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, LEVEL_GLOBAL, strLayerTag));
                if (pObj)
                    gameInstance->AddElementUIToManager(Desc.strObjectTag, pObj);
                else
                    return E_FAIL;
                gameInstance->AddPlayerUI(pObj);

                gameInstance->AddElementToPanel(PanelDesc.strObjectTag, Desc.strObjectTag, 0.f, 0.f);
            }

            // Dash
            {
                Desc.iDepth = 0;
                Desc.eUITexType = UITex::UI_TEX_TYPE::PLAYER_SKILL_DASH;
                Desc.strObjectTag = "UIPlayerSkillDash";

                if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_UI_Tex"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
                UIElement* pObj = static_cast<UIElement*>(gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, LEVEL_GLOBAL, strLayerTag));
                if (pObj)
                    gameInstance->AddElementUIToManager(Desc.strObjectTag, pObj);
                else
                    return E_FAIL;
                gameInstance->AddPlayerUI(pObj);

                gameInstance->AddElementToPanel(PanelDesc.strObjectTag, Desc.strObjectTag, 0.f, 0.f);
            }

            // DashKey
            {
                Desc.fSSizeX = 70;
                Desc.fSSizeY = 30;
                Desc.iDepth = 0;
                Desc.eUITexType = UITex::UI_TEX_TYPE::PLAYER_KEY_SHIFT;
                Desc.strObjectTag = "UIPlayerKeyShift";

                if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_UI_Tex"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
                UIElement* pObj = static_cast<UIElement*>(gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, LEVEL_GLOBAL, strLayerTag));
                if (pObj)
                    gameInstance->AddElementUIToManager(Desc.strObjectTag, pObj);
                else
                    return E_FAIL;
                gameInstance->AddPlayerUI(pObj);

                gameInstance->AddElementToPanel(PanelDesc.strObjectTag, Desc.strObjectTag, +40.f, 40.f);
            }
        }
    }

    // SkillMid
    {
        _wstring strLayerTag = TEXT("Layer_UI_PlayerSkillMidBG");

        UIBG::UI_BG_DESC PanelDesc = {};
        PanelDesc.eShowType = UI_SHOW_TYPE::UI_ORTHO; // 직교
        PanelDesc.eUIType = UI_TYPE::UI_PANEL;
        PanelDesc.bUseSpawnPos = false;
        PanelDesc.fSpeedPerSec = 0.f;
        PanelDesc.fSpeedPerSec = 0.f;
        PanelDesc.iDepth = 5;
        PanelDesc.eBGType = UIBG::UI_BG_TYPE::PLAYER_SKILL_MID;
        PanelDesc.fSSizeX = 100.f;
        PanelDesc.fSSizeY = 100.f;
        PanelDesc.fSX = fBGX * 0.5f;
        PanelDesc.fSY = fBGY;
        PanelDesc.strObjectTag = "UIPlayerSkillMidBG";

        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_UI_BG"), LEVEL_GLOBAL, strLayerTag, &PanelDesc))) return E_FAIL;

        UIPanel* pObj = static_cast<UIPanel*>(gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, LEVEL_GLOBAL, strLayerTag));
        if (pObj)
            gameInstance->AddPanelUIToManager(PanelDesc.strObjectTag, pObj);
        else
            return E_FAIL;
        gameInstance->AddPlayerUI(pObj);

        // Tex
        {
            UITex::UI_TEX_DESC Desc = {};
            Desc.eShowType = UI_SHOW_TYPE::UI_ORTHO; // 직교
            Desc.eUIType = UI_TYPE::UI_TEX;
            Desc.fSSizeX = 100.f;
            Desc.fSSizeY = 100.f;
            Desc.fSX = 0.f;
            Desc.fSY = 0.f;
            Desc.bUseSpawnPos = false;
            Desc.fSpeedPerSec = 0.f;
            Desc.fSpeedPerSec = 0.f;
            Desc.iDepth = 0;
            Desc.eUITexType = UITex::UI_TEX_TYPE::PLAYER_SKILL_MID;
            Desc.strObjectTag = "UIPlayerSkillMid";

           /* Desc.bUseAnim = true;
            Desc.iAnimCol = 4;
            Desc.iAnimRow = 3;
            Desc.fAnimMaxTime = 1.f;*/

            if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_UI_Tex"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
            UIElement* pObj = static_cast<UIElement*>(gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, LEVEL_GLOBAL, strLayerTag));
            if (pObj)
                gameInstance->AddElementUIToManager(Desc.strObjectTag, pObj);
            else
                return E_FAIL;
            gameInstance->AddPlayerUI(pObj);

            gameInstance->AddElementToPanel(PanelDesc.strObjectTag, Desc.strObjectTag, 0.f, 0.f);
        }


        {
            UITex::UI_TEX_DESC Desc = {};
            Desc.eShowType = UI_SHOW_TYPE::UI_ORTHO; // 직교
            Desc.eUIType = UI_TYPE::UI_TEX;
            Desc.fSSizeX = 70.f;
            Desc.fSSizeY = 70.f;
            Desc.fSX = 0.f;
            Desc.fSY = 0.f;
            Desc.bUseSpawnPos = false;
            Desc.fSpeedPerSec = 0.f;
            Desc.fSpeedPerSec = 0.f;
            Desc.iDepth = 0;
            Desc.eUITexType = UITex::UI_TEX_TYPE::PLAYER_SKILL_MID_ANIM;
            Desc.strObjectTag = "UIPlayerSkillMidAnim";

            Desc.bUseAnim = true;
            Desc.iAnimCol = 4;
            Desc.iAnimRow = 3;
            Desc.fAnimMaxTime = 0.25f;

            if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_UI_Tex"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
            UIElement* pObj = static_cast<UIElement*>(gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, LEVEL_GLOBAL, strLayerTag));
            if (pObj)
                gameInstance->AddElementUIToManager(Desc.strObjectTag, pObj);
            else
                return E_FAIL;

            gameInstance->AddPlayerUI(pObj);

            gameInstance->AddElementToPanel(PanelDesc.strObjectTag, Desc.strObjectTag, 0.f, -10.f);
        }


        // Q
        {
            UITex::UI_TEX_DESC Desc = {};
            Desc.eShowType = UI_SHOW_TYPE::UI_ORTHO; // 직교
            Desc.eUIType = UI_TYPE::UI_TEX;
            Desc.fSSizeX = 30.f;
            Desc.fSSizeY = 30.f;
            Desc.fSX = 0.f;
            Desc.fSY = 0.f;
            Desc.bUseSpawnPos = false;
            Desc.fSpeedPerSec = 0.f;
            Desc.fSpeedPerSec = 0.f;
            Desc.iDepth = 0;
            Desc.eUITexType = UITex::UI_TEX_TYPE::PLAYER_KEY_Q;
            Desc.strObjectTag = "UIPlayerKeyQ";

            /* Desc.bUseAnim = true;
             Desc.iAnimCol = 4;
             Desc.iAnimRow = 3;
             Desc.fAnimMaxTime = 1.f;*/

            if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_UI_Tex"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
            UIElement* pObj = static_cast<UIElement*>(gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, LEVEL_GLOBAL, strLayerTag));
            if (pObj)
                gameInstance->AddElementUIToManager(Desc.strObjectTag, pObj);
            else
                return E_FAIL;

            gameInstance->AddPlayerUI(pObj);

            gameInstance->AddElementToPanel(PanelDesc.strObjectTag, Desc.strObjectTag, 30.f, 40.f);
        }
    }


    return S_OK;
}

HRESULT LevelGamePlay::ReadyMiniMap()
{
    _uint iNumViewPorts = 1;
    D3D11_VIEWPORT ViewportDesc = {};
    deviceContext->RSGetViewports(&iNumViewPorts, &ViewportDesc);

    // GunInfoBG
    {
        _wstring strLayerTag = TEXT("Layer_UI_MiniMap");

        UIBG::UI_BG_DESC PanelDesc = {};
        PanelDesc.eShowType = UI_SHOW_TYPE::UI_ORTHO; // 직교
        PanelDesc.eUIType = UI_TYPE::UI_PANEL;

        PanelDesc.bUseSpawnPos = false;
        PanelDesc.fSpeedPerSec = 0.f;
        PanelDesc.fSpeedPerSec = 0.f;
        PanelDesc.iDepth = 5;
        PanelDesc.eBGType = UIBG::UI_BG_TYPE::MINI_MAP;

        PanelDesc.fSSizeX = 250.f;
        PanelDesc.fSSizeY = 250.f;

        PanelDesc.fSX = PanelDesc.fSSizeX * 0.5f + 30.f;
        PanelDesc.fSY = PanelDesc.fSSizeY * 0.5f + 30.f;

        PanelDesc.strObjectTag = "UIMiniMapBG";

        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_UI_BG"), LEVEL_GLOBAL, strLayerTag, &PanelDesc))) return E_FAIL;

        UIPanel* pObj = static_cast<UIPanel*>(gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, LEVEL_GLOBAL, strLayerTag));
        if (pObj)
            gameInstance->AddPanelUIToManager(PanelDesc.strObjectTag, pObj);
        else
            return E_FAIL;

        gameInstance->AddPlayerUI(pObj);

        // PlayerPos
        {
            UITex::UI_TEX_DESC Desc = {};
            Desc.eShowType = UI_SHOW_TYPE::UI_ORTHO; // 직교
            Desc.eUIType = UI_TYPE::UI_TEX;
            Desc.fSSizeX = 30;
            Desc.fSSizeY = 30;
            Desc.fSX = 0.f;
            Desc.fSY = 0.f;
            Desc.bUseSpawnPos = false;
            Desc.fSpeedPerSec = 0.f;
            Desc.fSpeedPerSec = 0.f;
            Desc.iDepth = 0;

            // UIMiniMapPlayerPos
            {
                Desc.eUITexType = UITex::UI_TEX_TYPE::MINI_MAP_PLAYER_POS;
                Desc.strObjectTag = "UIMiniMapPlayerPos";

                if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_UI_Tex"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
                UIElement* pObj = static_cast<UIElement*>(gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, LEVEL_GLOBAL, strLayerTag));
                if (pObj)
                    gameInstance->AddElementUIToManager(Desc.strObjectTag, pObj);
                else
                    return E_FAIL;

                gameInstance->AddPlayerUI(pObj);

                gameInstance->AddElementToPanel(PanelDesc.strObjectTag, Desc.strObjectTag, 0.f, 0.f);
            }
        }

        // Monster Pos
        {
            UITex::UI_TEX_DESC Desc = {};
            Desc.eShowType = UI_SHOW_TYPE::UI_ORTHO; // 직교
            Desc.eUIType = UI_TYPE::UI_TEX;
            Desc.fSSizeX = 15;
            Desc.fSSizeY = 15;
            Desc.fSX = 0.f;
            Desc.fSY = 0.f;
            Desc.bUseSpawnPos = false;
            Desc.fSpeedPerSec = 0.f;
            Desc.fSpeedPerSec = 0.f;
            Desc.iDepth = 0;
            Desc.eUITexType = UITex::UI_TEX_TYPE::MINI_MAP_MONSTER_POS;

            static _int iNum = 0;


            // UIMiniMapMonsterPos
            {
                for (_int i = 0; i < 20; ++i)
                {
                    Desc.strObjectTag = "UIMiniMapMonterPos" + to_string(iNum++);

                    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_UI_Tex"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
                    UIElement* pObj = static_cast<UIElement*>(gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, LEVEL_GLOBAL, strLayerTag));
                    if (pObj)
                        gameInstance->AddElementUIToManager(Desc.strObjectTag, pObj);
                    else
                        return E_FAIL;

                    gameInstance->AddElementToPanel(PanelDesc.strObjectTag, Desc.strObjectTag, 0.f, 0.f);

                    pObj->DeActiveRender();
                }
            }
        }

        // Boss
        {
            UITex::UI_TEX_DESC Desc = {};
            Desc.eShowType = UI_SHOW_TYPE::UI_ORTHO; // 직교
            Desc.eUIType = UI_TYPE::UI_TEX;
            Desc.fSSizeX = 30;
            Desc.fSSizeY = 30;
            Desc.fSX = 0.f;
            Desc.fSY = 0.f;
            Desc.bUseSpawnPos = false;
            Desc.fSpeedPerSec = 0.f;
            Desc.fSpeedPerSec = 0.f;
            Desc.iDepth = 0;
            Desc.eUITexType = UITex::UI_TEX_TYPE::MINI_MAP_BOSS;
            Desc.strObjectTag = "UIMiniMapBossPos";

            if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_UI_Tex"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
            UIElement* pObj = static_cast<UIElement*>(gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, LEVEL_GLOBAL, strLayerTag));
            if (pObj)
                gameInstance->AddElementUIToManager(Desc.strObjectTag, pObj);
            else
                return E_FAIL;

            gameInstance->AddElementToPanel(PanelDesc.strObjectTag, Desc.strObjectTag, 0.f, 0.f);

            pObj->DeActiveRender();
        }


        // Door
        {
            UITex::UI_TEX_DESC Desc = {};
            Desc.eShowType = UI_SHOW_TYPE::UI_ORTHO; // 직교
            Desc.eUIType = UI_TYPE::UI_TEX;
            Desc.fSSizeX = 30;
            Desc.fSSizeY = 30;
            Desc.fSX = 0.f;
            Desc.fSY = 0.f;
            Desc.bUseSpawnPos = false;
            Desc.fSpeedPerSec = 0.f;
            Desc.fSpeedPerSec = 0.f;
            Desc.iDepth = 0;

            // UIMiniMapPlayerPos
            {
                Desc.eUITexType = UITex::UI_TEX_TYPE::MINI_DOOR;
                Desc.strObjectTag = "UIMiniMapDoor";

                if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_UI_Tex"), LEVEL_GLOBAL, strLayerTag, &Desc))) return E_FAIL;
                UIElement* pObj = static_cast<UIElement*>(gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, LEVEL_GLOBAL, strLayerTag));
                if (pObj)
                    gameInstance->AddElementUIToManager(Desc.strObjectTag, pObj);
                else
                    return E_FAIL;

                gameInstance->AddPlayerUI(pObj);
                gameInstance->AddElementToPanel(PanelDesc.strObjectTag, Desc.strObjectTag, 0.f, 0.f);
                pObj->DeActiveRender();

            }
        }
    }

    return S_OK;
}

HRESULT LevelGamePlay::ReadyPlayerSkillEffectUI()
{
    _wstring strLayerTag = TEXT("Layer_UI_Tex_PlayerEffect");

    auto ViewDesc = gameInstance->GetViewPortDesc();

    {
        UITex::UI_TEX_DESC Desc = {};
        Desc.eShowType = UI_SHOW_TYPE::UI_ORTHO; // 직교
        Desc.eUIType = UI_TYPE::UI_TEX;
        Desc.fSSizeX = ViewDesc.Width + 1400;
        Desc.fSSizeY = ViewDesc.Height + 800;
        Desc.fSX = ViewDesc.Width * 0.5f;
        Desc.fSY = ViewDesc.Height * 0.5f;
        Desc.bUseSpawnPos = false;
        Desc.fSpeedPerSec = 0.f;
        Desc.fSpeedPerSec = 0.f;
        Desc.iDepth = 0;
        Desc.eUITexType = UITex::UI_TEX_TYPE::PLAYER_SKILL_DASH_EFFECT;
        Desc.eUITexEffectType = UITex::UI_TEX_EFFECT_ALPHA;
        Desc.strObjectTag = "UITexPlayerDashEffect";

        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_UI_Tex"), LEVEL_GLOBAL, strLayerTag, &Desc)))
            return E_FAIL;

        UIElement* pObj = static_cast<UIElement*>(gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, LEVEL_GLOBAL, strLayerTag));
        gameInstance->AddElementUIToManager(Desc.strObjectTag, pObj);
        pObj->DeActiveRender();


    }


    {
        UITex::UI_TEX_DESC Desc = {};
        Desc.eShowType = UI_SHOW_TYPE::UI_ORTHO; // 직교
        Desc.eUIType = UI_TYPE::UI_TEX;
        Desc.fSSizeX = ViewDesc.Width;
        Desc.fSSizeY = ViewDesc.Height;
        Desc.fSX = ViewDesc.Width * 0.5f;
        Desc.fSY = ViewDesc.Height * 0.5f;
        Desc.bUseSpawnPos = false;
        Desc.fSpeedPerSec = 0.f;
        Desc.fSpeedPerSec = 0.f;
        Desc.iDepth = 0;
        Desc.eUITexType = UITex::UI_TEX_TYPE::PLAYER_DAMAGED_EFFECT;
        Desc.eUITexEffectType = UITex::UI_TEX_EFFECT_ALPHA;
        Desc.strObjectTag = "UITexPlayerDamagedEffect";

        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_UI_Tex"), LEVEL_GLOBAL, strLayerTag, &Desc)))
            return E_FAIL;

        UIElement* pObj = static_cast<UIElement*>(gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, LEVEL_GLOBAL, strLayerTag));
        gameInstance->AddElementUIToManager(Desc.strObjectTag, pObj);
        pObj->DeActiveRender();

    }

    return S_OK;
}

HRESULT LevelGamePlay::ReadyPlayerKeyUI()
{
    _wstring strLayerTag = TEXT("Layer_UI_Tex_PlayerKey");
    auto ViewDesc = gameInstance->GetViewPortDesc();

    UITex::UI_TEX_DESC Desc = {};
    Desc.eShowType = UI_SHOW_TYPE::UI_ORTHO; // 직교
    Desc.eUIType = UI_TYPE::UI_TEX;
    Desc.fSSizeX = 50.f;
    Desc.fSSizeY = 50.f;
    Desc.fSX = ViewDesc.Width * 0.5f;
    Desc.fSY = ViewDesc.Height * 0.5f + 100.f;
    Desc.bUseSpawnPos = false;
    Desc.fSpeedPerSec = 0.f;
    Desc.fSpeedPerSec = 0.f;
    Desc.iDepth = 0;
    Desc.eUITexType = UITex::UI_TEX_TYPE::PLAYER_KEY_F;
    Desc.eUITexEffectType = UITex::UI_TEX_EFFECT_DEFAULT;
    Desc.strObjectTag = "UITexPlayerKeyF";

    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_UI_Tex"), LEVEL_GLOBAL, strLayerTag, &Desc)))
        return E_FAIL;

    UIElement* pObj = static_cast<UIElement*>(gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, LEVEL_GLOBAL, strLayerTag));
    gameInstance->AddElementUIToManager(Desc.strObjectTag, pObj);
    pObj->DeActiveRender();

    return S_OK;
}

HRESULT LevelGamePlay::ReadyDamageUIFont()
{
    _wstring strLayerTag = TEXT("Layer_UI_Damage_Font");
    auto ViewDesc = gameInstance->GetViewPortDesc();

    UIDamageFont::UI_DAMAGE_FONT_DESC Desc = {};
    Desc.eShowType = UI_SHOW_TYPE::UI_ORTHO; // 직교
    Desc.eUIType = UI_TYPE::UI_DAMAGE_FONT;
    Desc.fSSizeX = 300.f;
    Desc.fSSizeY = 300.f;
    Desc.fSX = 0.f;
    Desc.fSY = 0.f;
    Desc.bUseSpawnPos = false;
    Desc.fSpeedPerSec = 0.f;
    Desc.fSpeedPerSec = 0.f;
    Desc.iDepth = 0;

    Desc.eUIDamageFontColor = UIDamageFont::UI_DAMAGE_FONT_DEFAULT;
    Desc.fEndSacle = 20.f;
    Desc.fStartScale = 150.f;
    Desc.fScalingSP = 500.f;

    for (_int i = 0; i < 30; ++i)
    {
        Desc.strObjectTag = "UIDamageFont" + to_string(i);

        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_UI_DamageFont"), LEVEL_GLOBAL, strLayerTag, &Desc)))
            return E_FAIL;

        UIElement* pObj = static_cast<UIElement*>(gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, LEVEL_GLOBAL, strLayerTag));
        gameInstance->AddElementUIToManager(Desc.strObjectTag, pObj);
        pObj->DeActiveRender();

    }

    return S_OK;
}

HRESULT LevelGamePlay::ReadyUIVertical()
{
    _wstring strLayerTag = TEXT("Layer_UI_HPVertical");
    auto ViewDesc = gameInstance->GetViewPortDesc();

    UIParent::UI_DEFAULT_INFO Desc = {};
    Desc.eShowType = UI_SHOW_TYPE::UI_PERSPECTIVE;
    Desc.eUIType = UI_TYPE::UI_BAR;
    Desc.fSSizeX = 50.f;
    Desc.fSSizeY = 50.f;
    Desc.fSX = 0.f;
    Desc.fSY = 0.f;
    Desc.bUseSpawnPos = false;
    Desc.fSpeedPerSec = 0.f;
    Desc.fSpeedPerSec = 0.f;
    Desc.iDepth = 0;

    for (_int i = 0; i < 30; ++i)
    {
        Desc.strObjectTag = "HPVertical" + to_string(i);

        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_UI_HPVertical"), LEVEL_GLOBAL, strLayerTag, &Desc)))
            return E_FAIL;

        UIElement* pObj = static_cast<UIElement*>(gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, LEVEL_GLOBAL, strLayerTag));
        gameInstance->AddElementUIToManagerVertical(Desc.strObjectTag, pObj);
        pObj->DeActiveRender();
    }


    return S_OK;
}

HRESULT LevelGamePlay::ReadyDoorUI()
{

    UITexPerspective::UI_TEX_P_DESC Desc = {};
    Desc.bUseSpawnPos = false;
    Desc.eShowType = UI_SHOW_TYPE::UI_PERSPECTIVE;
    Desc.eUITexPType = UITexPerspective::UI_TEX_P_DOOR;
    Desc.fRotSpeedPerSec = 0.f;
    Desc.fSpeedPerSec = 0.f;
    Desc.fSSizeX = 50.f;
    Desc.fSSizeY = 50.f;

    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_UI_Tex_Perspective"), LEVEL_GLOBAL, TEXT("Layer_UI_Perspetive"), &Desc)))
        return E_FAIL;

    return S_OK;
}

HRESULT LevelGamePlay::ReadyTestS()
{
    //_wstring strLayerTag = TEXT("Layer_UI_Voctory");

    //auto ViewDesc = m_pGameInstance->GetViewPortDesc();

    //CUITex::UI_TEX_DESC Desc = {};
    //Desc.eShowType = UI_SHOW_TYPE::UI_ORTHO; // 직교
    //Desc.eUIType = UI_TYPE::UI_TEX;
    //Desc.fSSizeX = ViewDesc.Width;
    //Desc.fSSizeY = ViewDesc.Height;
    //Desc.fSX = ViewDesc.Width * 0.5f;
    //Desc.fSY = ViewDesc.Height * 0.5f;
    //Desc.bUseSpawnPos = false;
    //Desc.fSpeedPerSec = 0.f;
    //Desc.fSpeedPerSec = 0.f;
    //Desc.iDepth = 0;
    //Desc.eUITexType = CUITex::UI_TEX_TYPE::VICTORY;
    //Desc.eUITexEffectType = CUITex::UI_TEX_EFFECT_DEFAULT;
    //Desc.strObjectTag = "UITexVictory";

    //if (FAILED(m_pGameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_UI_Tex"), LEVEL_GAMEPLAY, strLayerTag, &Desc)))
    //    return E_FAIL;
    //CUIElement* pObj = static_cast<CUIElement*>(m_pGameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, LEVEL_GAMEPLAY, strLayerTag));
    //m_pGameInstance->AddElementUIToManager(Desc.strObjectTag, pObj);


    return S_OK;

}


void LevelGamePlay::GoBossLevel()
{
    moveBossLevel = true;
}

#ifdef _DEBUG
void LevelGamePlay::InitializeImgui()
{
}

void LevelGamePlay::RenderImgui()
{
    if (ImGui::CollapsingHeader("Player"))
    {
        _uint iState = player->GetState();
        string strCurPlayerState = player->GetStateDebug();
        string strPrevPlayerState = player->GetPrevStateDebug();
        string strCurModelName = playerModels[currentModelIndex]->GetModelName();

        ImGui::Text("Player Model Name : %s", strCurModelName.c_str());
        ImGui::Text("Player State : %s", strCurPlayerState.c_str());
        ImGui::Text("Player Prev State : %s", strPrevPlayerState.c_str());

        _uint iCurAnimIndex = playerModels[currentModelIndex]->GetCurAnimationIndex();
        string strCurAnimName = playerModels[currentModelIndex]->GetAnimationName(iCurAnimIndex);
        ImGui::Text("Player Anim Name %s", strCurAnimName.c_str());

        _float4 vPos;
        XMStoreFloat4(&vPos, playerTransformCom->GetTransformState(Transform::STATE_POS));
        ImGui::Text("Player Pos X : %.2f, Y : %.2f, Z : %.2f", vPos.x, vPos.y, vPos.z);
    }


    if (ImGui::CollapsingHeader("Camera", ImGuiTreeNodeFlags_DefaultOpen))
    {
        ImGui::Checkbox("Player collider", &showPlayerCollider);
        if (ImGui::Button(curCamera->IsDetached() ? "Attach Camera To Player" : "Detach Camera From Player"))
        {
            playerAttach = false;
            curCamera->SetAttachToPlayer(curCamera->IsDetached());
        }

        if (curCamera->IsDetached())
        {
            bool locked = curCamera->IsLocked();
            if (ImGui::Checkbox("Lock camera", &locked))
            {
                playerAttach = false;
                curCamera->LockDetachedCamera(locked);
            }
            ImGui::TextDisabled(locked ? "WASD: player only" : "WASD + Q/E + mouse: camera only");
            if (!locked && ImGui::Button(playerAttach ? "Detach Player From Camera" : "Attach Player To Camera"))
                playerAttach = !playerAttach;
        }
    }

}
#endif

HRESULT LevelGamePlay::LoadAABB()
{
    ReadAABB("../Bin/DataFiles/Runtime/Stage01/Collision/Primary.dat");
    ReadAABB("../Bin/DataFiles/Runtime/Stage01/Collision/Secondary.dat");
    ReadAABB("../Bin/DataFiles/Runtime/Stage01/Collision/Floor.dat");
    ReadAABB("../Bin/DataFiles/Runtime/Stage01/Collision/Ceiling.dat");

    // S2
    ReadAABB("../Bin/DataFiles/Runtime/Stage02/Collision/FloorCeiling.dat");
    ReadAABB("../Bin/DataFiles/Runtime/Stage02/Collision/Walls.dat");


    // S3
    ReadAABB("../Bin/DataFiles/Runtime/Stage03/Collision/Base.dat");
    ReadAABB("../Bin/DataFiles/Runtime/Stage03/Collision/Detail.dat");

    return S_OK;
}

void LevelGamePlay::ReadAABB(string strFilePath)
{
    ifstream InFile(strFilePath.c_str(), ios::in | ios_base::binary);
    if (!InFile.is_open())
    {
        SHOW_ERROR_MESSAGE("ReadSpawnTriggers ReadAABB Error!");
        return;
    }

    _int iSize;
    InFile.read((_char*)&iSize, sizeof _int);

    for (_int i = 0; i < iSize; ++i)
    {
        _float3 vPos;
        _float3 vEx;

        InFile.read((_char*)&vPos, sizeof _float3);
        InFile.read((_char*)&vEx, sizeof _float3);

        WallAABB::WALL_AABB_DESC Desc = {};
        Desc.bUseSpawnPos = true;
        Desc.fRotSpeedPerSec = 0.f;
        Desc.fSpeedPerSec = 0.f;
        Desc.strObjectTag = "WallAABB";
        // Desc.vCenter = _float3{ vPos.x , vPos.y, vPos.z };
        Desc.vSpawnPos = vPos;
        Desc.vExtents = vEx;
        Desc.iLevelIndex = LEVEL_GAMEPLAY;

        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_WallAABB"), LEVEL_GAMEPLAY, TEXT("Layer_WallAABB"), &Desc)))
        {
            SHOW_ERROR_MESSAGE("ReadSpawnTriggers Prototype_GameObject_WallAABB Error!");
            return;
        }
    }
}

HRESULT LevelGamePlay::LoadSpawnTriggers()
{
    //// S1
    //ReadSpawnTriggers("../Bin/DataFiles/Runtime/Stage01/Spawns/First.dat", 0, "FirstSpawnTrigger");
    //// ReadSpawnTriggers("../Bin/DataFiles/SpawnTrigger_Scene01_Second.dat");
    //ReadSpawnTriggers("../Bin/DataFiles/Runtime/Stage01/Spawns/Chang01.dat", 0, "SecondSpawnTrigger");
    //ReadSpawnTriggers("../Bin/DataFiles/Runtime/Stage01/Spawns/ArrowRed02.dat", 0, "ThridSpawnTrigger");

    //// S2
    //ReadSpawnTriggers("../Bin/DataFiles/Runtime/Stage02/Spawns/ArrowYellowRed.dat", 1, "FourSpawnTrigger", 3);
    //ReadSpawnTriggers("../Bin/DataFiles/Runtime/Stage02/Spawns/ChangRedHorse.dat",  1, "FivSpawnTrigger");

    //// S3
    //ReadSpawnTriggers("../Bin/DataFiles/Runtime/Stage03/Spawns/Group04.dat", 2, "SixSpawnTrigger");
    //ReadSpawnTriggers("../Bin/DataFiles/Runtime/Stage03/Spawns/Group04Second.dat", 2, "SevenSpawnTrigger", 1);
    //ReadSpawnTriggers("../Bin/DataFiles/Runtime/Stage03/Spawns/Group04Third.dat", 2, "EightSpawnTrigger", 1);



    // S1
    ReadSpawnTriggers("../Bin/DataFiles/Runtime/Stage01/Spawns/First.dat", "FirstSpawnTrigger", 0);
    // ReadSpawnTriggers("../Bin/DataFiles/SpawnTrigger_Scene01_Second.dat");
    ReadSpawnTriggers("../Bin/DataFiles/Runtime/Stage01/Spawns/Chang01.dat", "SecondSpawnTrigger", 0);
    ReadSpawnTriggers("../Bin/DataFiles/Runtime/Stage01/Spawns/ArrowRed02.dat", "ThridSpawnTrigger", 0);

    // S2
    ReadSpawnTriggers("../Bin/DataFiles/Runtime/Stage02/Spawns/ArrowYellowRed.dat", "FourSpawnTrigger", 1, 3);
    ReadSpawnTriggers("../Bin/DataFiles/Runtime/Stage02/Spawns/ChangRedHorse.dat", "FivSpawnTrigger", 1);

    // S3
    ReadSpawnTriggers("../Bin/DataFiles/Runtime/Stage03/Spawns/Group04.dat", "SixSpawnTrigger", 2);
    ReadSpawnTriggers("../Bin/DataFiles/Runtime/Stage03/Spawns/Group04Second.dat", "SevenSpawnTrigger",2, 1);
    ReadSpawnTriggers("../Bin/DataFiles/Runtime/Stage03/Spawns/Group04Third.dat", "EightSpawnTrigger", 2, 1);

    return S_OK;
}

void LevelGamePlay::ReadSpawnTriggers(string strFilePath, string strSpawnTriggerTag, _int iNavMeshIdx, _int iDir)
{
    static _int g_iNum = 0;

    ifstream InFile(strFilePath.c_str(), ios::in | ios_base::binary);
    if (!InFile.is_open())
    {
        SHOW_ERROR_MESSAGE("ReadSpawnTriggers Error!");
        return;
    }

    _int iSpawnerCnt;
    _int iRotType;
    _vector vCenter;
    _vector vExtents;

    InFile.read((_char*)&iSpawnerCnt, sizeof _int);
    InFile.read((_char*)&iRotType, sizeof _int);
    InFile.read((_char*)&vCenter, sizeof _vector);
    InFile.read((_char*)&vExtents, sizeof _vector);

    Trigger::TRIGGER_DESC SpawnTriggerDesc{};
    SpawnTriggerDesc.eTriggerType = Trigger::TRIGGER_TYPE::TYPE_SPAWN_TRIGGER;
    SpawnTriggerDesc.bUseSpawnPos = true;
    SpawnTriggerDesc.fRotSpeedPerSec = 0.f;
    SpawnTriggerDesc.fSpeedPerSec = 0.f;
    SpawnTriggerDesc.strObjectTag = strSpawnTriggerTag;
    SpawnTriggerDesc.iLevelIndex = LEVEL_GAMEPLAY;

    XMStoreFloat3(&SpawnTriggerDesc.vSpawnPos, vCenter);
    XMStoreFloat3(&SpawnTriggerDesc.vExtents, vExtents);

    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_SpawnTrigger"), LEVEL_GAMEPLAY, TEXT("SpawnTrigger"), &SpawnTriggerDesc)))
    {
        SHOW_ERROR_MESSAGE("ReadSpawnTriggers Prototype_GameObject_SpawnTrigger Error!");
        return;

    }

    SpawnTrigger* pCurSpawnTrigger = static_cast<SpawnTrigger*>(gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, LEVEL_GAMEPLAY, TEXT("SpawnTrigger")));

    vector<pair<_vector, _int>> SpawnerInfos;
    vector<Spawner::SPAWNER_DESC> Descs;

    for (_int i = 0; i < iSpawnerCnt; ++i)
    {
        _vector vSpawnerPos;
        _int iSpawnerType;
        InFile.read((_char*)&vSpawnerPos, sizeof _vector);
        InFile.read((_char*)&iSpawnerType, sizeof _int);

        SpawnerInfos.push_back({ vSpawnerPos, iSpawnerType });

        Spawner::SPAWNER_DESC desc;
        desc.bUseSpawnPos = true;
        desc.fRotSpeedPerSec = 0.f;
        desc.fSpeedPerSec = 0.f;
        desc.strObjectTag = "Spawner";

        // enum ROT_TYPE { ROT_LEFT, ROT_BACK, ROT_RIGHT, ROT_FRONT, ROT_NONE, };
        if (iDir == -1)
        {
            desc.iInitRotType = iRotType;
        }
        else
        {
            desc.iInitRotType = iDir;
        }


        desc.iLevelIndex = LEVEL_GAMEPLAY;
        XMStoreFloat3(&desc.vSpawnPos, SpawnerInfos[i].first);
        Descs.push_back(desc);
    }

    for (_int i = 0; i < Descs.size(); ++i)
    {
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Spawner"), LEVEL_GAMEPLAY, TEXT("Layer_Spawner"), &Descs[i])))
        {
            SHOW_ERROR_MESSAGE("ReadSpawnTriggers Prototype_GameObject_Spawner Error!");
            return;
        }

        Spawner* pSpawner = static_cast<Spawner*>(gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, LEVEL_GAMEPLAY, TEXT("Layer_Spawner")));
        pSpawner->SetSpawnMonsterType(static_cast<SPAWN_MONSTER_TYPE>(SpawnerInfos[i].second));
        pSpawner->SetSpawnNavMeshIdx(iNavMeshIdx);

        pCurSpawnTrigger->AddOwnSpawner(pSpawner);
    }
}

HRESULT LevelGamePlay::LoadInterMove()
{
    // S1 -> S2
    ReadInterMoves("../Bin/DataFiles/Runtime/Stage01/Transitions/ToStage02.dat", 0);

    ReadInterMoves("../Bin/DataFiles/Runtime/Stage02/Transitions/ToStage03.dat", 1);

    ReadInterMoves("../Bin/DataFiles/Runtime/Stage03/Transitions/ToBoss.dat", 2);

    return S_OK;
}

void LevelGamePlay::ReadInterMoves(string strFilePath, _int iIdx)
{
    static _int g_Num = 0;

    ifstream InFile(strFilePath.c_str(), ios::in | ios_base::binary);
    if (!InFile.is_open())
    {
        SHOW_ERROR_MESSAGE("Read InterMove Error!");
        return;
    }

    _int iSpawnerCnt;
    _int iRotType;
    _vector vCenter;
    _vector vExtents;

    InFile.read((_char*)&iSpawnerCnt, sizeof _int); // <- not use
    InFile.read((_char*)&iRotType, sizeof _int);
    InFile.read((_char*)&vCenter, sizeof _vector);
    InFile.read((_char*)&vExtents, sizeof _vector);


    InterMove::INTER_MOVE_DESC InterMoveDesc;
    InterMoveDesc.eTriggerType = Trigger::TYPE_INTER_MOVE;
    InterMoveDesc.bUseSpawnPos = true;
    InterMoveDesc.fRotSpeedPerSec = 0.f;
    InterMoveDesc.fSpeedPerSec = 0.f;
    InterMoveDesc.strObjectTag = "InterMove" + to_string(g_Num++);
    InterMoveDesc.iLevelIndex = LEVEL_GAMEPLAY;


    XMStoreFloat3(&InterMoveDesc.vSpawnPos, vCenter);
    XMStoreFloat3(&InterMoveDesc.vExtents, vExtents);


    vector<Spawner::SPAWNER_DESC> Descs;
    _vector vInterMoveEndPos;
    _int iDummy;

    InFile.read((_char*)&vInterMoveEndPos, sizeof _vector);
    InFile.read((_char*)&iDummy, sizeof _int); // <- not use



    XMStoreFloat3(&InterMoveDesc.vMoveEndPos, vInterMoveEndPos);

    if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_InterMove"), LEVEL_GAMEPLAY, TEXT("Layer_InterMove"), &InterMoveDesc)))
    {
        SHOW_ERROR_MESSAGE("Read Prototype_GameObject_InterMove Error!");
        return;

    }

    InterMove* pInterMove = static_cast<InterMove*>(gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, LEVEL_GAMEPLAY, TEXT("Layer_InterMove")));
    pInterMove->SetInterMoveIdx(InterMove::INTER_MOVE_IDX(iIdx));

    Spawner::SPAWNER_DESC desc;
    desc.bUseSpawnPos = true;
    desc.fRotSpeedPerSec = 0.f;
    desc.fSpeedPerSec = 0.f;
    desc.strObjectTag = "Spawner";
    desc.iInitRotType = iRotType;
    XMStoreFloat3(&desc.vSpawnPos, vInterMoveEndPos);
    Descs.push_back(desc);

    for (_int i = 0; i < Descs.size(); ++i)
    {
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_InterMoveEndPos"), LEVEL_GAMEPLAY, TEXT("Layer_InterMoveEndPos"), &Descs[i])))
        {
            SHOW_ERROR_MESSAGE("Read Prototype_GameObject_InterMoveEndPos Error!");
            return;
        }

        InterMoveEndPos* pInterMoveEndPos = static_cast<InterMoveEndPos*>(gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, LEVEL_GAMEPLAY, TEXT("Layer_InterMoveEndPos")));
        pInterMove->SetInterMoveEndPos(pInterMoveEndPos);
    }
}

HRESULT LevelGamePlay::LoadPointLights()
{
    if (FAILED(ReadPointlights("../Bin/DataFiles/Runtime/Stage01/Lighting/PointLights.dat", TEXT("Layer_S1Torch"), TEXT("Layer_S1TorchEffect"), "S1TorchLight")))
        return E_FAIL;

    if (FAILED(ReadPointlights("../Bin/DataFiles/Runtime/Stage02/Lighting/PointLights.dat", TEXT("Layer_S2Torch"), TEXT("Layer_S2TorchEffect"), "S2TorchLight")))
        return E_FAIL;

    if (FAILED(ReadPointlights("../Bin/DataFiles/Runtime/Stage03/Lighting/PointLights.dat", TEXT("Layer_S3Torch"), TEXT("Layer_S3TorchEffect"), "S3TorchLight")))
        return E_FAIL;

    return S_OK;
}

#include <string>
#include <codecvt>
#include <locale>


HRESULT LevelGamePlay::ReadPointlights(string strFilePath, const _wstring& strLayerTagTorch, const _wstring& strLayerTagTorchEffect, const string& lightPrefix)
{
    ifstream InFile(strFilePath.c_str(), ios::in | ios_base::binary);
    if (!InFile.is_open())
    {
        SHOW_ERROR_MESSAGE("PointLights Error!");
        return E_FAIL;
    }

    _int iSize;
    InFile.read((_char*)&iSize, sizeof _int);

    for (_int i = 0; i < iSize; ++i)
    {
        _float3 vPos;
        _float3 vEx;

        InFile.read((_char*)&vPos, sizeof _float3);
        InFile.read((_char*)&vEx, sizeof _float3);

        LIGHT_DESC	LightDesc{};
        LightDesc.eType = LIGHT_DESC::TYPE_POINT;
        LightDesc.vDiffuse = _float4(1.15f, 0.55f, 0.18f, 1.0f);
        LightDesc.vAmbient = _float4(0.12f, 0.10f, 0.08f, 1.0f);
        LightDesc.vSpecular = _float4(0.2f, 0.1f, 0.04f, 1.f);
        LightDesc.fRange = 9.f;
        LightDesc.vPosition = { vPos.x, vPos.y, vPos.z, 1.f };

        LightDesc.strLightName = lightPrefix + to_string(i);

        if (FAILED(gameInstance->AddLight(LightDesc)))
            return E_FAIL;

        gameInstance->DisablePointLight(LightDesc.strLightName);

        GameObject::GAMEOBJECT_DESC Desc = {};
        Desc.bUseSpawnPos = true;
        Desc.fRotSpeedPerSec = 0.f;
        Desc.fSpeedPerSec = 0.f;
        Desc.iLevelIndex = LEVEL_GAMEPLAY;
        Desc.strObjectTag = "Torch" + to_string(i);
        Desc.vSpawnPos = vPos;

        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Torch"), LEVEL_GAMEPLAY, strLayerTagTorch, &Desc)))
            return E_FAIL;

        // TorchFire
        {
            TorchFire::TORCH_FIRE_DESC Desc = {};
            Desc.bUseSpawnPos = true;
            Desc.strObjectTag = "TorchFire" + to_string(i);
            Desc.fSpeedPerSec = 0.f;
            Desc.fRotSpeedPerSec = 0.f;
            Desc.iLevelIndex = LEVEL_GAMEPLAY;
            Desc.vSpawnPos = vPos;
            Desc.fNoiseMax = 3.f;

            if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_TorchFire"), LEVEL_GAMEPLAY, strLayerTagTorchEffect, &Desc)))
                return E_FAIL;

    /*        static_cast<CTorchFire*>(m_pGameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, Desc.iLevelIndex, TEXT("Layer_Torch")))->SetActive(1);*/
        }
    }

    return S_OK;
}

HRESULT LevelGamePlay::LoadUITrigger()
{
    if (FAILED(ReadUITrigger("../Bin/DataFiles/Runtime/Stage01/Triggers/UI.dat", TEXT("Layer_S1UITrigger"), "S1UITrigger")))
        return E_FAIL;

    if (FAILED(ReadUITrigger("../Bin/DataFiles/Runtime/Stage02/Triggers/UI.dat", TEXT("Layer_S2UITrigger"), "S2UITrigger")))
        return E_FAIL;

    if (FAILED(ReadUITrigger("../Bin/DataFiles/Runtime/Stage03/Triggers/UI.dat", TEXT("Layer_S3UITrigger"), "S3UITrigger")))
        return E_FAIL;

    return S_OK;
}

HRESULT LevelGamePlay::ReadUITrigger(string strFilePath, const _wstring& strUITriggerLayerTag, string strUITriggerObjTag)
{
    static _int g_iNum = 0;

    ifstream InFile(strFilePath.c_str(), ios::in | ios_base::binary);
    if (!InFile.is_open())
    {
        SHOW_ERROR_MESSAGE("PointLights Error!");
        return E_FAIL;
    }

    _int iSize;
    InFile.read((_char*)&iSize, sizeof _int);

    for (_int i = 0; i < iSize; ++i)
    {
        _float3 vPos;
        _float3 vEx;

        InFile.read((_char*)&vPos, sizeof _float3);
        InFile.read((_char*)&vEx, sizeof _float3);

        Trigger::TRIGGER_DESC Desc = {};
        Desc.bUseSpawnPos = true;
        Desc.fRotSpeedPerSec = 0.f;
        Desc.fSpeedPerSec = 0.f;
        Desc.iLevelIndex = LEVEL_GAMEPLAY;
        Desc.strObjectTag = "UITrigger" + to_string(g_iNum++);
        Desc.vSpawnPos = vPos;
        Desc.vCenter = vPos;
        Desc.vExtents = vEx;

        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_UITrigger"), Desc.iLevelIndex, strUITriggerLayerTag, &Desc)))
            return E_FAIL;
    }

    return S_OK;
}

unique_ptr<LevelGamePlay> LevelGamePlay::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
    auto pInst = make_unique<LevelGamePlay>(pDevice, pContext);

    if (FAILED(pInst->Initialize()))
    {
        SHOW_ERROR_MESSAGE("Failed to Created : CLevel_GamePlay");
        return nullptr;
    }

    return pInst;
}

LevelGamePlay::~LevelGamePlay() = default;

