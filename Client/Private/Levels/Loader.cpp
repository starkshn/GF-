#include "pch.h"
#include "VIBufferTerrain.h"
#include "Loader.h"
#include "GameInstance.h"
#include "BackGround.h"
#include "Terrain.h"
#include "Shader.h"
#include "CameraFree.h"
#include "Model.h"


// ================================================================================
// LEVEL_GAMEPLAY


// ========================================
// Components
// ========================================
#include "Navigation.h"

// ========================================
// TestPlayer
// ========================================
#include "TestPlayer.h"
#include "TestPlayerBody.h"
#include "TestPlayerWeapon.h"


// ========================================
// Player
// ========================================
#include "Player.h"
#include "PlayerBody.h"
#include "PlayerWeapon.h"

// ========================================
// Stages
// ========================================
#include "Stage01.h"

// ========================================
// Monsters
// ========================================
#include "Monster01.h"
#include "MonsterBody01.h"
#include "Monster02.h"
#include "MonsterBody02.h"
#include "MonsterWeapon01.h"
#include "MonsterWeapon02.h"
#include "Monster03.h"
#include "MonsterBody03.h"
#include "MonsterWeapon03.h"
#include "Monster04.h"
#include "MonsterBody04.h"
#include "MonsterWeapon04.h"
#include "Monster05.h"
#include "MonsterBody05.h"
#include "MonsterWeapon05.h"
#include "Monster06.h"
#include "MonsterBody06.h"
#include "MonsterWeapon06.h"

#include "Boss.h"
#include "BossBody.h"
#include "BossWeapon.h"

// ========================================
// SkyBox
// ========================================
#include "VIBufferSkyBox.h"
#include "SkyBox.h"


// ========================================
// Trigger
// ========================================
#include "SpawnTrigger.h"
#include "Spawner.h"
#include "InterMove.h"
#include "InterMoveEndPos.h"
#include "UITrigger.h"

// ========================================
// Projectile
// ========================================
#include "Bullet.h"
#include "Arrow.h"
#include "PlayerBullet.h"
#include "MonsterBullet.h"

// ========================================
// Particles
// ========================================
#include "VIBufferParticleRect.h"
#include "VIBufferParticlePoint.h"
#include "GameControls.h"
#include "ParticlePlayerGunFire.h"
#include "ParticleMonsterHit.h"
#include "ParticleWall.h"
#include "ParticleMonsterSpawn.h"
#include "ParticleProjectileHit.h"
#include "ParticleBossRock.h"
#include "ParticleBossRockDust.h"
#include "ParticleBossSmash.h"
#include "ParticleBossSmashDust.h"
#include "ParticleBossWalk.h"
#include "ParticleMonsterDead.h"
#include "ParticleBossRockCol.h"
#include "ParticleBossRockColDust.h"
#include "ParticleBossRockColDustLighting.h"
#include "ParticleFollowLightingDust.h"
#include "ParticleMonsterChase.h"

// ========================================
// Effect
// ========================================
#include "Effect.h"
#include "EffectProjectileWallHit.h"
#include "EffectProjectileWallHitFront.h"
#include "EffectProjectileMonsterHit.h"
#include "EffectProjectileWallHitSpot.h"
#include "EffectBullet.h"
#include "EffectBulletTrail.h"
#include "EffectBossRockAlert.h"
#include "EffectBossRockAlertFinal.h"
#include "EffectFollowLighting.h"
#include "EffectCircle1004.h"
#include "EffectHit1004.h"
#include "EffectSphere1004.h"
#include "TestEffect.h"

#include "TestTrail.h"
#include "SwordTrail.h" // 휘두를 때
#include "PiercingTrail.h" // 찌를 때 때
#include "PiercingSwingTrail.h" // Red가 창 휘두를 때
#include "ChaseTrail.h" // 쫒을 때

#include "Monster03Fire.h"
#include "Monster04Fire.h"

#include "ProjectileTrail.h"
#include "EffectMuzzle.h"
#include "BulletHit.h"

#include "BossEyeTrail.h"
#include "TorchFire.h"
#include "DoorEffect.h"
#include "EffectRoarNoise.h"

// ========================================
// Wall
// ========================================
#include "WallAABB.h"


// ========================================
// UI
// ========================================
#include "UIParent.h"
#include "TestPanel.h"
#include "UIPlayerInfoBG.h"
#include "UIPlayerTex.h"
#include "UIPlayerHPBarBG.h"
#include "UIFont.h"
#include "UIHPBar.h"
#include "UIBG.h"
#include "UITex.h"
#include "UIDamageFont.h"
#include "UIObject.h"
#include "LoadingColor.h"
#include "UITexPerspective.h"
#include "Torch.h"
#include "ToonSphere.h"
#include "UICrossHair.h"
#include "UIHPVertical.h"

// LEVEL_GAMEPLAY
// ================================================================================



// ================================================================================
// LEVEL_BOSS
#include "BossStage.h"
#include "DebugCamera.h"
#include "BossRock.h"
#include "Meteor.h"
#include "BossEye.h"






// LEVEL_BOSS
// ================================================================================





Loader::Loader(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    : device{ pDevice }
    , deviceContext{ pContext }
    , gameInstance{GameInstance::GetInstance()}
{
}


//typedef unsigned(__stdcall* _beginthreadex_proc_type)(void*);
_uint APIENTRY LoadingMain(void* pArg)
{
    Loader* pLoader = static_cast<Loader*>(pArg);



    // 비정상 종료 일때 return 1을 해준다.
    if (FAILED(pLoader->Loading()))
        return 1;



    return 0;
}

HRESULT Loader::Initialize(LEVELID eNextLevelID)
{
    nextLevelID = eNextLevelID;

    totalSteps = nextLevelID == LEVEL_GAMEPLAY ? 19 : (nextLevelID == LEVEL_BOSS ? 6 : 1);

    hThread = (HANDLE)_beginthreadex(nullptr, 0, LoadingMain, this, 0, nullptr);

    if (0 == hThread)
        return E_FAIL;

    return S_OK;
}

#ifdef _DEBUG

void Loader::Show_Debug()
{
    SetWindowText(g_hWnd, loadingText.load());
}

#endif

HRESULT Loader::Loading()
{
    const HRESULT comResult = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    HRESULT result = comResult;
    if (SUCCEEDED(comResult))
    {
        switch (nextLevelID)
        {
        case LEVEL_LOGO: result = LoadingLevelLogo(); break;
        case LEVEL_GAMEPLAY: result = LoadingLevelGamePlay(); break;
        case LEVEL_BOSS: result = LoadingLevelBoss(); break;
        default: result = E_INVALIDARG; break;
        }
        CoUninitialize();
    }

    if (SUCCEEDED(result))
        completedSteps.store(totalSteps);
    loadingText.store(SUCCEEDED(result) ? TEXT("Loading complete.") : TEXT("Loading failed."));
    loadingResult.store(result);
    return result;
}

void Loader::UpdateProgressUI()
{
    auto loadingBar = dynamic_cast<LoadingColor*>(gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, LEVEL_GLOBAL, TEXT("Layer_LoadingColor")));
    if (loadingBar)
    {
        loadingBar->SetTotLoadCnt(totalSteps);
        loadingBar->SetcurLoadCnt(completedSteps.load());
    }
}

void Loader::Render()
{

}

HRESULT Loader::LoaReadyLoad()
{
    return S_OK;
}

HRESULT Loader::LoadingLevelLogo()
{
    loadingText.store(TEXT("텍스쳐를 로딩중입니다."));
    //if (FAILED(m_pGameInst->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_Logo"), CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/resources/Textures/Default_BG.png")))))
    //    return E_FAIL;

    // Shader 로드
    {
        // InputLayout을 만들기 위한 DESC를 일단 임시적으로 이곳에서 만들어 준다.
        // 아래 부분 수정 예정(240930) -> 이제 Engine에서 D3D11_INPUT_ELEMENT_DESC를 만들어서 가져다가 쓴다.

        // ID3D11_INPUT_ELEMENT_DESC 선언 어쩌구 이제 안해도됨.
        {
            //if (FAILED(m_pGameInst->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Shader_VtxPosTex"), CShader::Create(m_pDevice, m_pContext, TEXT("../Bin/ShaderFiles/SpriteEffects.hlsl"), VTX_POSTEX::Elements, VTX_POSTEX::iNumElements))))
            //    return E_FAIL;
        }

    }

    loadingText.store(TEXT("모델(을)를 로딩중입니다."));
    // 컴포넌트로 들어갈 VIBuffer_Rect 로드
    {
        // For. Prototype_Component_VIBuffer_Rect
        //if (FAILED(m_pGameInst->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_VIBuffer_Rect"), CVIBufferRect::Create(m_pDevice, m_pContext))))
        //    return E_FAIL;
    }


    loadingText.store(TEXT("객체원형(을)를 로딩중입니다."));
    // 실제 객체 원형 로드
    {
        // Prototype_GameObject_BackGround
        // 프로토 타입 객체르 만들어준다. 즉, origin 객체를 만든다.
    /*    if (FAILED(m_pGameInst->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_BackGround"), CBackGround::Create(m_pDevice, m_pContext))))
            return E_FAIL;*/
    }

    loadingText.store(TEXT("로딩이 완료되었습니다."));


    return S_OK;
}

