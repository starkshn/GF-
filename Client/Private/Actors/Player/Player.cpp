#include "pch.h"
#include "BoundingAABB.h"
#include "GameControls.h"
#ifdef _DEBUG
#include "LevelGamePlay.h"
#include "CameraFree.h"
#endif
#include "Player.h"
#include "GameInstance.h"
#include "Collider.h"
#include "StateObjectBody.h"
#include "Navigation.h"
#include "GlobalFuncs.h"

#include "LevelLoading.h"
#include "LevelBoss.h"

#include "UIHPBar.h"
#include "UIFont.h"
#include <math.h>
#include "UITex.h"
#include "UICrossHair.h"

Player::Player(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    StateObjectContainer(pDevice, pContext)
{
}

Player::Player(const Player& Prototype)
    :
    StateObjectContainer(Prototype)
{
}

HRESULT Player::InitializePrototype()
{
    return S_OK;
}

HRESULT Player::Initialize(void* pArg)
{
    mouseSensor = 0.2f;

    if (FAILED(__super::Initialize(pArg)))
        return E_FAIL;

    if (levelIndex == LEVEL_BOSS)
        SetNavMeshIdx(StateObjectContainer::NAVMESH_IDX::S_BOSS);

    if (FAILED(ReadyComponents()))
        return E_FAIL;

    if (FAILED(ReadyPartObjects()))
        return E_FAIL;

    transformCom->SetTransformState(Transform::STATE_POS, _vector{0.f, 0.f, 0.f, 1.f});

    SetForceState(OBJECT_STATE::STATE_IDLE);
    prevState = OBJECT_STATE::STATE_IDLE;
    LockCursorToCenter();

    SetHP(200);
    InitHPUI();

    InitGunUI();

    return S_OK;
}

void Player::PriorityUpdate(_float fTimeDelta)
{
    static _float fAcc = 0.f;
    if (!getDamageCoolDone)
    {
        fAcc += fTimeDelta;
        if (fAcc > 0.5f)
        {
            getDamageCoolDone = true;
            fAcc = false;
        }
    }

    UpdateCurrentEndAnimation();
#ifdef _DEBUG
    transformCom->SetDebugSliding(playerSliding);
#endif
    HandleInput(fTimeDelta);

    if (navigationComs[GetNavMeshIdx()])
    {
        _vector vPos = navigationComs[GetNavMeshIdx()]->SetUpHeightOnNavigation(transformCom->GetTransformState(Transform::STATE_POS));
        vPos.m128_f32[1] += 1.5f;
        transformCom->SetTransformState(Transform::STATE_POS, vPos);
    }
    __super::PriorityUpdate(fTimeDelta);
}

void Player::Update(_float fTimeDelta)
{
    colliderCom->Update(transformCom->GetWorldMatrix());
    __super::Update(fTimeDelta);

    if (skillMid)
    {
        accSkillMid += fTimeDelta;
        if (accSkillMid > skillMidCoolTime)
        {
            accSkillMid = 0.f;
            skillMid = false;


            auto pSkillMidAnim = static_cast<UITex*>(gameInstance->GetEleUIFromPanel("UIPlayerSkillMidBG", "UIPlayerSkillMidAnim"));
            pSkillMidAnim->StartAnim();
        }
        else
        {
            auto pSkillMid = static_cast<UITex*>(gameInstance->GetEleUIFromPanel("UIPlayerSkillMidBG", "UIPlayerSkillMid"));
            if (!pSkillMid)
            {
                SHOW_ERROR_MESSAGE("CPlayer::KeySkillMid Error nullptr");
                return;
            }

            pSkillMid->SetUseTexCoordFlex();
            pSkillMid->SetTexCoordX(accSkillMid / skillMidCoolTime);
            
        }
    }

    static _float fAcc = 0.f;
    static _int iIdx = 0;

    if (state & WALK)
    {
        fAcc += fTimeDelta;
        if (fAcc > 0.35f)
        {
            if (iIdx == 0)
            {
                gameInstance->PlaySoundEffect(TEXT("PlayerWalk1.mp3"), 2.5f);
                iIdx = 1;
                fAcc = 0.f;
            }
            else if (iIdx == 1)
            {
                gameInstance->PlaySoundEffect(TEXT("PlayerWalk2.mp3"), 2.5f);
                iIdx = 0;
                fAcc = 0.f;
            }
            // PlayerWalk2.mp3
        }
    }
    else
    {
        fAcc = 0.f;
    }
}

void Player::LateUpdate(_float fTimeDelta)
{
    gameInstance->AddRenderObject(Renderer::RG_NONBLEND, this);

    __super::LateUpdate(fTimeDelta);

#ifdef _DEBUG
    const int index = GetNavMeshIdx();
    if (Renderer::Capture().showNavigation && index >= 0 && index < NAVMESH_IDX::S_END && navigationComs[index])
        gameInstance->AddDebugComponent(navigationComs[index]);
#endif
}

HRESULT Player::Render()
{
    // m_pColliderCom->Render();

    return S_OK;
}

void Player::InitHPUI()
{
    
    {
        static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerInfoBG", "UIPlayerHPBlueFive"))->SetNum(1);
        static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerInfoBG", "UIPlayerHPBlueSix"))->SetNum(0);
        static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerInfoBG", "UIPlayerHPBlueSeven"))->SetNum(0);
        static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerInfoBG", "UIPlayerHPBlueFour"))->SetNum(11);


        static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerInfoBG", "UIPlayerHPGreenFour"))->SetNum(11);
        static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerInfoBG", "UIPlayerHPGreenFive"))->SetNum(1);
        static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerInfoBG", "UIPlayerHPGreenSix"))->SetNum(0);
        static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerInfoBG", "UIPlayerHPGreenSeven"))->SetNum(0);
    }

    if (hp > 100)
    {
        static_cast<UIHPBar*>(gameInstance->GetEleUIFromPanel("UIPlayerInfoBG", "UIPlayerBPBarBlue"))->SetHPValPlayer(100);
        static_cast<UIHPBar*>(gameInstance->GetEleUIFromPanel("UIPlayerInfoBG", "UIPlayerBPBarGreen"))->SetHPValPlayer(100);


        _uint iHP = 100;
        _uint iOne = iHP / 100;
        _uint iTwo = (iHP % 100) / 10;
        _uint iThree = iHP % 10;

        // Blue
        {
            static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerInfoBG", "UIPlayerHPBlueFirst"))->SetNum(iOne);
            static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerInfoBG", "UIPlayerHPBlueTwo"))->SetNum(iTwo);
            static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerInfoBG", "UIPlayerHPBlueThree"))->SetNum(iThree);
        }

        // Green
        {
            static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerInfoBG", "UIPlayerHPGreenFirst"))->SetNum(1);
            static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerInfoBG", "UIPlayerHPGreenTwo"))->SetNum(0);
            static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerInfoBG", "UIPlayerHPGreenThree"))->SetNum(0);
        }
    }
    else
    {
        static_cast<UIHPBar*>(gameInstance->GetEleUIFromPanel("UIPlayerInfoBG", "UIPlayerBPBarBlue"))->SetHPValPlayer(0);
        static_cast<UIHPBar*>(gameInstance->GetEleUIFromPanel("UIPlayerInfoBG", "UIPlayerBPBarGreen"))->SetHPValPlayer(hp);

        _uint iHP = (hp % 100);
        _uint iOne = iHP / 100;
        _uint iTwo = (iHP % 100) / 10;
        _uint iThree = iHP % 10;


        // Blue
        {
            static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerInfoBG", "UIPlayerHPBlueFirst"))->SetNum(0);
            static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerInfoBG", "UIPlayerHPBlueTwo"))->SetNum(0);
            static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerInfoBG", "UIPlayerHPBlueThree"))->SetNum(0);
        }


        // Green
        {
            static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerInfoBG", "UIPlayerHPBlueFirst"))->SetNum(iOne);
            static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerInfoBG", "UIPlayerHPBlueTwo"))->SetNum(iTwo);
            static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerInfoBG", "UIPlayerHPBlueThree"))->SetNum(iThree);
        }
    }
}

void Player::InitGunUI()
{
    _int iModelIdx = GetCurrentModelIndex();
    _int iBullet = curMagCnt[iModelIdx];
    if (curMagCnt[iModelIdx] < 0)
    {
        SHOW_ERROR_MESSAGE("CurMag Can't Neg");
    }

    static string strBulletFonts[6] =
    {
        "UIPlayerBulletFontFirst", "UIPlayerBulletFontTwo", "UIPlayerBulletFontThree", "UIPlayerBulletFontFour", "UIPlayerBulletFontFive",
        "UIPlayerBulletFontSix"
    };


    // 2자리라면
    if (iBullet / 10)
    {
        _int iFirst = iBullet / 10;
        _int iTwo = iBullet % 10;

        gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", strBulletFonts[0])->ActiveRender();
        gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", strBulletFonts[1])->ActiveRender();

        static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", strBulletFonts[0]))->SetNum(iFirst);
        static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", strBulletFonts[1]))->SetNum(iTwo);
    }
    // 1자리 라면
    else
    {
        _int iTwo = iBullet % 10;
        gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", strBulletFonts[0])->DeActiveRender();
        gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", strBulletFonts[1])->ActiveRender();

        static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", strBulletFonts[1]))->SetNum(iTwo);
    }


    {
        // 슬래쉬로 설정
        static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", strBulletFonts[2]))->SetNum(11);
        if (0 == iModelIdx)
        {
            for (_int i = 4; i < 6; ++i)
                static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", strBulletFonts[i]))->DeActiveRender();

            static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", strBulletFonts[3]))->ActiveRender();
            static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", strBulletFonts[3]))->SetNum(10);
        }
        else
        {
            // 3자리 
            if (curMagCnt[iModelIdx] / 100)
            {
                for (_int i = 3; i < 6; ++i)
                    static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", strBulletFonts[i]))->ActiveRender();

                _int iTemp = curMagCnt[iModelIdx];

                // 192
                static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", strBulletFonts[3]))->SetNum(iTemp / 100);
                iTemp %= 100;

                // 92
                static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", strBulletFonts[3]))->SetNum(iTemp / 10);
                iTemp %= 10;

                // 2
                static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", strBulletFonts[3]))->SetNum(curMagCnt[iModelIdx] / 1);
            }
            // 두자리
            else if (curMagCnt[iModelIdx] / 10)
            {
                static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", strBulletFonts[5]))->DeActiveRender();

                for (_int i = 3; i < 5; ++i)
                    static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", strBulletFonts[i]))->ActiveRender();

                _int iTemp = curMagCnt[iModelIdx];

                // 92
                static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", strBulletFonts[3]))->SetNum(iTemp / 10);
                iTemp %= 10;

                static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", strBulletFonts[4]))->SetNum(iTemp);
            }
            // 한자리
            else
            {
                for (_int i = 4; i < 6; ++i)
                    static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", strBulletFonts[i]))->DeActiveRender();

                _int iTemp = curMagCnt[iModelIdx];

                static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", strBulletFonts[3]))->ActiveRender();
                static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", strBulletFonts[3]))->SetNum(iTemp);
            }

        }

        
    }
}

void Player::HandleInput(_float fTimeDelta)
{
    bool moveInput = gameInputEnabled;
    bool actionInput = gameInputEnabled;
#ifdef _DEBUG
    auto* level = dynamic_cast<LevelGamePlay*>(gameInstance->GetCurLevel());
    if (level && level->curCamera && level->curCamera->IsDetached())
    {
        moveInput = gameInputEnabled && level->curCamera->IsLocked();
        actionInput = false;
        if (gameInputEnabled && !moveInput)
            LockCursorToCenter();
    }
#endif
    if (moveInput)
        KeyMove(fTimeDelta);
    else
    {
        keyDir = 0;
        movePressCount = 0;
        if (state & WALK)
            SetForceState(IDLE);
    }

    if (actionInput && navigationComs[GetNavMeshIdx()])
        KeyLook();

    if (!dash && actionInput)
    {
        KeyFire(fTimeDelta);
        KeyReload(fTimeDelta);
        KeySwap(fTimeDelta);
        KeyDash(fTimeDelta);

    }
    else if (dash)
    {
        UpdateDash(fTimeDelta);
    }

    if (actionInput)
        KeySkillMid(fTimeDelta);
    UpdateDashUI(fTimeDelta);

    if (fireSoundRepeatActive)
    {
        static _float fAcc = 0.f;
        static _int iNum = 0;
        fAcc += fTimeDelta;
        if (fAcc > 0.1f)
        {
            fAcc = 0.f;
            ++iNum;
            // m_pGameInst->PlaySoundEffect(TEXT("1508_Fire2.mp3"), 1.f);
            gameInstance->PlaySoundEffect(TEXT("1508_Fire.ogg"), 1.f);
            if (iNum >= 2)
            {
                iNum = 0;
                fireSoundRepeatActive = false;
            }
        }
    }

}

void Player::KeyMove(_float fTimeDelta)
{
    if (!navigationComs[GetNavMeshIdx()])
        return;

    if (gameInstance->KeyDown(KEY::W))
    {
        // 키 입력 횟수 증가
        movePressCount++;

        // FRONT추가
        keyDir |= FRONT;

        if (IDLE & state)
            SetForceState(WALK);
        else if ((RELOAD & state) && (RELOAD ^ pendingState))
            SetPendingState(WALK);
        else if ((PUT & state) && (PUT ^ pendingState))
            SetPendingState(WALK);
        else if ((DRAW & state) && (DRAW ^ pendingState))
            SetPendingState(WALK);
        else if ((FIRE & state) && (FIRE ^ pendingState))
            SetPendingState(WALK);
    }
    else if (gameInstance->KeyPressing(KEY::W))
    {
        if (IDLE & state)
            SetForceState(WALK);
        else if ((RELOAD & state) && (RELOAD ^ pendingState))
            SetPendingState(WALK);
        else if ((PUT & state) && (PUT ^ pendingState))
            SetPendingState(WALK);
        else if ((DRAW & state) && (DRAW ^ pendingState))
            SetPendingState(WALK);
        else if ((FIRE & state) && (FIRE ^ pendingState))
            SetPendingState(WALK);

        if (1 == movePressCount)
            transformCom->GoFoward(fTimeDelta, navigationComs[GetNavMeshIdx()]);
    }
    else if (gameInstance->KeyUp(KEY::W))
    {
        movePressCount--;

        if (keyDir & FRONT)
            keyDir &= ~FRONT;

        // 누른 키가 하나도 없을 때
        if (0 == movePressCount)
        {
            if (WALK & state)
                SetForceState(IDLE);
            else if (FIRE & state)
                SetPendingState(IDLE);
            else if (RELOAD & state)
                SetPendingState(IDLE);
            else if (PUT & state)
                SetPendingState(IDLE);
            else if (DRAW & state)
                SetPendingState(IDLE);
            else if (FIRE & state)
                SetPendingState(IDLE);
        }
    }

    if (gameInstance->KeyDown(KEY::S))
    {
        movePressCount++;

        keyDir |= BACK;

        if (IDLE & state)
            SetForceState(WALK);
        else if ((RELOAD & state) && (RELOAD ^ pendingState))
            SetPendingState(WALK);
        else if ((PUT & state) && (PUT ^ pendingState))
            SetPendingState(WALK);
        else if ((DRAW & state) && (DRAW ^ pendingState))
            SetPendingState(WALK);
        else if ((FIRE & state) && (FIRE ^ pendingState))
            SetPendingState(WALK);
    }
    else if (gameInstance->KeyPressing(KEY::S))
    {
        if (IDLE & state)
            SetForceState(WALK);
        else if ((RELOAD & state) && (RELOAD ^ pendingState))
            SetPendingState(WALK);
        else if ((PUT & state) && (PUT ^ pendingState))
            SetPendingState(WALK);
        else if ((DRAW & state) && (DRAW ^ pendingState))
            SetPendingState(WALK);
        else if ((FIRE & state) && (FIRE ^ pendingState))
            SetPendingState(WALK);

        if (1 == movePressCount)
            transformCom->GoBackward(fTimeDelta, navigationComs[GetNavMeshIdx()]);
    }
    else if (gameInstance->KeyUp(KEY::S))
    {
        movePressCount--;

        if (keyDir & BACK)
            keyDir &= ~BACK;

        // 누른 키가 하나도 없을 때
        if (0 == movePressCount)
        {
            if (WALK & state)
                SetForceState(IDLE);
            else if (FIRE & state)
                SetPendingState(IDLE);
            else if (RELOAD & state)
                SetPendingState(IDLE);
            else if (PUT & state)
                SetPendingState(IDLE);
            else if (DRAW & state)
                SetPendingState(IDLE);
            else if (FIRE & state)
                SetPendingState(IDLE);
        }
    }

    if (gameInstance->KeyDown(KEY::A))
    {
        movePressCount++;

        keyDir |= LEFT;

        if (IDLE & state)
            SetForceState(WALK);
        else if ((RELOAD & state) && (RELOAD ^ pendingState))
            SetPendingState(WALK);
        else if ((PUT & state) && (PUT ^ pendingState))
            SetPendingState(WALK);
        else if ((DRAW & state) && (DRAW ^ pendingState))
            SetPendingState(WALK);
        else if ((FIRE & state) && (FIRE ^ pendingState))
            SetPendingState(WALK);
    }
    else if (gameInstance->KeyPressing(KEY::A))
    {
        if (IDLE & state)
            SetForceState(WALK);
        else if ((RELOAD & state) && (RELOAD ^ pendingState))
            SetPendingState(WALK);
        else if ((PUT & state) && (PUT ^ pendingState))
            SetPendingState(WALK);
        else if ((PUT & state) && (PUT ^ pendingState))
            SetPendingState(WALK);
        else if ((DRAW & state) && (DRAW ^ pendingState))
            SetPendingState(WALK);
        else if ((FIRE & state) && (FIRE ^ pendingState))
            SetPendingState(WALK);

        if (1 == movePressCount)
            transformCom->GoLeft(fTimeDelta, navigationComs[GetNavMeshIdx()]);
    }
    else if (gameInstance->KeyUp(KEY::A))
    {
        movePressCount--;

        if (keyDir & LEFT)
            keyDir &= ~LEFT;

        // 누른 키가 하나도 없을 때
        if (0 == movePressCount)
        {
            if (WALK & state)
                SetForceState(IDLE);
            else if (FIRE & state)
                SetPendingState(IDLE);
            else if (RELOAD & state)
                SetPendingState(IDLE);
            else if (PUT & state)
                SetPendingState(IDLE);
            else if (DRAW & state)
                SetPendingState(IDLE);
            else if (FIRE & state)
                SetPendingState(IDLE);
        }
    }

    if (gameInstance->KeyDown(KEY::D))
    {
        movePressCount++;
        keyDir |= RIGHT;

        if (IDLE & state)
            SetForceState(WALK);
        else if ((RELOAD & state) && (RELOAD ^ pendingState))
            SetPendingState(WALK);
        else if ((PUT & state) && (PUT ^ pendingState))
            SetPendingState(WALK);
        else if ((DRAW & state) && (DRAW ^ pendingState))
            SetPendingState(WALK);
        else if ((FIRE & state) && (FIRE ^ pendingState))
            SetPendingState(WALK);
    }
    else if (gameInstance->KeyPressing(KEY::D))
    {
        if (IDLE & state)
            SetForceState(WALK);
        else if ((RELOAD & state) && (RELOAD ^ pendingState))
            SetPendingState(WALK);
        else if ((PUT & state) && (PUT ^ pendingState))
            SetPendingState(WALK);
        else if ((DRAW & state) && (DRAW ^ pendingState))
            SetPendingState(WALK);
        else if ((FIRE & state) && (FIRE ^ pendingState))
            SetPendingState(WALK);

        if (1 == movePressCount)
            transformCom->GoRight(fTimeDelta, navigationComs[GetNavMeshIdx()]);
    }
    else if (gameInstance->KeyUp(KEY::D))
    {
        movePressCount--;

        if (keyDir & RIGHT)
            keyDir &= ~RIGHT;

        // 누른 키가 하나도 없을 때
        if (0 == movePressCount)
        {
            if (WALK & state)
                SetForceState(IDLE);
            else if (FIRE & state)
                SetPendingState(IDLE);
            else if (RELOAD & state)
                SetPendingState(IDLE);
            else if (PUT & state)
                SetPendingState(IDLE);
            else if (DRAW & state)
                SetPendingState(IDLE);
            else if (FIRE & state)
                SetPendingState(IDLE);
        }
    }

    if (2 == movePressCount)
    {
        if ((RIGHT & keyDir) && (FRONT & keyDir))
            transformCom->GoRightFoward(fTimeDelta, navigationComs[GetNavMeshIdx()]);
        else if ((RIGHT & keyDir) && (BACK & keyDir))
            transformCom->GoRightBack(fTimeDelta, navigationComs[GetNavMeshIdx()]);
        else if ((LEFT & keyDir) && (FRONT & keyDir))
            transformCom->GoLeftFoward(fTimeDelta, navigationComs[GetNavMeshIdx()]);
        else if ((LEFT & keyDir) && (BACK & keyDir))
            transformCom->GoLeftBack(fTimeDelta, navigationComs[GetNavMeshIdx()]);
    }
    else if (3 <= movePressCount)
    {
        
    }

    if (lockCursorPos)
        LockCursorToCenter();

}

void Player::KeyLook()
{
    // Mouse deltas already contain movement accumulated during this frame.
    const _float mouseRotationScale = mouseSensor * mouseSensitivity / 60.f;
    _long MouseMove = {};

    if (MouseMove = gameInstance->GetMouseMove(MOUSE_MOVE::X))
        transformCom->Turn(XMVectorSet(0.f, 1.f, 0.f, 0.f), MouseMove * mouseRotationScale);

    if (MouseMove = gameInstance->GetMouseMove(MOUSE_MOVE::Y))
        transformCom->Turn(transformCom->GetTransformState(Transform::STATE_RIGHT), MouseMove * mouseRotationScale);
}

void Player::KeyReload(_float fTimeDelta)
{
    if ((IDLE & state) || (WALK & state) || (JUMP & state))
    {
        if (gameInstance->KeyDown(KEY::R))
        {
            SetForceState(RELOAD);
            UpdateUIReload();
        }
    }
}

void Player::KeyFire(_float fTimeDelta)
{
    if (gameInstance->MouseDown(MOUSE_KEY::LB) && CheckMag())
    {
        if (false == startAcc)
        {
            if ((state & IDLE) || (state & WALK))
            {
                _int iFire = GetPlayerBody()->GetAnimationIndexByAnimationName("FIRE", GetCurrentModelIndex());
                _int iCur = GetPlayerBody()->GetCurrentPlayingAnimIndex();
                _uint iModel = GetPlayerBody()->GetCurrentModelIndex();

                if (iFire != iCur)
                {
                    if (0 == GetCurrentModelIndex() || 1 == GetCurrentModelIndex())
                    {
                        defaultFireCount++;
                        defaultFireCount %= defaultFireCountMax;
                    }

                    RememberPrevState();
                    SetForceState(FIRE);
                    ActivateGunMuzzleEffect(defaultFireCount);
                    GetPlayerWeapon()->Fire();
                    startAcc = true;

                    UpdateUIGunFire();

                    startAccFontSize = true;

                    static_cast<UICrossHair*>(gameInstance->GetEleUI("UIPlayerCrossHair"))->StartScaling();


                    if (iModel == 0)
                    {
                        gameInstance->PlaySoundEffect(TEXT("1205_Fire.ogg"), 1.f);
                    }
                    else if (iModel == 1)
                    {
                        gameInstance->PlaySoundEffect(TEXT("1004_Fire.ogg"), 1.f);

                    }
                    else if (iModel == 2)
                    {
                        gameInstance->PlaySoundEffect(TEXT("1503_Fire3.ogg"), 1.f);
                    }
                    else if (iModel == 3)
                    {
                        fireSoundRepeatActive = true;
                        // m_pGameInst->PlaySoundEffect(TEXT("1508_Fire2.mp3"), 1.f);
                        gameInstance->PlaySoundEffect(TEXT("1508_Fire.ogg"), 1.f);
                    }
                }

               
                
            }
            else if (state & FIRE)
            {
                _int iFire = GetPlayerBody()->GetAnimationIndexByAnimationName("FIRE", GetCurrentModelIndex());
                _int iCur = GetPlayerBody()->GetCurrentPlayingAnimIndex();
                _uint iModel = GetPlayerBody()->GetCurrentModelIndex();

                if (iFire == iCur)
                {
                    if (0 == GetCurrentModelIndex() || 1 == GetCurrentModelIndex())
                    {
                        defaultFireCount++;
                        defaultFireCount %= defaultFireCountMax;
                    }

                    SetResetState(FIRE);
                    ActivateGunMuzzleEffect(defaultFireCount);
                    GetPlayerWeapon()->Fire();
                    startAcc = true;
                    accAttackCoolTime = 0.f;

                    UpdateUIGunFire();
                    startAccFontSize = true;
                    static_cast<UICrossHair*>(gameInstance->GetEleUI("UIPlayerCrossHair"))->StartScaling();


                    if (iModel == 0)
                    {
                        gameInstance->PlaySoundEffect(TEXT("1205_Fire.ogg"), 1.f);
                    }
                    else if (iModel == 1)
                    {
                        gameInstance->PlaySoundEffect(TEXT("1004_Fire.ogg"), 1.f);
                    }
                    else if (iModel == 3)
                    {
                        
                    }

                }
            }
            else if ((state & JUMP))
            {

            }
        }
    }

    if (startAcc)
    {
        accAttackCoolTime += fTimeDelta;
        if (accAttackCoolTime >= attackCoolTimes[GetCurrentModelIndex()])
        {
            accAttackCoolTime = 0.f;
            startAcc = false;
        }
    }


    // UIPlayerGunInfoBG
    if (startAccFontSize)
    {
        const static _float fMaxTime = 0.2f;
        static _float fAcc = 0.f;
        _int iCurModel = GetCurrentModelIndex();

        // todo
        fAcc += fTimeDelta;
        if (fAcc < fMaxTime / 2.f)
        {
            UIFont* pUIFont = static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", "UIPlayerBulletFontTwo"));
            if (pUIFont)
            {
                pUIFont->StartIncreaseScaling();
            }
        }
        else if (fAcc < fMaxTime)
        {
            UIFont* pUIFont = static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", "UIPlayerBulletFontTwo"));
            if (pUIFont)
            {
                pUIFont->StartDecreaseScaling();
            }
        }
        else
        {
            fAcc = 0.f;
            startAccFontSize = false;

            UIFont* pUIFont = static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", "UIPlayerBulletFontTwo"));
            if (pUIFont)
            {
                pUIFont->StopScaling();
            }
        }
    }
}

void Player::KeySwap(_float fTimeDelta)
{
    // IDLE 또는 Walk상태에서만 스왑이 가능하도록 한다.
    if ((state & IDLE) || (state & WALK))
    {
        // 1번 무기로 변경
        if (gameInstance->KeyDown(KEY::NUM1))
        {
            if (PLAYER_MODEL_INDEX::RIGHT_1201 != (PLAYER_MODEL_INDEX)nextDrawModelIndex)
                ReadyToPlayPutAnimation(static_cast<_uint>(PLAYER_MODEL_INDEX::RIGHT_1201));

            UpdateUIGunMagSwap(0);
        }
        // 2번 무기로 변경
        else if (gameInstance->KeyDown(KEY::NUM2))
        {
            if (PLAYER_MODEL_INDEX::RIGHT_1004 != (PLAYER_MODEL_INDEX)nextDrawModelIndex)
                ReadyToPlayPutAnimation(static_cast<_uint>(PLAYER_MODEL_INDEX::RIGHT_1004));

            UpdateUIGunMagSwap(1);
        }
        // 3번 무기로 변경
        else if (gameInstance->KeyDown(KEY::NUM3))
        {
            if (PLAYER_MODEL_INDEX::RIGHT_1503 != (PLAYER_MODEL_INDEX)nextDrawModelIndex)
                ReadyToPlayPutAnimation(static_cast<_uint>(PLAYER_MODEL_INDEX::RIGHT_1503));

            UpdateUIGunMagSwap(2);
        }
        // 4번 무기로 변경
        else if (gameInstance->KeyDown(KEY::NUM4))
        {
            if (PLAYER_MODEL_INDEX::RIGHT_1508 != (PLAYER_MODEL_INDEX)nextDrawModelIndex)
                ReadyToPlayPutAnimation(static_cast<_uint>(PLAYER_MODEL_INDEX::RIGHT_1508));

            UpdateUIGunMagSwap(3);
        }

        RememberPrevState();
    }
}

// UITexPlayerDashEffect
void Player::KeyDash(_float fTimeDelta)
{
    if (!dashReStart)
        return;

    if (gameInstance->KeyDown(KEY::LSHIFT))
    {
        if (((WALK & state) || RELOAD & state) && movePressCount == 1)
        {
            if (LEFT & keyDir)
                dashDir = LEFT;
            else if (RIGHT & keyDir)
                dashDir = RIGHT;
            else if (FRONT & keyDir)
                dashDir = FRONT;
            else if (BACK & keyDir)
                dashDir = BACK;

            dash = true;

            auto pDashUI = static_cast<UITex*>(gameInstance->GetEleUI("UITexPlayerDashEffect"));
            if (pDashUI)
            {
                pDashUI->ActiveRender();
                pDashUI->StartAlphaEffect();
            }


            static _int g_iRand = 0;

            g_iRand = (_int)gameInstance->ComputeRandom(0.f, 1.99f);
            if (g_iRand == 0)
                gameInstance->PlaySoundEffect(TEXT("PlayerDash.mp3"), 1.f);
            else if (g_iRand == 1)
                gameInstance->PlaySoundEffect(TEXT("PlayerDash2.mp3"), 1.f);
        }
    }
}

// UIPlayerSkillMidBG : parent
// UIPlayerSkillMid : child
// UIPlayerSkillMidAnim
void Player::KeySkillMid(_float fTimeDelta)
{
    if (gameInstance->KeyDown(KEY::Q))
    {
        if (((WALK & state) || IDLE & state))
        {
            skillMid = true;
            auto pSkillMid = static_cast<UITex*>(gameInstance->GetEleUIFromPanel("UIPlayerSkillMidBG", "UIPlayerSkillMid"));
            if (!pSkillMid)
            {
                SHOW_ERROR_MESSAGE("CPlayer::KeySkillMid Error nullptr");
                return;
            }

            pSkillMid->SetUseTexCoordFlex();
            pSkillMid->SetTexCoordX(0.f);

            /*CUITex* pUI = static_cast<CUITex*>(m_pGameInst->GetEleUI("UITexVictory"));
            if (pUI)
            {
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


            auto pSkillMidAnim = static_cast<UITex*>(gameInstance->GetEleUIFromPanel("UIPlayerSkillMidBG", "UIPlayerSkillMidAnim"));
            pSkillMidAnim->StopAnim();
        }
    }
}

void Player::LockCursorToCenter()
{
    if (!gameInputEnabled || GetForegroundWindow() != g_hWnd)
        return;

    // 클라이언트 영역의 가운데 위치 계산
    RECT rect;
    GetClientRect(g_hWnd, &rect);
    _int centerX = (rect.right - rect.left) / 2;
    _int centerY = (rect.bottom - rect.top) / 2;

    // 화면 좌표로 변환
    POINT centerPos = { centerX, centerY };
    ClientToScreen(g_hWnd, &centerPos);

    // 커서를 화면 가운데로 이동
    SetCursorPos(centerPos.x, centerPos.y);
}

void Player::UpdateCurrentEndAnimation()
{
    if (false == strcmp("FIRE", currentEndAnimationName.c_str()))
    {
        if (RESET == pendingState)
            SetForceState(IDLE);
        else
            SetForceState(pendingState);

        ClearPendingState();
        currentEndAnimationName = "NONE";
    }
    else if (false == strcmp("RELOAD", currentEndAnimationName.c_str()))
    {   
        if (RESET == pendingState)
            SetForceState(IDLE);
        else
            SetForceState(pendingState);

        ClearPendingState();
        currentEndAnimationName = "NONE";
    }
    else if (false == strcmp("PUT", currentEndAnimationName.c_str()))
    {
        SetForceState(DRAW);
        ClearPendingState();
        currentEndAnimationName = "NONE";
    }
    else if (false == strcmp("DRAW", currentEndAnimationName.c_str()))
    {

        if (RESET == pendingState)
        {
            SetForceState(IDLE);
        }
        else
        {
            SetForceState(pendingState);
        }
        
        ClearPendingState();
        currentEndAnimationName = "NONE";

        UITex* pUITex = static_cast<UITex*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", "UIPlayerGunTex"));
        if (pUITex)
        {
            pUITex->SetGunTexIdx(GetCurrentModelIndex());
        }
    }
}

PlayerBody* Player::GetPlayerBody()
{
    return static_cast<PlayerBody*>(partObjects[PART_BODY].get());
}

PlayerWeapon* Player::GetPlayerWeapon()
{
    return static_cast<PlayerWeapon*>(partObjects[PART_WEAPON].get());
}

_uint Player::GetCurrentModelIndex()
{
    return GetPlayerBody()->GetCurrentModelIndex();
}

void Player::ReadyToPlayPutAnimation(_uint iNextDrawModelIndex)
{
    SetForceState(PUT);
    SetNextDrawModelIndex(iNextDrawModelIndex);   
}

void Player::ActivateGunMuzzleEffect(_uint iGunFireCount)
{
    dynamic_cast<PlayerWeapon*>(partObjects[PART_WEAPON].get())->ActivateGunMuzzleEffect(GetCurrentModelIndex());
}


// Layer_UI_PlayerInfoBG
// UIPlayerInfoBG
// UIPlayerBPBarBlue
// UIPlayerBPBarGreen


// UIPlayerHPBlueFirst

// UITexPlayerDamagedEffect
void Player::SetDamage(_int iDamage)
{
    if (!getDamageCoolDone)
        return;

    getDamageCoolDone = false;

    __super::SetDamage(iDamage);

    if (hp < 0)
        return;

    UpdateHPUI();

    auto pUITex = static_cast<UITex*>(gameInstance->GetEleUI("UITexPlayerDamagedEffect"));
    if (pUITex)
    {
        pUITex->ActiveRender();
        pUITex->StartAlphaEffect();
    }
    

    static _int iRand = 1;
    if (iRand == 0)
    {
        gameInstance->PlaySoundEffect(TEXT("PlayerGetDamage1.mp3"), 1.f);
        iRand = 1;
    }
    else if (iRand == 1)
    {
        gameInstance->PlaySoundEffect(TEXT("PlayerGetDamage2.mp3"), 1.f);
        iRand = 0;
    }
}

void Player::UpdateHPUI()
{
    _int iHalf = 200 >> 1;

    if (iHalf < hp)
    {
        static_cast<UIHPBar*>(gameInstance->GetEleUIFromPanel("UIPlayerInfoBG", "UIPlayerBPBarBlue"))->SetHPValPlayer(hp % 100);
        static_cast<UIHPBar*>(gameInstance->GetEleUIFromPanel("UIPlayerInfoBG", "UIPlayerBPBarGreen"))->SetHPValPlayer(100);

        _uint iHP = hp - 100;
        _uint iMod = 100;

        for (_int i = 0; i < 3; ++i)
        {
            fontBlueNums[i] = iHP / iMod;
            iHP -= fontBlueNums[i] * iMod;
            iMod /= 10;
            static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerInfoBG", hpFontBlueNames[i]))->SetNum(fontBlueNums[i]);
        }
    }
    else
    {
        static_cast<UIHPBar*>(gameInstance->GetEleUIFromPanel("UIPlayerInfoBG", "UIPlayerBPBarBlue"))->SetHPValPlayer(0);
        static_cast<UIHPBar*>(gameInstance->GetEleUIFromPanel("UIPlayerInfoBG", "UIPlayerBPBarGreen"))->SetHPValPlayer(hp);
        
        // FontBlue
        static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerInfoBG", "UIPlayerHPBlueFirst"))->SetNum(0);
        static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerInfoBG", "UIPlayerHPBlueTwo"))->SetNum(0);
        static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerInfoBG", "UIPlayerHPBlueThree"))->SetNum(0);

        _uint iHP = hp;
        _uint iMod = 100;

        for (_int i = 0; i < 3; ++i)
        {
            fontGreenNums[i] = iHP / iMod;
            iHP -= fontGreenNums[i] * iMod;
            iMod /= 10;
            static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerInfoBG", hpFontGreenNames[i]))->SetNum(fontGreenNums[i]);
        }
    }
}

_bool Player::CheckMag()
{
    return curMagCnt[GetCurrentModelIndex()];
}


// UIPlayerGunInfoBG
void Player::UpdateUIGunFire()
{
    _int iModelIdx = GetCurrentModelIndex();
    _int iBullet = --curMagCnt[iModelIdx];

    if (curMagCnt[iModelIdx] < 0)
    {
        SHOW_ERROR_MESSAGE("CurMag Can't Neg");
    }

    static string strBulletFonts[6] =
    {
        "UIPlayerBulletFontFirst", "UIPlayerBulletFontTwo", "UIPlayerBulletFontThree", "UIPlayerBulletFontFour", "UIPlayerBulletFontFive", \
        "UIPlayerBulletFontSix"
    };

    // 2자리라면
    if (iBullet / 10)
    {
        _int iFirst = iBullet / 10;
        _int iTwo = iBullet % 10;

        gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", strBulletFonts[0])->ActiveRender();
        gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", strBulletFonts[1])->ActiveRender();

        static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", strBulletFonts[0]))->SetNum(iFirst);
        static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", strBulletFonts[1]))->SetNum(iTwo);
    }
    // 1자리 라면
    else
    {
        _int iTwo = iBullet % 10;
        gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", strBulletFonts[0])->DeActiveRender();
        gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", strBulletFonts[1])->ActiveRender();

        static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", strBulletFonts[1]))->SetNum(iTwo);
    }


    // GameInst->GetEleUIFromPanel("");
}

void Player::UpdateUIReload()
{
    _int iCurModelIdx = GetCurrentModelIndex();

    if (!magCnt[iCurModelIdx])
        return;

    if (0 == iCurModelIdx)
    {
        curMagCnt[iCurModelIdx] = 9;
        static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", bulletFonts[1]))->SetNum(9);
    }
    else
    {
        _int iMaxGunMag = maxMagCnt[iCurModelIdx];
        _int iCurBulletCnt = curMagCnt[iCurModelIdx];
        _int iFillMagCnt = maxMagCnt[iCurModelIdx] - iCurBulletCnt;

        if (0 >= magCnt[iCurModelIdx] && iCurModelIdx > 0)
        {
            SHOW_ERROR_MESSAGE("Bullet Cnt : 0");
        }

        if (magCnt[iCurModelIdx] >= iFillMagCnt)
        {
            magCnt[iCurModelIdx] -= iFillMagCnt;
        }
        else
        {
            iFillMagCnt = magCnt[iCurModelIdx];
            magCnt[iCurModelIdx] = 0;
        }

        curMagCnt[iCurModelIdx] += iFillMagCnt;

        _int iCurCnt = curMagCnt[iCurModelIdx];

        // 두자리 라면
        if (curMagCnt[iCurModelIdx] / 10)
        {
            static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", bulletFonts[0]))->SetNum(iCurCnt / 10);
            static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", bulletFonts[1]))->SetNum(iCurCnt % 10);

            static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", bulletFonts[0]))->ActiveRender();
            static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", bulletFonts[1]))->ActiveRender();
        }
        // 한자리 라면
        else if (curMagCnt[iCurModelIdx] % 10)
        {
            static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", bulletFonts[1]))->SetNum(iCurCnt % 10);
            static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", bulletFonts[1]))->ActiveRender();
        }
        // 0이라면
        else
        {
            static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", bulletFonts[1]))->SetNum(0);
            static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", bulletFonts[1]))->ActiveRender();
        }

        _int iMagCnt = magCnt[iCurModelIdx];
        if (iMagCnt / 100)
        {
            static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", bulletFonts[3]))->ActiveRender();
            static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", bulletFonts[4]))->ActiveRender();
            static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", bulletFonts[5]))->ActiveRender();

            static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", bulletFonts[3]))->SetNum(iMagCnt / 100);
            static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", bulletFonts[4]))->SetNum((iMagCnt % 100) / 10);
            static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", bulletFonts[5]))->SetNum((iMagCnt % 10));
        }
        else if (iMagCnt / 10)
        {
            static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", bulletFonts[3]))->ActiveRender();
            static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", bulletFonts[4]))->ActiveRender();
            static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", bulletFonts[5]))->DeActiveRender();

            static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", bulletFonts[3]))->SetNum((iMagCnt % 100) / 10);
            static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", bulletFonts[4]))->SetNum(iMagCnt % 10);
        }
        else if (iMagCnt % 10)
        {
            static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", bulletFonts[3]))->ActiveRender();
            static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", bulletFonts[4]))->DeActiveRender();
            static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", bulletFonts[5]))->DeActiveRender();

            static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", bulletFonts[3]))->SetNum(iMagCnt % 10);
        }
        else
        {
            static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", bulletFonts[3]))->ActiveRender();
            static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", bulletFonts[4]))->DeActiveRender();
            static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", bulletFonts[5]))->DeActiveRender();

            static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", bulletFonts[3]))->SetNum(0);
        }
    }
}

void Player::UpdateUIGunMagSwap(_int iNextModel)
{

    _int iCurBulletCnt = curMagCnt[iNextModel];
    _int iCurMagCnt = magCnt[iNextModel];

    if (0 == iNextModel)
    {
        // Render
        static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", bulletFonts[0]))->DeActiveRender();
        static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", bulletFonts[1]))->ActiveRender();
        static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", bulletFonts[3]))->ActiveRender();
        static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", bulletFonts[4]))->DeActiveRender();
        static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", bulletFonts[5]))->DeActiveRender();

        // Bullet, Mag Cnt
        static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", bulletFonts[1]))->SetNum(iCurBulletCnt);
        static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", bulletFonts[3]))->SetNum(10);
    }
    else
    {
        // 두자리 인 경우
        if (iCurBulletCnt / 10)
        {
            // Render
            static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", bulletFonts[0]))->ActiveRender();
            static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", bulletFonts[1]))->ActiveRender();

            // Bullet
            static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", bulletFonts[0]))->SetNum(iCurBulletCnt / 10);
            static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", bulletFonts[1]))->SetNum(iCurBulletCnt % 10);
        }
        // 한자리 인 경우
        else if (iCurBulletCnt % 10)
        {
            // Render
            static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", bulletFonts[0]))->DeActiveRender();
            static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", bulletFonts[1]))->ActiveRender();

            // Bullet
            static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", bulletFonts[1]))->SetNum(iCurBulletCnt % 10);
        }
        // 0 인경우
        else
        {
            // Render
            static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", bulletFonts[0]))->DeActiveRender();
            static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", bulletFonts[1]))->ActiveRender();

            // Bullet
            static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", bulletFonts[1]))->SetNum(0);
        }

        _int iTmp = iCurMagCnt;
        // Mag
        if (iCurMagCnt / 100) // 3자리
        {
            // Render
            static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", bulletFonts[3]))->ActiveRender();
            static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", bulletFonts[4]))->ActiveRender();
            static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", bulletFonts[5]))->ActiveRender();

            // Bullet
            static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", bulletFonts[3]))->SetNum(iTmp / 100);
            iTmp -= (100 * (iTmp / 100));

            static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", bulletFonts[4]))->SetNum(iTmp / 10);
            iTmp -= (10 * (iTmp / 10));

            static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", bulletFonts[3]))->SetNum(iTmp % 10);
        }
        // 2자리 인경우
        else if (iCurMagCnt / 10)
        {
            // Render
            static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", bulletFonts[3]))->ActiveRender();
            static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", bulletFonts[4]))->ActiveRender();
            static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", bulletFonts[5]))->DeActiveRender();


            static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", bulletFonts[3]))->SetNum(iTmp / 10);
            iTmp -= (10 * (iTmp / 10));

            static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", bulletFonts[4]))->SetNum(iTmp % 10);
        }
        // 한자리 인경우
        else if (iCurMagCnt % 10)
        {
            // Render
            static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", bulletFonts[3]))->ActiveRender();
            static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", bulletFonts[4]))->DeActiveRender();
            static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", bulletFonts[5]))->DeActiveRender();

            static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", bulletFonts[3]))->SetNum(iTmp % 10);

        }
        // 0인 경우
        else
        {
            static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", bulletFonts[3]))->ActiveRender();
            static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", bulletFonts[4]))->DeActiveRender();
            static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", bulletFonts[5]))->DeActiveRender();

            static_cast<UIFont*>(gameInstance->GetEleUIFromPanel("UIPlayerGunInfoBG", bulletFonts[3]))->SetNum(0);
        }
    }
}

void Player::UpdateDash(_float fTimeDelta)
{
    static _float fAcc = 0.f;

    fAcc += fTimeDelta;

    if (fAcc >= dashTime)
    {
        fAcc = 0.f;
        // UpdateDashUI(fAcc);
        dash = false;
        return;
    }

    if (LEFT & dashDir)
    {
        transformCom->GoLeft(fTimeDelta * dashSP, navigationComs[GetNavMeshIdx()]);
    }
    else if (RIGHT & dashDir)
    {
        transformCom->GoRight(fTimeDelta * dashSP, navigationComs[GetNavMeshIdx()]);
    }
    else if (FRONT & dashDir)
    {
        transformCom->GoFoward(fTimeDelta * dashSP, navigationComs[GetNavMeshIdx()]);
    }
    else if (BACK & dashDir)
    {
        transformCom->GoBackward(fTimeDelta * dashSP, navigationComs[GetNavMeshIdx()]);
    }
}

// UIPlayerSkillBG
void Player::UpdateDashUI(_float fTimeDelta)
{
    static _bool bDash = false;
    static _float fCurRatio = 0.f;
    const static _float fCoolTime = 1.f;

    if (dash)
    {
        dashReStart = false;
        bDash = true;
    }

    if (bDash)
    {
        fCurRatio += fTimeDelta;

        if (fCurRatio > fCoolTime)
        {
            fCurRatio = fCoolTime;
            bDash = false;
            dashReStart = true;
        }

        UITex* pUITex = static_cast<UITex*>(gameInstance->GetEleUIFromPanel("UIPlayerSkillBG", "UIPlayerSkillDash"));
        if (pUITex)
        {
            pUITex->SetUseTexCoordFlex();
            pUITex->SetTexCoordX(fCurRatio);
        }

        if (!bDash)
            fCurRatio = 0.f;
    }
}

void Player::UpdateDashUIEffect(_float fTimeDelta)
{

}

HRESULT Player::ReadyComponents()
{
    // Com_Collider
    {
        BoundingAABB::BOUND_AABB_DESC		ColliderDesc{};
        ColliderDesc.vExtents = _float3(0.3f, 0.7f, 0.3f);
        ColliderDesc.vCenter = _float3(0.f, ColliderDesc.vExtents.y - 1.5f, 0.f);

        if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Collider_AABB"), TEXT("Com_Collider"), reinterpret_cast<Component**>(&colliderCom), &ColliderDesc)))
            return E_FAIL;

        colliderCom->SetCollisionOwner(this);
    }

    /* Com_Navigation */
    {
        if (FAILED(ReadyNavMesh()))
            return E_FAIL;
    }

    return S_OK;
}

HRESULT Player::ReadyPartObjects()
{
    // Body
    {
        StateObjectBody::STATE_OBJECT_BODY_DESC Desc = {};
        Desc.pParentMatrix = transformCom->GetWorldMatrixPtr();
        Desc.pState = &state;
        Desc.pPrevState = &prevState;
        Desc.pOwner = this;
        Desc.iNumModels = 4;
        Desc.strObjectTag = "PLAYER_BODY";
        Desc.iLevelIndex = levelIndex;

        partObjects[PART_BODY] = gameInstance->CloneGameObject(LEVEL_GLOBAL, TEXT("Prototype_GameObject_PlayerBody"), &Desc);
        if (partObjects[PART_BODY]) partObjects[PART_BODY]->SetParentObject(shared_from_this());
        if (nullptr == partObjects[PART_BODY]) 
            return E_FAIL;
    }

    // Weapon
    {
        PlayerWeapon::PLAYER_WEAPON_DESC PlayerWeaponDesc = {};

        PlayerWeaponDesc.pParentMatrix = transformCom->GetWorldMatrixPtr();

        PlayerWeaponDesc.iNumModels = 4;

        vector<const _float4x4*> pSocketMatrices;
        PlayerBody* pBody = static_cast<PlayerBody*>(partObjects[PART_BODY].get());
        PlayerWeaponDesc.pSocketMatrix = pBody->GetModelSocketMatrix("Bip001 Prop1", 0);

        pSocketMatrices.push_back(pBody->GetModelSocketMatrix("Bip001 Prop1", 0));
        pSocketMatrices.push_back(pBody->GetModelSocketMatrix("Bip001 Prop1", 1));
        pSocketMatrices.push_back(pBody->GetModelSocketMatrix("Bip001 Prop1", 2));
        pSocketMatrices.push_back(pBody->GetModelSocketMatrix("Bip001 Prop1", 3));

        PlayerWeaponDesc.pOwner = this;
        PlayerWeaponDesc.pState = &state;
        PlayerWeaponDesc.strObjectTag = "PLAYER_WEAPON";
        PlayerWeaponDesc.pSocketMatrices = &pSocketMatrices;
        PlayerWeaponDesc.iLevelIndex = levelIndex;

        
        partObjects[PART_WEAPON] = gameInstance->CloneGameObject(LEVEL_GLOBAL, TEXT("Prototype_GameObject_PlayerWeapon"), &PlayerWeaponDesc);
        if (partObjects[PART_WEAPON]) partObjects[PART_WEAPON]->SetParentObject(shared_from_this());
        if (nullptr == partObjects[PART_WEAPON])
            return E_FAIL;
    }

    return S_OK;
}

shared_ptr<Player> Player::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
    auto pInstance = make_shared<Player>(pDevice, pContext);

    if (FAILED(pInstance->InitializePrototype()))
    {
        SHOW_ERROR_MESSAGE("Failed to Created : CPlayer");
        return nullptr;
    }

    return pInstance;
}

shared_ptr<GameObject> Player::Clone(void* pArg)
{
    auto pInstance = make_shared<Player>(*this);

    if (FAILED(pInstance->Initialize(pArg)))
    {
        SHOW_ERROR_MESSAGE("Failed to Cloned : CPlayer");
        return nullptr;
    }

    return pInstance;
}

Player::~Player() = default;