HRESULT Loader::LoadingLevelGamePlay()
{
    _int iCur = 0;



    // Shader
    loadingText.store(TEXT("Loading Shaders..."));
    if (FAILED(LoadLevelGlobalShaders()))
        return E_FAIL;
    completedSteps.store(++iCur);


    // Components
    loadingText.store(TEXT("Loading Components..."));
    if (FAILED(LoadLevelGlobalComponents()))
        return E_FAIL;
    completedSteps.store(++iCur);


    loadingText.store(TEXT("Loading Player..."));
    if (FAILED(LoadLevelGlobalPlayer()))
        return E_FAIL;
    completedSteps.store(++iCur);


    loadingText.store(TEXT("Loading Stages..."));
    if (FAILED(LoadGamePlayStages()))
        return E_FAIL;
    completedSteps.store(++iCur);

    // Camera
    loadingText.store(TEXT("Loading Camera..."));
    if (FAILED(LoadLevelGlobalCamera()))
        return E_FAIL;
    completedSteps.store(++iCur);

    loadingText.store(TEXT("Loading Terrain..."));
    if (FAILED(LoadGamePlayTerrain()))
        return E_FAIL;
    completedSteps.store(++iCur);

    loadingText.store(TEXT("Loading SkyBox..."));
    if (FAILED(LoadGamePlaySkyBox()))
        return E_FAIL;
    completedSteps.store(++iCur);


    loadingText.store(TEXT("Loading Torch..."));
    if (FAILED(LoadLevelGlobalTorch()))
        return E_FAIL;
    if (FAILED(LoadLevelGlobalToonSphere()))
        return E_FAIL;
    completedSteps.store(++iCur);

    loadingText.store(TEXT("Loading Monster..."));
    if (FAILED(LoadLevelGlobalMonsters()))
        return E_FAIL;
    completedSteps.store(++iCur);


    loadingText.store(TEXT("Loading Triggers..."));
    if (FAILED(LoadLevelGlobalTriggers()))
        return E_FAIL;
    completedSteps.store(++iCur);

    loadingText.store(TEXT("Loading Projectiles..."));
    if (FAILED(LoadLevelGlobalProjectiles()))
        return E_FAIL;
    completedSteps.store(++iCur);

    loadingText.store(TEXT("Loading Effects..."));
    if (FAILED(LoadLevelGlobalEffect()))
        return E_FAIL;
    completedSteps.store(++iCur);


    loadingText.store(TEXT("Loading Particles..."));
    if (FAILED(LoadLevelGlobalParticles()))
        return E_FAIL;
    completedSteps.store(++iCur);

    loadingText.store(TEXT("Loading WallAABB..."));
    if (FAILED(LoadGamePlayWallAABB()))
        return E_FAIL;
    completedSteps.store(++iCur);

    loadingText.store(TEXT("Loading Effect Models..."));
    if (FAILED(LoadLevelGlobalEffectModel()))
        return E_FAIL;
    completedSteps.store(++iCur);

    loadingText.store(TEXT("Loading Effect Trails..."));
    if (FAILED(LoadLevelGlobalEffectTrail()))
        return E_FAIL;
    completedSteps.store(++iCur);

    loadingText.store(TEXT("Loading UIs..."));
    if (FAILED(LoadLevelGlobalUI()))
        return E_FAIL;
    completedSteps.store(++iCur);







    // TestPlayer
    {
        _matrix PreTransformMatrix = XMMatrixRotationY(XMConvertToRadians(180.f));
        vector<_int> vec = { -1 };
        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GAMEPLAY, TEXT("Prototype_Component_Model_Fiona"), Model::Create(device.Get(), deviceContext.Get(), Model::TYPE_ANIM, "../Bin/resources/Models/Fiona/Fiona.fbx", PreTransformMatrix, vec, false, false))))
            return E_FAIL;

        /* For.Prototype_GameObject_TestPlayer */
        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GAMEPLAY, TEXT("Prototype_GameObject_TestPlayer"), TestPlayer::Create(device.Get(), deviceContext.Get())))) return E_FAIL;

        /* For.Prototype_GameObject_TestPlayerBody */
        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GAMEPLAY, TEXT("Prototype_GameObject_TestPlayerBody"), TestPlayerBody::Create(device.Get(), deviceContext.Get())))) return E_FAIL;

        /* For.Prototype_GameObject_TestPlayerWeapon */
        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GAMEPLAY, TEXT("Prototype_GameObject_TestPlayerWeapon"), TestPlayerWeapon::Create(device.Get(), deviceContext.Get())))) return E_FAIL;
    }

    completedSteps.store(++iCur);

    // ForkLift
    {
        vector<_int> vec = { -1 };
        _matrix PreTransformMatrix = XMMatrixScaling(0.01f, 0.01f, 0.01f) * XMMatrixRotationY(XMConvertToRadians(180.f));
        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GAMEPLAY, TEXT("Prototype_Component_Model_ForkLift"), Model::Create(device.Get(), deviceContext.Get(), Model::TYPE_NONANIM, "../Bin/resources/Models/ForkLift/ForkLift.fbx", PreTransformMatrix, vec, false, false))))
            return E_FAIL;
    }

    completedSteps.store(++iCur);



    return S_OK;
}

HRESULT Loader::LoadingLevelBoss()
{

    _int iCur = 0;






    loadingText.store(TEXT("Loading Level Boss Camera..."));
    if (FAILED(LoadLevelBossCamera()))
        return E_FAIL;
    completedSteps.store(++iCur);

    loadingText.store(TEXT("Loading Level Boss Player..."));
    if (FAILED(LoadLevelBossPlayer()))
        return E_FAIL;
    completedSteps.store(++iCur);

    loadingText.store(TEXT("Loading Level Boss Stages..."));
    if (FAILED(LoadLevelBossStages()))
        return E_FAIL;
    completedSteps.store(++iCur);

    loadingText.store(TEXT("Loading Level Boss Boss..."));
    if (FAILED(LoadLevelBossBoss()))
        return E_FAIL;
    completedSteps.store(++iCur);

    loadingText.store(TEXT("Loading Level SkyBox..."));
    if (FAILED(LoadLevelBossSkyBox()))
        return E_FAIL;
    completedSteps.store(++iCur);

    loadingText.store(TEXT("Loading Level Projectile..."));
    if (FAILED(LoadLevelBossProjectile()))
        return E_FAIL;
    completedSteps.store(++iCur);

    loadingText.store(TEXT("Loading Level Boss Compolete!!!"));



    return S_OK;
}

HRESULT Loader::LoadLevelGlobalPlayer()
{

    // Load Models...
    {
        // 1202_Right, 기본 딱총
        // 애니매이션 1, 3번 못 씀
        {
            _matrix PreTransformMatrix = XMMatrixIdentity();
            vector<_int> UselessAnimIndex = { 1, 3 };
            PreTransformMatrix = XMMatrixRotationY(XMConvertToRadians(180.f)) * XMMatrixTranslation(0.f, 0.f, 0.f);
            if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Model_Player_1201"), Model::Create(device.Get(), deviceContext.Get(), Model::TYPE_ANIM, "../Bin/resources/Models/GF_Player/1201_Right/1201_Right.dat", PreTransformMatrix, UselessAnimIndex, true, true, false, "1201_Right"))))
                return E_FAIL;
        }



        // 1004_Right, 불꽃 비늘
        // 애니매이션 0, 2, 3번 못 씀
        {
            vector<_int> Useless = { 0, 2, 3 };
            _matrix PreTransformMatrix = XMMatrixIdentity();
            PreTransformMatrix = XMMatrixRotationY(XMConvertToRadians(180.f)) * XMMatrixTranslation(0.08f, 0.0f, 0.08f);
            if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Model_Player_1004"), Model::Create(device.Get(), deviceContext.Get(), Model::TYPE_ANIM, "../Bin/resources/Models/GF_Player/1004_Right/1004_Right.dat", PreTransformMatrix, Useless, true, true, true, "1004_Right"))))
                return E_FAIL;
        }


        // 1503_Right
        // 애니매이션 : 0번 못씀, 1번 RELOAD, 2번 못씀, 3번 FIRE, 4, 5번 못 씀
        {
            // _matrix PreTransformMatrixO = XMMatrixIdentity();
            // CConverter::GetInstance()->ExportAssetFile("../Bin/resources/Models/GF_Player/1503_Right/1503_Right.fbx", "../Bin/resources/Models/GF_Player/1503_Right/1503_Right.dat", CModel::TYPE_ANIM, PreTransformMatrixO);

            vector<_int> Useless = { -1 };
            _matrix PreTransformMatrix = XMMatrixIdentity();
            PreTransformMatrix = XMMatrixRotationY(XMConvertToRadians(180.f));
            if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Model_Player_1503"), Model::Create(device.Get(), deviceContext.Get(), Model::TYPE_ANIM, "../Bin/resources/Models/GF_Player/1503_Right/1503_Right.dat", PreTransformMatrix, Useless, true, true, true, "1503_Right"))))
                return E_FAIL;
        }


        // 1508_Right
        //
        {
            vector<_int> Useless = { -1 };
            _matrix PreTransformMatrix = XMMatrixIdentity();
            PreTransformMatrix = XMMatrixRotationY(XMConvertToRadians(180.f)) * XMMatrixTranslation(0.0f, 0.0f, -0.3f);;
            if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Model_Player_1508"), Model::Create(device.Get(), deviceContext.Get(), Model::TYPE_ANIM, "../Bin/resources/Models/GF_Player/1508_Right/1508_Right.dat", PreTransformMatrix, Useless, true, true, true, "1508_Right"))))
                return E_FAIL;
        }


    }

    // Load Objects...
    {
        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Player"), Player::Create(device.Get(), deviceContext.Get())))) return E_FAIL;

        /* For.Prototype_GameObject_TestPlayerBody */
        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_PlayerBody"), PlayerBody::Create(device.Get(), deviceContext.Get())))) return E_FAIL;
        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_PlayerWeapon"), PlayerWeapon::Create(device.Get(), deviceContext.Get())))) return E_FAIL;
    }

    return S_OK;
}

HRESULT Loader::LoadGamePlayStages()
{
    // _matrix PreTransformMatrix = XMMatrixIdentity();

    _matrix PreTransformMatrix = XMMatrixRotationY(XMConvertToRadians(180.f)) * XMMatrixTranslation(-19.f, 0.f, 3.f);
    // _matrix PreTransformMatrix = XMMatrixRotationY(XMConvertToRadians(180.f));

    // CConverter::GetInstance()->ExportAssetFile("../Bin/Resources/Models/GF_Stages/Stage01/Stage01.fbx", "../Bin/Resources/Models/GF_Stages/Stage01/Stage01.dat", CModel::TYPE_ANIM, PreTransformMatrix);

    vector<_int> Useless = { -1 };
    if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GAMEPLAY, TEXT("Prototype_Component_Model_Stage01"), Model::Create(device.Get(), deviceContext.Get(), Model::TYPE_NONANIM, "../Bin/Resources/Models/GF_Stages/Stage01/Stage01.fbx", PreTransformMatrix, Useless, false))))
        return E_FAIL;

    if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GAMEPLAY, TEXT("Prototype_GameObject_Stage01"), Stage01::Create(device.Get(), deviceContext.Get()))))
        return E_FAIL;

    return S_OK;
}

HRESULT Loader::LoadLevelGlobalMonsters()
{
    // Monster01
    {
        // Prototype_Component_Model_Monster01
        vector<_int> Useless = { -1 };
        _matrix PreTransformMatrix = XMMatrixRotationY(XMConvertToRadians(180.f));
        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Model_Monster01"), Model::Create(device.Get(), deviceContext.Get(), Model::TYPE_ANIM, "../Bin/resources/Models/GF_Monsters/Monster01/Monster01.dat", PreTransformMatrix, Useless, false, true))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_MonsterBody01"), MonsterBody01::Create(device.Get(), deviceContext.Get()))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_MonsterWeapon01"), MonsterWeapon01::Create(device.Get(), deviceContext.Get()))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Monster01"), Monster01::Create(device.Get(), deviceContext.Get()))))
            return E_FAIL;


    }


    // Monster02
    {
        // Prototype_Component_Model_Monster01
        vector<_int> Useless = { -1 };
        _matrix PreTransformMatrix = XMMatrixRotationY(XMConvertToRadians(180.f));
        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Model_Monster02"), Model::Create(device.Get(), deviceContext.Get(), Model::TYPE_ANIM, "../Bin/resources/Models/GF_Monsters/Monster02/Monster02.dat", PreTransformMatrix, Useless, false, true))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_MonsterBody02"), MonsterBody02::Create(device.Get(), deviceContext.Get()))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_MonsterWeapon02"), MonsterWeapon02::Create(device.Get(), deviceContext.Get()))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Monster02"), Monster02::Create(device.Get(), deviceContext.Get()))))
            return E_FAIL;
    }

    // Monster03
    {
        vector<_int> Useless = { -1 };
        _matrix PreTransformMatrix = XMMatrixRotationY(XMConvertToRadians(180.f));
        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Model_Monster03"), Model::Create(device.Get(), deviceContext.Get(), Model::TYPE_ANIM, "../Bin/resources/Models/GF_Monsters/Monster03/Monster03.dat", PreTransformMatrix, Useless, false, true))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_MonsterBody03"), MonsterBody03::Create(device.Get(), deviceContext.Get()))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_MonsterWeapon03"), MonsterWeapon03::Create(device.Get(), deviceContext.Get()))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Monster03"), Monster03::Create(device.Get(), deviceContext.Get()))))
            return E_FAIL;
    }

    // Monster04
    {
        vector<_int> Useless = { -1 };
        _matrix PreTransformMatrix = XMMatrixRotationY(XMConvertToRadians(180.f));
        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Model_Monster04"), Model::Create(device.Get(), deviceContext.Get(), Model::TYPE_ANIM, "../Bin/resources/Models/GF_Monsters/Monster04/Monster04.dat", PreTransformMatrix, Useless, false, true))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_MonsterBody04"), MonsterBody04::Create(device.Get(), deviceContext.Get()))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_MonsterWeapon04"), MonsterWeapon04::Create(device.Get(), deviceContext.Get()))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Monster04"), Monster04::Create(device.Get(), deviceContext.Get()))))
            return E_FAIL;
    }

    // Monster05
    {
        vector<_int> Useless = { -1 };
        _matrix PreTransformMatrix = XMMatrixRotationY(XMConvertToRadians(180.f));
        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Model_Monster05"), Model::Create(device.Get(), deviceContext.Get(), Model::TYPE_ANIM, "../Bin/resources/Models/GF_Monsters/Monster05/Monster05.dat", PreTransformMatrix, Useless, false, true))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_MonsterBody05"), MonsterBody05::Create(device.Get(), deviceContext.Get()))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_MonsterWeapon05"), MonsterWeapon05::Create(device.Get(), deviceContext.Get()))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Monster05"), Monster05::Create(device.Get(), deviceContext.Get()))))
            return E_FAIL;
    }


    // Monster06
    {
        vector<_int> Useless = { -1 };
        _matrix PreTransformMatrix = XMMatrixRotationY(XMConvertToRadians(180.f));
        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Model_Monster06"), Model::Create(device.Get(), deviceContext.Get(), Model::TYPE_ANIM, "../Bin/Resources/Models/GF_Monsters/Monster08/Monster08.dat", PreTransformMatrix, Useless, false, true))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_MonsterBody06"), MonsterBody06::Create(device.Get(), deviceContext.Get()))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_MonsterWeapon06"), MonsterWeapon06::Create(device.Get(), deviceContext.Get()))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Monster06"), Monster06::Create(device.Get(), deviceContext.Get()))))
            return E_FAIL;
    }

    return S_OK;
}

HRESULT Loader::LoadGamePlayTerrain()
{
    // Terrain Textures
    {
        // 241025 Mask를 위해 dds파일 두장을 로드해준다.
        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GAMEPLAY, TEXT("Prototype_Component_Texture_Terrain"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/Terrain/Tile%d.dds"), 2)))) return E_FAIL;

        // Terrain Mask Texture
        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GAMEPLAY, TEXT("Prototype_Component_Texture_Terrain_Mask"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/Terrain/Mask.dds"), 1)))) return E_FAIL;

        /* For.Prototype_Component_Texture_Terrain_Brush */
        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GAMEPLAY, TEXT("Prototype_Component_Texture_Terrain_Brush"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/Terrain/Brush.png"), 1)))) return E_FAIL;

        // Terrain 높이맵 로드
        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GAMEPLAY, TEXT("Prototype_Component_VIBuffer_Terrain"), VIBufferTerrain::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/Terrain/Height.bmp"))))) return E_FAIL;
    }

    /* For.Prototype_GameObject_Terrain */
    if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GAMEPLAY, TEXT("Prototype_GameObject_Terrain"), Terrain::Create(device.Get(), deviceContext.Get()))))
        return E_FAIL;

    return S_OK;
}

HRESULT Loader::LoadGamePlaySkyBox()
{
    if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_SkyBox"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/SkyBox/Sky_%d.dds"), 4))))
        return E_FAIL;

    if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_VIBuffer_SkyBox"), VIBufferSkyBox::Create(device.Get(), deviceContext.Get()))))
        return E_FAIL;

    /* For.Prototype_GameObject_SkyBox */
    if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_SkyBox"), SkyBox::Create(device.Get(), deviceContext.Get()))))
        return E_FAIL;

    return S_OK;
}

HRESULT Loader::LoadLevelGlobalTriggers()
{
    if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_SpawnTrigger"), SpawnTrigger::Create(device.Get(), deviceContext.Get()))))
        return E_FAIL;

    if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Spawner"), Spawner::Create(device.Get(), deviceContext.Get()))))
        return E_FAIL;

    if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_InterMove"), InterMove::Create(device.Get(), deviceContext.Get()))))
        return E_FAIL;

    if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_UITrigger"), UITrigger::Create(device.Get(), deviceContext.Get()))))
        return E_FAIL;

    if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_InterMoveEndPos"), InterMoveEndPos::Create(device.Get(), deviceContext.Get()))))
        return E_FAIL;

    return S_OK;
}

HRESULT Loader::LoadLevelGlobalProjectiles()
{
    if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Arrow"), Arrow::Create(device.Get(), deviceContext.Get()))))
        return E_FAIL;

    if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Bullet"), Bullet::Create(device.Get(), deviceContext.Get()))))
        return E_FAIL;

    if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_PlayerBullet"), PlayerBullet::Create(device.Get(), deviceContext.Get()))))
        return E_FAIL;

    if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_MonsterBullet"), MonsterBullet::Create(device.Get(), deviceContext.Get()))))
        return E_FAIL;

    return S_OK;
}

HRESULT Loader::LoadLevelGlobalParticles()
{
    // Player Gun Fire
    {
        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_Explosion"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/PlayerEffect/GunFire/muzzle_orange.png"), 1))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_Snow"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/Snow/Snow.png"), 1))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Shader_VtxPointInstance"), Shader::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/ShaderFiles/InstancedParticles.hlsl"), VTX_POINT_INSTANCE::Elements, VTX_POINT_INSTANCE::iNumElements))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Shader_VtxPointInstance_PlayerGunFire"), Shader::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/ShaderFiles/MuzzleParticles.hlsl"), VTX_POINT_INSTANCE::Elements, VTX_POINT_INSTANCE::iNumElements))))
            return E_FAIL;

        VIBufferParticleInstance::PARTICLE_DESC			ExplosionDesc{};

        ExplosionDesc.iNumInstances = 1;
        ExplosionDesc.vCenter = _float3(0.f, 0.f, 0.f);
        ExplosionDesc.vRange = _float3(0.1f, 0.1f, 0.1f);
        ExplosionDesc.vSpeed = _float2(0.f, 0.f);
        ExplosionDesc.vLifeTime = _float2(0.2f, 0.21f);
        ExplosionDesc.vSize = _float2(0.7f, 0.71f);
        ExplosionDesc.vPivot = _float3(0.f, 0.0f, -1.f);
        ExplosionDesc.bIsLoop = false;

        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_VIBuffer_Particle_Explosion"), VIBufferParticlePoint::Create(device.Get(), deviceContext.Get(), ExplosionDesc))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_PlayerGunFire"), ParticlePlayerGunFire::Create(device.Get(), deviceContext.Get()))))
            return E_FAIL;
    }

    // Monster Hit Particle
    {
        VIBufferParticleInstance::PARTICLE_DESC			MonsterHitDesc{};

        MonsterHitDesc.iNumInstances = 22;
        MonsterHitDesc.vCenter = _float3(0.f, 0.f, 0.f);
        MonsterHitDesc.vRange = _float3(1.0f, 0.3f, 1.0f);
        MonsterHitDesc.vSpeed = _float2(9.f, 12.f);
        MonsterHitDesc.vLifeTime = _float2(0.25f, 0.5f);
        MonsterHitDesc.vSize = _float2(0.2f, 0.3f);
        MonsterHitDesc.vPivot = _float3(0.f, -1.0f, 0.f);
        MonsterHitDesc.bIsLoop = false;

        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_MonsterHit"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/PlayerEffect/ProjectileHit/particle_blue_02.png"), 1))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_VIBuffer_Particle_MonsterHit"), VIBufferParticlePoint::Create(device.Get(), deviceContext.Get(), MonsterHitDesc))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterHit"), ParticleMonsterHit::Create(device.Get(), deviceContext.Get()))))
            return E_FAIL;
    }

    // Wall
    {
        VIBufferParticleInstance::PARTICLE_DESC			SpawnDesc{};

        SpawnDesc.iNumInstances = 4;
        SpawnDesc.vCenter = _float3(0.f, 0.f, 0.f);
        SpawnDesc.vRange = _float3(1.f, 0.3f, 1.f);
        SpawnDesc.vSpeed = _float2(5.f, 20.f);
        SpawnDesc.vLifeTime = _float2(0.25f, 0.35f);
        SpawnDesc.vSize = _float2(0.1f, 0.4f);
        SpawnDesc.vPivot = _float3(0.f, -1.0f, 0.f);
        SpawnDesc.bIsLoop = false;

        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_VIBuffer_Particle_WallHit"), VIBufferParticlePoint::Create(device.Get(), deviceContext.Get(), SpawnDesc))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_WallHit"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/WallHitEffect/GW_2202_glow_006.png"), 1))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Shader_VtxPointInstance_WallHit"), Shader::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/ShaderFiles/SurfaceImpactParticles.hlsl"), VTX_POINT_INSTANCE::Elements, VTX_POINT_INSTANCE::iNumElements))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_WallHit"), ParticleWall::Create(device.Get(), deviceContext.Get()))))
            return E_FAIL;
    }

    // MonsterSpawn
    {
        VIBufferParticleInstance::PARTICLE_DESC			SpawnDesc{};

        SpawnDesc.iNumInstances = 50;
        SpawnDesc.vCenter = _float3(0.f, 0.f, 0.f);
        SpawnDesc.vRange = _float3(2.5f, 1.f, 2.5f);
        SpawnDesc.vSpeed = _float2(1.f, 2.f);
        SpawnDesc.vLifeTime = _float2(1.0f, 1.5f);
        SpawnDesc.vSize = _float2(1.f, 1.5f);
        SpawnDesc.vPivot = _float3(0.f, 0.f, 0.f);
        SpawnDesc.bIsLoop = false;

        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_VIBuffer_Particle_MonsterSpawn"), VIBufferParticlePoint::Create(device.Get(), deviceContext.Get(), SpawnDesc))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_MonsterSpawn"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/MonsterSpawn/GW_2281_smoke_001.png"), 1))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Shader_VtxPointInstance_MonsterSpawn"), Shader::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/ShaderFiles/SpawnParticles.hlsl"), VTX_POINT_INSTANCE::Elements, VTX_POINT_INSTANCE::iNumElements))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterSpawn"), ParticleMonsterSpawn::Create(device.Get(), deviceContext.Get()))))
            return E_FAIL;
    }

    // ProjectileHit
    {
        VIBufferParticleInstance::PARTICLE_DESC			ProjectileHitDesc{};

        ProjectileHitDesc.iNumInstances = 1;
        ProjectileHitDesc.vCenter = _float3(0.f, 0.f, 0.f);
        ProjectileHitDesc.vRange = _float3(0.01f, 0.01f, 0.01f);
        ProjectileHitDesc.vSpeed = _float2(0.f, 0.f);
        ProjectileHitDesc.vLifeTime = _float2(0.3f, 0.31f);
        ProjectileHitDesc.vSize = _float2(3.f, 1.f);
        ProjectileHitDesc.vPivot = _float3(0.f, 0.0f, -1.f);
        ProjectileHitDesc.bIsLoop = false;


        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_ProjectileHit"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/PlayerEffect/ProjectileHit/speak_hit_05.png"), 1))))
            return E_FAIL;


        {
            if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_VIBuffer_Particle_ProjectileHit"), VIBufferParticlePoint::Create(device.Get(), deviceContext.Get(), ProjectileHitDesc))))
                return E_FAIL;


            if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Shader_VtxPointInstance_ProjectileHit"), Shader::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/ShaderFiles/ImpactParticles.hlsl"), VTX_POINT_INSTANCE::Elements, VTX_POINT_INSTANCE::iNumElements))))
                return E_FAIL;
        }

        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_ProjectileHit"), ParticleProjectileHit::Create(device.Get(), deviceContext.Get()))))
            return E_FAIL;
    }


    // ParticleBossRock
    {
        VIBufferParticleInstance::PARTICLE_DESC ParticleBossRockDesc = {};

#ifdef _DEBUG
        ParticleBossRockDesc.iNumInstances = ChargeTest::maxGroups;
#else
        ParticleBossRockDesc.iNumInstances = 100;
#endif
        ParticleBossRockDesc.vCenter = _float3(0.f, 0.f, 0.f);
        ParticleBossRockDesc.vRange = _float3(10.f, 10.f, 10.f);
        ParticleBossRockDesc.vSpeed = _float2(15.f, 25.f);
        ParticleBossRockDesc.vLifeTime = _float2(0.3f, 0.5f);
        ParticleBossRockDesc.vSize = _float2(0.2f, 0.3f);
        ParticleBossRockDesc.vPivot = _float3(0.f, 0.0f, 0.f);
        ParticleBossRockDesc.bIsLoop = true;

        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_VIBuffer_Particle_BossRock"), VIBufferParticlePoint::Create(device.Get(), deviceContext.Get(), ParticleBossRockDesc))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_BossRock"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/Boss/glow_blue.png"), 1))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_BossRock"), ParticleBossRock::Create(device.Get(), deviceContext.Get()))))
            return E_FAIL;
    }

    // ParticleBossRockDust
    // 보스 몬스터의 메테오 모을 때 생기는 파티클
    {
        VIBufferParticleInstance::PARTICLE_DESC ParticleBossRockDesc = {};

#ifdef _DEBUG
        ParticleBossRockDesc.iNumInstances = ChargeTest::maxGroups * 3;
#else
        ParticleBossRockDesc.iNumInstances = 300;
#endif
        ParticleBossRockDesc.vCenter = _float3(0.f, 0.f, 0.f);
        ParticleBossRockDesc.vRange = _float3(20.f, 20.f, 20.f);
        ParticleBossRockDesc.vSpeed = _float2(25.f, 35.f);
        ParticleBossRockDesc.vLifeTime = _float2(0.3f, 0.5f);
        ParticleBossRockDesc.vSize = _float2(0.1f, 0.15f);
        ParticleBossRockDesc.vPivot = _float3(0.f, 0.0f, 0.f);
        ParticleBossRockDesc.bIsLoop = true;

        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_VIBuffer_Particle_BossRockDust"), VIBufferParticlePoint::Create(device.Get(), deviceContext.Get(), ParticleBossRockDesc))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_BossRockDust"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/Boss/7138_glow_01.png"), 1))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_BossRockDust"), ParticleBossRockDust::Create(device.Get(), deviceContext.Get()))))
            return E_FAIL;
    }

    // ParticleBossRockCol
    {
        VIBufferParticleInstance::PARTICLE_DESC ParticleBossRockDesc = {};

        ParticleBossRockDesc.iNumInstances = 150;
        ParticleBossRockDesc.vCenter = _float3(0.f, 0.f, 0.f);
        ParticleBossRockDesc.vRange = _float3(2.f, 1.f, 2.f);
        ParticleBossRockDesc.vSpeed = _float2(25.f, 35.f);
        ParticleBossRockDesc.vLifeTime = _float2(1.5f, 2.f);
        ParticleBossRockDesc.vSize = _float2(0.25f, 1.5f);
        ParticleBossRockDesc.vPivot = _float3(0.f, 0.f, 0.f);
        ParticleBossRockDesc.bIsLoop = false;

        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_VIBuffer_Particle_BossRockCol"), VIBufferParticlePoint::Create(device.Get(), deviceContext.Get(), ParticleBossRockDesc))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_BossRockCol"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/Boss/stone_03.png"), 1))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_BossRockCol"), ParticleBossRockCol::Create(device.Get(), deviceContext.Get()))))
            return E_FAIL;
    }

    // ParticleBossRockColDust
    {
        VIBufferParticleInstance::PARTICLE_DESC ParticleBossRockDesc = {};

        ParticleBossRockDesc.iNumInstances = 50;
        ParticleBossRockDesc.vCenter = _float3(0.f, 0.f, 0.f);
        ParticleBossRockDesc.vRange = _float3(1.5f, 3.f, 1.5f);
        ParticleBossRockDesc.vSpeed = _float2(5.f, 10.f);
        ParticleBossRockDesc.vLifeTime = _float2(1.5f, 1.51f);
        ParticleBossRockDesc.vSize = _float2(2.f, 5.f);
        ParticleBossRockDesc.vPivot = _float3(0.f, -3.f, 0.f);
        ParticleBossRockDesc.bIsLoop = false;

        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_VIBuffer_Particle_BossRockColDust"), VIBufferParticlePoint::Create(device.Get(), deviceContext.Get(), ParticleBossRockDesc))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_BossRockColDust"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/Boss/fire_39.png"), 1))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_BossRockColDust"), ParticleBossRockColDust::Create(device.Get(), deviceContext.Get()))))
            return E_FAIL;
    }


    // ParticleBossRockColDustLighting
    {
        VIBufferParticleInstance::PARTICLE_DESC ParticleBossRockDesc = {};

        ParticleBossRockDesc.iNumInstances = 100;
        ParticleBossRockDesc.vCenter = _float3(0.f, 0.f, 0.f);
        ParticleBossRockDesc.vRange = _float3(3.f, 3.f, 3.f);
        ParticleBossRockDesc.vSpeed = _float2(10.f, 15.f);
        ParticleBossRockDesc.vLifeTime = _float2(1.f, 1.25f);
        ParticleBossRockDesc.vSize = _float2(1.5f, 2.f);
        ParticleBossRockDesc.vPivot = _float3(0.f, 0.f, 0.f);
        ParticleBossRockDesc.bIsLoop = false;

        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_VIBuffer_Particle_BossRockColDustLighting"), VIBufferParticlePoint::Create(device.Get(), deviceContext.Get(), ParticleBossRockDesc))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_BossRockColDustLighting"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/Boss/lightning_05.png"), 1))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_BossRockColDustLighting"), ParticleBossRockColDustLighting::Create(device.Get(), deviceContext.Get()))))
            return E_FAIL;
    }


    // ParticleBossSmash
    {
        VIBufferParticleInstance::PARTICLE_DESC ParticleBossSmashDesc = {};
        ParticleBossSmashDesc.iNumInstances = 30;
        ParticleBossSmashDesc.vCenter = _float3(0.f, 0.f, 0.f);
        ParticleBossSmashDesc.vRange = _float3(10.f, 5.f, 10.f);
        ParticleBossSmashDesc.vSpeed = _float2(2.f, 3.f);
        ParticleBossSmashDesc.vLifeTime = _float2(0.25f, 0.3f);
        ParticleBossSmashDesc.vSize = _float2(2.5f, 3.f);
        ParticleBossSmashDesc.vPivot = _float3(0.f, -1.f, 0.f);
        ParticleBossSmashDesc.bIsLoop = false;

        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_VIBuffer_Particle_BossSmash"), VIBufferParticlePoint::Create(device.Get(), deviceContext.Get(), ParticleBossSmashDesc))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_BossSmash"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/Boss/spark_cp_041.png"), 1))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_BossSmash"), ParticleBossSmash::Create(device.Get(), deviceContext.Get()))))
            return E_FAIL;
    }


    // ParticleBossSmashDust
    {
        VIBufferParticleInstance::PARTICLE_DESC ParticleBossSmashDesc = {};
        ParticleBossSmashDesc.iNumInstances = 200;
        ParticleBossSmashDesc.vCenter = _float3(0.f, 0.f, 0.f);
        ParticleBossSmashDesc.vRange = _float3(1.f, 1.f, 1.f);
        ParticleBossSmashDesc.vSpeed = _float2(15.f, 20.f);
        ParticleBossSmashDesc.vLifeTime = _float2(5.f, 6.f);
        ParticleBossSmashDesc.vSize = _float2(0.1f, 0.2f);
        ParticleBossSmashDesc.vPivot = _float3(0.f, 0.f, 0.f);
        ParticleBossSmashDesc.bIsLoop = false;

        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_VIBuffer_Particle_BossSmashDust"), VIBufferParticlePoint::Create(device.Get(), deviceContext.Get(), ParticleBossSmashDesc))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_BossSmashDust"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/Boss/stone_03.png"), 1))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_BossSmashDust"), ParticleBossSmashDust::Create(device.Get(), deviceContext.Get()))))
            return E_FAIL;
    }


    // ParticleBossWalk
    {
        VIBufferParticleInstance::PARTICLE_DESC ParticleBossWalkDesc = {};
        ParticleBossWalkDesc.iNumInstances = 50;
        ParticleBossWalkDesc.vCenter = _float3(0.f, 0.f, 0.f);
        ParticleBossWalkDesc.vRange = _float3(3.f, 1.f, 3.f);
        ParticleBossWalkDesc.vSpeed = _float2(0.1f, 0.3f);
        ParticleBossWalkDesc.vLifeTime = _float2(0.25f, 0.5f);
        ParticleBossWalkDesc.vSize = _float2(1.f, 1.5f);
        ParticleBossWalkDesc.vPivot = _float3(0.f, -1.f, 0.f);
        ParticleBossWalkDesc.bIsLoop = true;

        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_VIBuffer_Particle_BossWalk"), VIBufferParticlePoint::Create(device.Get(), deviceContext.Get(), ParticleBossWalkDesc))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_BossWalk"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/Boss/spark_cp_041.png"), 1))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_BossWalk"), ParticleBossWalk::Create(device.Get(), deviceContext.Get()))))
            return E_FAIL;
    }


    // MonsterDead
    {
        VIBufferParticleInstance::PARTICLE_DESC			SpawnDesc{};

        SpawnDesc.iNumInstances = 30;
        SpawnDesc.vCenter = _float3(0.f, 0.f, 0.f);
        SpawnDesc.vRange = _float3(2.5f, 2.f, 2.5f);
        SpawnDesc.vSpeed = _float2(1.f, 2.f);
        SpawnDesc.vLifeTime = _float2(1.0f, 1.5f);
        SpawnDesc.vSize = _float2(1.f, 1.5f);
        SpawnDesc.vPivot = _float3(0.f, 0.f, 0.f);
        SpawnDesc.bIsLoop = false;

        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_VIBuffer_Particle_MonsterDead"), VIBufferParticlePoint::Create(device.Get(), deviceContext.Get(), SpawnDesc))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_MonsterDead"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/MonsterSpawn/GW_2281_smoke_001.png"), 1))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterDead"), ParticleMonsterDead::Create(device.Get(), deviceContext.Get()))))
            return E_FAIL;
    }

    // FollowLightingDust
    {
        VIBufferParticleInstance::PARTICLE_DESC			SpawnDesc{};

        SpawnDesc.iNumInstances = 30;
        SpawnDesc.vCenter = _float3(0.f, 0.f, 0.f);
        SpawnDesc.vRange = _float3(5.f, 2.f, 5.f);
        SpawnDesc.vSpeed = _float2(2.f, 2.5f);
        SpawnDesc.vLifeTime = _float2(0.75f, 0.76f);
        SpawnDesc.vSize = _float2(1.f, 1.5f);
        SpawnDesc.vPivot = _float3(0.f, 0.f, 0.f);
        SpawnDesc.bIsLoop = false;

        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_VIBuffer_Particle_FollowLightingDust"), VIBufferParticlePoint::Create(device.Get(), deviceContext.Get(), SpawnDesc))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_FollowLightingDust"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/Boss/fire_33.png"), 1))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_FollowLightingDust"), ParticleFollowLightingDust::Create(device.Get(), deviceContext.Get()))))
            return E_FAIL;
    }

    // MonsterChase
    {
        VIBufferParticleInstance::PARTICLE_DESC			SpawnDesc{};

        SpawnDesc.iNumInstances = 5;
        SpawnDesc.vCenter = _float3(0.f, 0.f, 0.f);
        SpawnDesc.vRange = _float3(0.5f, 0.f, 0.5f);
        SpawnDesc.vSpeed = _float2(0.5f, 0.6f);
        SpawnDesc.vLifeTime = _float2(0.5f, 0.51f);
        SpawnDesc.vSize = _float2(0.7f, 0.71f);
        SpawnDesc.vPivot = _float3(0.f, 0.f, 0.f);
        SpawnDesc.bIsLoop = false;

        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_VIBuffer_Particle_MonsterChase"), VIBufferParticlePoint::Create(device.Get(), deviceContext.Get(), SpawnDesc))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_MonsterChase"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/Monster/ChaseParticle/spark_cp_031.png"), 1))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Particle_MonsterChase"), ParticleMonsterChase::Create(device.Get(), deviceContext.Get()))))
            return E_FAIL;
    }


    return S_OK;
}

HRESULT Loader::LoadGamePlayWallAABB()
{
    if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_WallAABB"), WallAABB::Create(device.Get(), deviceContext.Get()))))
        return E_FAIL;

    return S_OK;
}

HRESULT Loader::LoadLevelBossStages()
{
    vector<_int> Useless = { -1 };
    _matrix PreTransformMatrix = XMMatrixIdentity();
    if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_BOSS, TEXT("Prototype_Component_Model_BossStage"), Model::Create(device.Get(), deviceContext.Get(), Model::TYPE_NONANIM, "../Bin/Resources/Models/GF_Stages/Boss_Stage/Boss_Stage.dat", PreTransformMatrix, Useless, false, true))))
        return E_FAIL;

    if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_BOSS, TEXT("Prototype_GameObject_BossStage"), BossStage::Create(device.Get(), deviceContext.Get()))))
        return E_FAIL;

    return S_OK;
}



HRESULT Loader::LoadLevelBossCamera()
{
    if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_BOSS, TEXT("Prototype_GameObject_Camera"), CameraFree::Create(device.Get(), deviceContext.Get()))))
        return E_FAIL;

    if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_DebugCamera"), DebugCamera::Create(device.Get(), deviceContext.Get()))))
        return E_FAIL;

    return S_OK;
}

HRESULT Loader::LoadLevelBossPlayer()
{
    // Load Models...
    {
        // 1202_Right, 기본 딱총
        // 애니매이션 1, 3번 못 씀
        {
            _matrix PreTransformMatrix = XMMatrixIdentity();
            vector<_int> UselessAnimIndex = { 1, 3 };
            PreTransformMatrix = XMMatrixRotationY(XMConvertToRadians(180.f)) * XMMatrixTranslation(0.f, 0.f, 0.f);
            if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_BOSS, TEXT("Prototype_Component_Model_Player_1201"), Model::Create(device.Get(), deviceContext.Get(), Model::TYPE_ANIM, "../Bin/resources/Models/GF_Player/1201_Right/1201_Right.dat", PreTransformMatrix, UselessAnimIndex, true, true, false, "1201_Right"))))
                return E_FAIL;
        }



        // 1004_Right, 불꽃 비늘
        // 애니매이션 0, 2, 3번 못 씀
        {
            vector<_int> Useless = { 0, 2, 3 };
            _matrix PreTransformMatrix = XMMatrixIdentity();
            PreTransformMatrix = XMMatrixRotationY(XMConvertToRadians(180.f)) * XMMatrixTranslation(0.11f, 0.0f, 0.1f);
            if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_BOSS, TEXT("Prototype_Component_Model_Player_1004"), Model::Create(device.Get(), deviceContext.Get(), Model::TYPE_ANIM, "../Bin/resources/Models/GF_Player/1004_Right/1004_Right.dat", PreTransformMatrix, Useless, true, true, true, "1004_Right"))))
                return E_FAIL;
        }



        // 1503_Right
        // 애니매이션 : 0번 못씀, 1번 RELOAD, 2번 못씀, 3번 FIRE, 4, 5번 못 씀
        {
            // _matrix PreTransformMatrixO = XMMatrixIdentity();
            // CConverter::GetInstance()->ExportAssetFile("../Bin/resources/Models/GF_Player/1503_Right/1503_Right.fbx", "../Bin/resources/Models/GF_Player/1503_Right/1503_Right.dat", CModel::TYPE_ANIM, PreTransformMatrixO);

            vector<_int> Useless = { -1 };
            _matrix PreTransformMatrix = XMMatrixIdentity();
            PreTransformMatrix = XMMatrixRotationY(XMConvertToRadians(180.f));
            if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_BOSS, TEXT("Prototype_Component_Model_Player_1503"), Model::Create(device.Get(), deviceContext.Get(), Model::TYPE_ANIM, "../Bin/resources/Models/GF_Player/1503_Right/1503_Right.dat", PreTransformMatrix, Useless, true, true, true, "1503_Right"))))
                return E_FAIL;
        }


        // 1508_Right
        //
        {
            vector<_int> Useless = { -1 };
            _matrix PreTransformMatrix = XMMatrixIdentity();
            PreTransformMatrix = XMMatrixRotationY(XMConvertToRadians(180.f));
            if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_BOSS, TEXT("Prototype_Component_Model_Player_1508"), Model::Create(device.Get(), deviceContext.Get(), Model::TYPE_ANIM, "../Bin/resources/Models/GF_Player/1508_Right/1508_Right.dat", PreTransformMatrix, Useless, true, true, true, "1508_Right"))))
                return E_FAIL;
        }


    }

    // Load Objects...
    {
        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_BOSS, TEXT("Prototype_GameObject_Player"), Player::Create(device.Get(), deviceContext.Get())))) return E_FAIL;
        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_BOSS, TEXT("Prototype_GameObject_PlayerBody"), PlayerBody::Create(device.Get(), deviceContext.Get())))) return E_FAIL;
        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_BOSS, TEXT("Prototype_GameObject_PlayerWeapon"), PlayerWeapon::Create(device.Get(), deviceContext.Get())))) return E_FAIL;
    }




    return S_OK;
}

HRESULT Loader::LoadLevelBossBoss()
{
    vector<_int> Useless = { -1 };
    _matrix PreTransformMatrix = XMMatrixIdentity();
    PreTransformMatrix = XMMatrixRotationY(XMConvertToRadians(180.f));
    if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_BOSS, TEXT("Prototype_Component_Model_Boss"), Model::Create(device.Get(), deviceContext.Get(), Model::TYPE_ANIM, "../Bin/Resources/Models/GF_Boss/BossModel/3909_temp.fbx", PreTransformMatrix, Useless, false, false, false,  "3909_temp"))))
        return E_FAIL;


    if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_BOSS, TEXT("Prototype_GameObject_Boss"), Boss::Create(device.Get(), deviceContext.Get())))) return E_FAIL;
    if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_BOSS, TEXT("Prototype_GameObject_BossBody"), BossBody::Create(device.Get(), deviceContext.Get())))) return E_FAIL;
    if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_BOSS, TEXT("Prototype_GameObject_BossWeapon"), BossWeapon::Create(device.Get(), deviceContext.Get())))) return E_FAIL;

    if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_BOSS, TEXT("Prototype_GameObject_BossEye"), BossEye::Create(device.Get(), deviceContext.Get())))) return E_FAIL;


    if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_BOSS, TEXT("Prototype_Component_Texture_BossDeadNoise"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Models/GF_Boss/BossDead/NoiseFire01.png"), 1))))
        return E_FAIL;

    return S_OK;
}

HRESULT Loader::LoadLevelBossSkyBox()
{
  /*  if (FAILED(m_pGameInst->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_SkyBox"), CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/SkyBox/Sky_%d.dds"), 4))))
        return E_FAIL;*/

    if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_Back"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/Back.dds"), 1))))
        return E_FAIL;

    return S_OK;
}

HRESULT Loader::LoadLevelBossProjectile()
{
    vector<_int> Useless = { -1 };
    _matrix PreTransformMatrix = XMMatrixIdentity();
    if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_BOSS, TEXT("Prototype_Component_Model_BossRock"), Model::Create(device.Get(), deviceContext.Get(), Model::TYPE_NONANIM, "../Bin/Resources/Models/GF_Boss/BossRock/rock.fbx", PreTransformMatrix, Useless, false, false, false, "rock"))))
        return E_FAIL;

    if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_BOSS, TEXT("Prototype_GameObject_BossRock"), BossRock::Create(device.Get(), deviceContext.Get()))))
        return E_FAIL;

    if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_BOSS, TEXT("Prototype_GameObject_Meteor"), Meteor::Create(device.Get(), deviceContext.Get()))))
        return E_FAIL;

    return S_OK;
}

HRESULT Loader::LoadLevelGlobalShaders()
{
    // PosTex Shader
    {
        //if (FAILED(m_pGameInst->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Shader_VtxPosTex"), CShader::Create(m_pDevice, m_pContext, TEXT("../Bin/ShaderFiles/SpriteEffects.hlsl"), VTX_POSTEX::Elements, VTX_POSTEX::iNumElements))))
        //    return E_FAIL;
    }

    // VtxNorTex Shader
    {
        /* For.Prototype_Component_Shader_VtxNorTex*/
        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Shader_VtxNorTex"), Shader::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/ShaderFiles/TexturedSurface.hlsl"), VTX_NORTEX::Elements, VTX_NORTEX::iNumElements))))
            return E_FAIL;
    }

    // Model Shader
    {
        // NoneAnim Shader
        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Shader_VtxMesh"), Shader::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/ShaderFiles/StaticMesh.hlsl"), VTX_MESH::Elements, VTX_MESH::iNumElements)))) return E_FAIL;

        // AnimMesh 쉐이더
        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Shader_VtxAnimMesh"), Shader::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/ShaderFiles/SkinnedMesh.hlsl"), VTX_ANIMMESH::Elements, VTX_ANIMMESH::iNumElements))))
            return E_FAIL;
    }

    // SkyBox Shader
    {
        /* For.Prototype_Component_Shader_VtxCube */
        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Shader_VtxCube_SkyBox"), Shader::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/shaderFiles/Skybox.hlsl"), VTXCUBE::Elements, VTXCUBE::iNumElements))))
            return E_FAIL;
    }

    // Terrain Shader
    {
        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Shader_VtxNorTex_Terrain_Brush"), Shader::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/ShaderFiles/TerrainBrush.hlsl"), VTX_NORTEX::Elements, VTX_NORTEX::iNumElements))))
            return E_FAIL;
    }

    return S_OK;
}

HRESULT Loader::LoadLevelGlobalComponents()
{
    // Colliders
    {
        /* For.Prototype_Component_Collider_AABB */
        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Collider_AABB"),
            Collider::Create(device.Get(), deviceContext.Get(), Collider::TYPE_AABB))))
            return E_FAIL;

        /* For.Prototype_Component_Collider_OBB */
        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Collider_OBB"),
            Collider::Create(device.Get(), deviceContext.Get(), Collider::TYPE_OBB))))
            return E_FAIL;

        /* For.Prototype_Component_Collider_Sphere */
        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Collider_Sphere"),
            Collider::Create(device.Get(), deviceContext.Get(), Collider::TYPE_SPHERE))))
            return E_FAIL;
    }


    {
        /* For.Prototype_Component_Navigation */
        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Navigation"), Navigation::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/DataFiles/Runtime/Stage01/Navigation/Walkable.dat")))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Navigation_Boss"), Navigation::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/DataFiles/Runtime/Boss/Navigation/Walkable.dat")))))
            return E_FAIL;


        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Navigation_S2"), Navigation::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/DataFiles/Runtime/Stage02/Navigation/Walkable.dat")))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Navigation_S3"), Navigation::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/DataFiles/Runtime/Stage03/Navigation/Walkable.dat")))))
            return E_FAIL;
    }


    return S_OK;
}

HRESULT Loader::LoadLevelGlobalCamera()
{
    if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Camera_Free"), CameraFree::Create(device.Get(), deviceContext.Get()))))
        return E_FAIL;

    return S_OK;
}

HRESULT Loader::LoadLevelGlobalEffect()
{
    // 수업에서 쓰는거
    {
        // Texutre
        /*if (FAILED(m_pGameInst->RegisterComponentPrototype(LEVEL_GAMEPLAY, TEXT("Prototype_Component_Texture_Effect"), CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/resources/Textures/Explosion/Explosion%d.png"), 90))))
            return E_FAIL;*/
    }

    {
        // Texutre
        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_Effect_ProjectileWallHit"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/resources/Textures/PlayerEffect/ProjectileHit/muzzle_11.png"), 1))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHit"), EffectProjectileWallHit::Create(device.Get(), deviceContext.Get()))))
            return E_FAIL;
    }

    // WallhitFront
    {
        // Texutre
        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_Effect_ProjectileWallHitFront"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/resources/Textures/PlayerEffect/ProjectileHit/DJS_hit_x_01.png"), 1))))
            return E_FAIL;


        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHitFront"), EffectProjectileWallHitFront::Create(device.Get(), deviceContext.Get()))))
            return E_FAIL;
    }


    // MonsterHit
    {
        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_Effect_ProjectileMonsterHit"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/resources/Textures/PlayerEffect/ProjectileHit/J_H_004.png"), 1)))) return E_FAIL;

        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileMonsterHit"), EffectProjectileMonsterHit::Create(device.Get(), deviceContext.Get())))) return E_FAIL;
    }

    // WallHitSpot
    {
        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_Effect_ProjectileWallHitSpot"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/resources/Textures/PlayerEffect/ProjectileHit/earth_01.png"), 1))))
            return E_FAIL;


        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_ProjectileWallHitSpot"), EffectProjectileWallHitSpot::Create(device.Get(), deviceContext.Get()))))
            return E_FAIL;
    }

    // Bullet
    {
        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_Effect_Bullet"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/resources/Textures/PlayerEffect/ProjectileMove/glow_big_yellow.png"), 1))))
            return E_FAIL;


        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Bullet"), EffectBullet::Create(device.Get(), deviceContext.Get()))))
            return E_FAIL;
    }


    // BulletTrail
    {
        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_Effect_BulletTrail"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/resources/Textures/PlayerEffect/ProjectileMove/trail_36.png"), 1))))
            return E_FAIL;


        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_BulletTrail"), EffectBulletTrail::Create(device.Get(), deviceContext.Get()))))
            return E_FAIL;
    }

    // BossRockAlert
    {
        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_Effect_BossRockAlert"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/resources/Textures/Boss/img_salva_2.png"), 1))))
            return E_FAIL;


        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_BossRockAlert"), EffectBossRockAlert::Create(device.Get(), deviceContext.Get()))))
            return E_FAIL;
    }

    // BossRockAlertFinal
    {
        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_Effect_BossRockAlertFinal"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/resources/Textures/Boss/skill_loop_01_ring01.png"), 1))))
            return E_FAIL;


        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_BossRockAlertFinal"), EffectBossRockAlertFinal::Create(device.Get(), deviceContext.Get()))))
            return E_FAIL;
    }



    // FollowLighting
    {
        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_Effect_FollowLighting"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/resources/Textures/Boss/ligtning_18.png"), 1))))
            return E_FAIL;


        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_FollowLighting"), EffectFollowLighting::Create(device.Get(), deviceContext.Get()))))
            return E_FAIL;
    }


    // Circle1004
    {
        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_Effect_Circle1004"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/resources/Textures/PlayerEffect/1004/water_boom_02.png"), 1))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_Effect_Circle1004_Noise"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/resources/Textures/PlayerEffect/1004/BUFF_noise_020_04.png"), 1))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_Effect_Circle1004_Color"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/resources/Textures/PlayerEffect/1004/uvanim_01_purple.png"), 1))))
            return E_FAIL;


        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Circle1004"), EffectCircle1004::Create(device.Get(), deviceContext.Get()))))
            return E_FAIL;
    }


    // Hit1004
    {
        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_Effect_Hit1004Fire"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/PlayerEffect/1004/210_fire08.png"), 1))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_Effect_Hit1004Diffuse"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/PlayerEffect/1004/GW_2202_object_002.png"), 1))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_Effect_Hit1004Noise"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/PlayerEffect/1004/NoiseFire01.png"), 1))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Hit1004"), EffectHit1004::Create(device.Get(), deviceContext.Get()))))
            return E_FAIL;
    }

    // Monster03Fire
    {
        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_Effect_Monster03Fire"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/Effect/Monster/muzzle_flash_02.png"), 1))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Monster03Fire"), Monster03Fire::Create(device.Get(), deviceContext.Get()))))
            return E_FAIL;
    }

    // Monster04Fire
    {
        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_Effect_Monster04Fire"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/Effect/Monster/GW_2301_ray_003.png"), 1))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Monster04Fire"), Monster04Fire::Create(device.Get(), deviceContext.Get()))))
            return E_FAIL;
    }





    // Plater Muzzles
    {
        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Muzzle"), EffectMuzzle::Create(device.Get(), deviceContext.Get()))))
            return E_FAIL;

        // 01
        {
            // Tex
            if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_Effect_Player01Muzzle"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/PlayerEffect/Muzzle/muzzle_09.png"), 1))))
                return E_FAIL;
        }

        // 02
        {
            // Tex
            if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_Effect_Player02Muzzle"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/PlayerEffect/Muzzle/Flare16.png"), 1))))
                return E_FAIL;
        }

        // 03
        {
            // Tex
            if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_Effect_Player03Muzzle"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/PlayerEffect/Muzzle/muzzle_09.png"), 1))))
                return E_FAIL;
        }

        // 04
        {
            // Tex
            if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_Effect_Player04Muzzle"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/PlayerEffect/Muzzle/muzzle_06.png"), 1))))
                return E_FAIL;
        }
    }

    // Bullet Hit
    {
        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_BulletHit"), BulletHit::Create(device.Get(), deviceContext.Get()))))
            return E_FAIL;

        // 03
        {
            // Tex
            if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_Effect_BulletHit03"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/PlayerEffect/BulletHitEffect/fire_cp_003.png"), 1))))
                return E_FAIL;
        }

        // 04
        {
            // Tex
            if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_Effect_BulletHit04"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/PlayerEffect/BulletHitEffect/muzzle_green_05.png"), 1))))
                return E_FAIL;
        }

    }

    // TorchFire
    {
        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_Effect_TorchFire"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/Effect/Torch/fire_cp_008.png"), 1))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_Effect_TorchFireNoise"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/Effect/Torch/NoiseFire01.png"), 1))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_TorchFire"), TorchFire::Create(device.Get(), deviceContext.Get()))))
            return E_FAIL;
    }

    // Boss Roar Noise
    {
        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_Effect_RoarNoise"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/Boss/ring_noise_01.png"), 1))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_RoarNoise"), EffectRoarNoise::Create(device.Get(), deviceContext.Get()))))
            return E_FAIL;
    }

    return S_OK;
}

HRESULT Loader::LoadLevelGlobalEffectModel()
{
    _matrix PreTransformMatrix = XMMatrixIdentity();
    vector<_int> Useless = { -1 };
    if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Model_EffectSphere"), Model::Create(device.Get(), deviceContext.Get(), Model::TYPE_NONANIM, "../Bin/Resources/Models/Effect/TestEffect/9408_trail.fbx", PreTransformMatrix, Useless, false))))
        return E_FAIL;

    // 번개 모델 테스트
    //if (FAILED(m_pGameInst->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Model_EffectTest"), CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Effect/Lighting/lightning_all.fbx", PreTransformMatrix, Useless, false))))
    //    return E_FAIL;

    //if (FAILED(m_pGameInst->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Effect_Sphere1004"), CEffectSphere1004::Create(m_pDevice, m_pContext))))
    //    return E_FAIL;

    if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_Effect_Test"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/resources/Models/Effect/TestEffect/NoiseElectro01.png"), 1))))
        return E_FAIL;

    if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_Effect_TestEffectColor"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/resources/Models/Effect/TestEffect/noise_010.png"), 1))))
        return E_FAIL;

    if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_EffectTest"), TestEffect::Create(device.Get(), deviceContext.Get()))))
        return E_FAIL;



    // EffectSphere1004
    {
        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_Diffuse_EffectSphere1004"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/resources/Models/Effect/EffectSphere1004/GW_2202_ray_002.png"), 1))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_Noise_EffectSphere1004"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/resources/Models/Effect/EffectSphere1004/NoiseElectro01.png"), 1))))
            return E_FAIL;



        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_EffectSphere1004"), EffectSphere1004::Create(device.Get(), deviceContext.Get()))))
            return E_FAIL;
    }

    // DoorEffect
    {
        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_EffectDoor"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/resources/Textures/Effect/DoorEffect/target_ring_01.png"), 1))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_EffectDoor"), DoorEffect::Create(device.Get(), deviceContext.Get()))))
            return E_FAIL;
    }


    return S_OK;
}

HRESULT Loader::LoadLevelGlobalEffectTrail()
{
    // Buffer & Shader
    {
        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Shader_VtxPosTex_Time"), Shader::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/shaderFiles/TimedTrail.hlsl"), VTX_POSTEX_TIME::Elements, VTX_POSTEX_TIME::iNumElements))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_VIBuffer_Trail"), VIBufferTrail::Create(device.Get(), deviceContext.Get()))))
            return E_FAIL;
    }

    // Tex
    {
        // 테스트
        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_TestTrail"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/Effect/Trail/SwordTrail.png"), 1))))
            return E_FAIL;

        // 휘두를 때
        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_SwordTrail"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/Effect/Trail/SwordTrail.png"), 1))))
            return E_FAIL;

        // 찌를 때
        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_PiercingTrail"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/Effect/Trail/PiercingTrail.png"), 1))))
            return E_FAIL;

        // Red가 창 휘두를 때
        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_PiercingSwingTrail"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/Effect/Trail/bullet_pink.png"), 1))))
            return E_FAIL;

        // 쫒을 때
        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_ChaseTrail"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/Effect/Trail/ChaseTrail.png"), 1))))
            return E_FAIL;

        // Player01
        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_Player01Trail"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/Effect/Trail/bullet_red.png"), 1))))
            return E_FAIL;

        // Player02
        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_Player02Trail"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/Effect/Trail/bullet_purple.png"), 1))))
            return E_FAIL;

        // Player03
        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_Player03Trail"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/Effect/Trail/bullet_pink.png"), 1))))
            return E_FAIL;

        // Player04
        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_Player04Trail"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/Effect/Trail/bullet_green.png"), 1))))
            return E_FAIL;

        // Monster03
        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_Monster03Trail"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/Effect/Trail/2161_Trail_02.png"), 1))))
            return E_FAIL;

        // Monster04
        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_Monster04Trail"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/Effect/Trail/GW_2301_trail_009.png"), 1))))
            return E_FAIL;


        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_BossEye"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/Effect/Trail/trail_red.png"), 1))))
            return E_FAIL;
    }

    // Trail Objects
    {
        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_TestTrail"), TestTrail::Create(device.Get(), deviceContext.Get()))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_SwordTrail"), SwordTrail::Create(device.Get(), deviceContext.Get()))))
            return E_FAIL;

        // 쓰고 싶으면 아래 주석 해제 -> LEVEL_GAME playe ReadyLayerEffectChaseTrail 주석 해제, EffectManager 주석 해제
        //if (FAILED(m_pGameInst->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ChaseTrail"), CSwordTrail::Create(m_pDevice, m_pContext))))
        //    return E_FAIL;

        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_PiercingTrail"), PiercingTrail::Create(device.Get(), deviceContext.Get()))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_PiercingSwingTrail"), PiercingSwingTrail::Create(device.Get(), deviceContext.Get()))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ProjectileTrail"), ProjectileTrail::Create(device.Get(), deviceContext.Get()))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_BossEyeTrail"), BossEyeTrail::Create(device.Get(), deviceContext.Get()))))
            return E_FAIL;








    }

    return S_OK;
}

HRESULT Loader::LoadLevelGlobalUI()
{
    // TestPanel UI
    {
        //if (FAILED(m_pGameInst->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_TestPanel"), CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/UI/PlayerInfo/img_bg1.png"), 1))))
        //    return E_FAIL;

        //if (FAILED(m_pGameInst->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_UI_TestPanel"), CTestPanel::Create(m_pDevice, m_pContext))))
        //    return E_FAIL;
    }



    // GameObj
    {
        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_UI_HPVertical"), UIHPVertical::Create(device.Get(), deviceContext.Get()))))
            return E_FAIL;
    }

    if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Shader_VtxPosTex_UI"), Shader::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/shaderFiles/UI.hlsl"), VTX_POSTEX::Elements, VTX_POSTEX::iNumElements))))
        return E_FAIL;


    // PlayerInfoBG
    {
        // Texture
        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_PlayerInfoBG"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/UI/PlayerInfo/img_bg1.png"), 1))))
            return E_FAIL;

        // GameObj
        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_UI_PlayerInfoBG"), UIPlayerInfoBG::Create(device.Get(), deviceContext.Get()))))
            return E_FAIL;
    }


    // PlayerTex
    {
        // Texture
        {
            if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_PlayerTex"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/UI/PlayerInfo/icon_hero2_3.png"), 1))))
                return E_FAIL;
        }

        // GameObj
        {
            if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_UI_PlayerTex"), UIPlayerTex::Create(device.Get(), deviceContext.Get()))))
                return E_FAIL;
        }
    }



    // PlayerHPBarBG
    {
        // Texture
        {
            if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_PlayerHPBarBG"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/UI/PlayerInfo/img_hpbar_bg.png"), 1))))
                return E_FAIL;
        }

        // GameObj
        {
            if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_UI_PlayerHPBarBG"), UIPlayerHPBarBG::Create(device.Get(), deviceContext.Get()))))
                return E_FAIL;
        }
    }

    // PlayerHPBar
    {
        // Texture
        {
            // if (FAILED(m_pGameInst->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_PlayerTex"), CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/UI/PlayerInfo/img_hpbar_bg.png"), 1)))) return E_FAIL;
        }

        // GameObj
        {
            // if (FAILED(m_pGameInst->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_UI_PlayerTex"), CUIPlayerHPBar::Create(m_pDevice, m_pContext)))) return E_FAIL;
        }
    }

    // PlayerFont
    {
        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Font_Blue"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/UI/PlayerInfo/Bar_Character_SFBar_1.png"), 1))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Font_Green"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/UI/PlayerInfo/Bar_Character_HPBar_2.png"), 1))))
            return E_FAIL;

        // Texture
        {
            if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Font_0"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/UI/Numbers/Number_0.png"), 1))))
                return E_FAIL;

            if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Font_1"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/UI/Numbers/Number_1.png"), 1))))
                return E_FAIL;

            if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Font_2"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/UI/Numbers/Number_2.png"), 1))))
                return E_FAIL;

            if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Font_3"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/UI/Numbers/Number_3.png"), 1))))
                return E_FAIL;

            if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Font_4"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/UI/Numbers/Number_4.png"), 1))))
                return E_FAIL;

            if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Font_5"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/UI/Numbers/Number_5.png"), 1))))
                return E_FAIL;

            if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Font_6"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/UI/Numbers/Number_6.png"), 1))))
                return E_FAIL;

            if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Font_7"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/UI/Numbers/Number_7.png"), 1))))
                return E_FAIL;

            if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Font_8"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/UI/Numbers/Number_8.png"), 1))))
                return E_FAIL;

            if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Font_9"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/UI/Numbers/Number_9.png"), 1))))
                return E_FAIL;

            if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Font_10"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/UI/Numbers/Number_10.png"), 1))))
                return E_FAIL;

            if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Font_11"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/UI/Numbers/Number_11.png"), 1))))
                return E_FAIL;
        }


        // GameObj
        {
            if(FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_UI_Font"), UIFont::Create(device.Get(), deviceContext.Get()))))
                return E_FAIL;
        }
    }

    // HPBar
    {

        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_HP_Red"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/UI/PlayerInfo/Bar_Character_HPBar_1.png"), 1))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_HP_Green"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/UI/PlayerInfo/Bar_Character_HPBar_2.png"), 1))))
            return E_FAIL;


        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_HP_Blue"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/UI/PlayerInfo/Bar_Character_SFBar_1.png"), 1))))
            return E_FAIL;

        // Obj
        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_UI_HPBar"), UIHPBar::Create(device.Get(), deviceContext.Get()))))
            return E_FAIL;
    }





    // UIBG
    {
        // Tex
        {
            if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_BG_PlayerGunInfo"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/UI/PlayerGunInfo/img_weaponbg3.png"), 1))))
                return E_FAIL;

            if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_BG_PlayerSkill"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/UI/PlayerSkill/bg_Normalskill.png"), 1))))
                return E_FAIL;

            if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_BG_PlayerSkillMid"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/UI/PlayerSkill/img_skillbg1.png"), 1))))
                return E_FAIL;

            if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_BG_MonsterHP"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/UI/Monster/bg_monsterHP_normal.png"), 1))))
                return E_FAIL;

            if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Tex_MonsterHPBG"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/UI/Monster/monsterHP.png"), 1))))
                return E_FAIL;

            // VerticalHPLine
            {
                if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Tex_VerticalHP"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/UI/Monster/img_growth_line1.png"), 1))))
                    return E_FAIL;
            }

            // PlayerSkill Dash
            {
                if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Tex_PlayerSkillDashBG"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/UI/PlayerSkill/icon_1310_2.png"), 1))))
                    return E_FAIL;

                if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Tex_PlayerSkillDash"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/UI/PlayerSkill/icon_1310_1.png"), 1))))
                    return E_FAIL;
            }

            // PlayerskillMid
            {
                if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Tex_PlayerSkillMid"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/UI/PlayerSkillMid/icon_1302_1.png"), 1))))
                    return E_FAIL;
            }

            // MiniMap
            {
                if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_BG_MiniMap"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/UI/MiniMap/bg_minimap.png"), 1))))
                    return E_FAIL;

                if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Tex_MiniMapPlayerPos"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/UI/MiniMap/icon_own.png"), 1))))
                    return E_FAIL;

                if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Tex_MiniMapMonsterPos"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/UI/MiniMap/icon_monster.png"), 1))))
                    return E_FAIL;


                if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Tex_MiniMapBossPos"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/UI/MiniMap/Icon_boss1.png"), 1))))
                    return E_FAIL;
            }

            // Boss
            {
                if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_BG_BossHP"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/UI/Boss/img_boss_hpbg.png"), 1))))
                    return E_FAIL;

                if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Tex_BossIcon"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/UI/Boss/Icon_boss1 #1375523.png"), 1))))
                    return E_FAIL;

                if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Tex_BossHPBG"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/UI/Boss/bossHP_2.png"), 1))))
                    return E_FAIL;
            }
        }

        // Obj
        {
            if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_UI_BG"), UIBG::Create(device.Get(), deviceContext.Get()))))
                return E_FAIL;
        }
    }

    // UITex
    {
        // Tex Number 123
        {
            if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Tex_KeyNumber1"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/UI/PlayerGunInfo/img_shine1.png"), 1))))
                return E_FAIL;

            if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Tex_KeyNumber2"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/UI/PlayerGunInfo/img_shine2.png"), 1))))
                return E_FAIL;

            if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Tex_KeyNumber3"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/UI/PlayerGunInfo/img_shine3.png"), 1))))
                return E_FAIL;
        }


        // Player Weapons
        {

            if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Tex_1202"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/UI/PlayerWeapon/1202.png"), 1))))
                return E_FAIL;

            if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Tex_1004"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/UI/PlayerWeapon/1004.png"), 1))))
                return E_FAIL;

            if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Tex_1506"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/UI/PlayerWeapon/1506.png"), 1))))
                return E_FAIL;

            if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Tex_1508"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/UI/PlayerWeapon/1508.png"), 1))))
                return E_FAIL;
        }

        // PlayerDashEffect
        {
            // HERO_1304_ray_003.png
            if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Tex_PlayerDashEffect"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/UI/PlayerSkill/HERO_1411_ray_002.png"), 1))))
                return E_FAIL;
        }

        // HitEffect
        {
            if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Tex_PlayerDamageEffect"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/UI/PlayerSkill/img_inkwarning.png"), 1))))
                return E_FAIL;
        }

        // PlayerSkillMidAnim
        {
            if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Tex_PlayerSkillMidAnim"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/UI/PlayerSkillMid/ligtning_10.png"), 1))))
                return E_FAIL;
        }

        // Victory
        {
            if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Tex_Victory"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/UI/victory.png"), 1))))
                return E_FAIL;
        }

        // MiniMap
        {
            if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Tex_Door"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/UI/MiniMap/icon_mark_door.png"), 1))))
                return E_FAIL;

            // Obj
            if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_UI_Tex_Perspective"), UITexPerspective::Create(device.Get(), deviceContext.Get()))))
                return E_FAIL;
        }

        // Obj
        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_UI_Tex"), UITex::Create(device.Get(), deviceContext.Get()))))
            return E_FAIL;
    }



    // Player Key Font
    {
        if(FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Tex_PlayerKeyShift"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/UI/Key/sck303.png"), 1))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Tex_PlayerKeyF"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/UI/Key/sck102.png"), 1))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Tex_PlayerKeyE"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/UI/Key/sck101.png"), 1))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Tex_PlayerKeyQ"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/UI/Key/sck113.png"), 1))))
            return E_FAIL;
    }

    // DamageFont
    {
        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_UI_DamageFont"), UIDamageFont::Create(device.Get(), deviceContext.Get()))))
            return E_FAIL;
    }

    // CrossHair
    {
        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Tex_CrossHair"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/UI/CrossHair.png"), 1))))
            return E_FAIL;

        // Obj
        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_UI_CrossHair"), UICrossHair::Create(device.Get(), deviceContext.Get()))))
            return E_FAIL;
    }


    return S_OK;
}

HRESULT Loader::LoadLevelGlobalToonSphere()
{
    vector<_int> unusedAnimations;
    if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Model_ToonSphere"), Model::Create(device.Get(), deviceContext.Get(), Model::TYPE_NONANIM, "../Bin/Resources/Models/ToonSphere/ToonSphere.obj", XMMatrixIdentity(), unusedAnimations))))
        return E_FAIL;
    return gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_ToonSphere"), ToonSphere::Create(device.Get(), deviceContext.Get()));
}

HRESULT Loader::LoadLevelGlobalTorch()
{

    {
        // _matrix PreTransformMatrix = XMMatrixRotationX(XMConvertToRadians(0.f));

        _matrix PreTransformMatrix = XMMatrixIdentity();
        vector<_int> Useless = { -1 };
        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Model_Torch"), Model::Create(device.Get(), deviceContext.Get(), Model::TYPE_NONANIM, "../Bin/Resources/Models/Torch/Torch.fbx", PreTransformMatrix, Useless, false))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_Torch"), Torch::Create(device.Get(), deviceContext.Get()))))
            return E_FAIL;

        return S_OK;
    }



    return E_NOTIMPL;
}

unique_ptr<Loader> Loader::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, LEVELID eNextLevelID)
{
    auto pInst = make_unique<Loader>(pDevice, pContext);

    if (FAILED(pInst->Initialize(eNextLevelID)))
    {
        SHOW_ERROR_MESSAGE("Failed to Created : CLoader");
        return nullptr;
    }

    return pInst;
}

Loader::~Loader()
{

    if (hThread)
    {
        WaitForSingleObject(hThread, INFINITE);
        CloseHandle(hThread);
        hThread = nullptr;
    }

    ResetRef(device);
    ResetRef(deviceContext);
    gameInstance = nullptr;
}
