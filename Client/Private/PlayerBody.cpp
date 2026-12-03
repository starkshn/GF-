#include "pch.h"
#include "PlayerBody.h"
#include "GameInstance.h"
#include "Model.h"
#include "Player.h"


PlayerBody::PlayerBody(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    StateObjectBody(pDevice, pContext)
{
}

PlayerBody::PlayerBody(const PlayerBody& Prototype)
    :
    StateObjectBody(Prototype)
{
}

HRESULT PlayerBody::InitializePrototype()
{
    return S_OK;
}

HRESULT PlayerBody::Initialize(void* pArg)
{
    if (nullptr != pArg)
    {
        STATE_OBJECT_BODY_DESC* pDesc = static_cast<STATE_OBJECT_BODY_DESC*>(pArg);
        player = dynamic_cast<Player*>(pDesc->pOwner);
        if (nullptr == player)
            return E_FAIL;
    }

    if (FAILED(__super::Initialize(pArg)))
        return E_FAIL;

    if (FAILED(ReadyComponents()))
        return E_FAIL;

    if (FAILED(LoadPlayerAnimations()))
        return E_FAIL;

    if (FAILED(SetupPlayerModelFirstAnimationsState()))
        return E_FAIL;

    // 초기 TransformationMatrix설정
    if (FAILED(SetupPlayerModelFristTransformationMatrices()))
        return E_FAIL;

    // 임시 나중에 RIGHT_1201로
    SetCurrentModelIndex((_uint)PLAYER_MODEL_INDEX::RIGHT_1201);

    return S_OK;
}

void PlayerBody::PriorityUpdate(_float fTimeDelta)
{

}

void PlayerBody::Update(_float fTimeDelta)
{
    if (CanChangeAnimation())
    {
        ChangeAnimationByAnimIndex(GetAnimationIndexByState(prevTickState, GetCurrentModelIndex()), GetAnimationIndexByState(*state, GetCurrentModelIndex()), GetCurrentModelIndex());
        prevTickState = *state;
    }

    isAnimationPlaying = modelComs[GetCurrentModelIndex()]->UpdateAnimation(fTimeDelta, true);

    // 애니매이션이 끝난 경우
    if (false == isAnimationPlaying)
    {
        AnimationEnd(GetCurrentModelIndex());
        isAnimationPlaying = true;

        if (isInterpolationing)
        {
            interpolationIndex = -1;
            isInterpolationing = false;
        }
    }


    if (Player::DRAW & *state)
        tempAccTime += fTimeDelta;

    if (Player::DRAW & *state)
        FindAlertPoint(Player::DRAW, *state, "DRAW", "DRAW");

    // 현재 CTestPlayerBody의 월드 행렬은 나의 월드 변환행렬(다른 말로 로컬 변환행렬) 곱하기 부모의 월드 변환행렬이 된다.
    XMStoreFloat4x4(&worldMatrix, transformCom->GetWorldMatrix() * XMLoadFloat4x4(parentMatrix));


    CheckAlertPointSoundName();
}

void PlayerBody::LateUpdate(_float fTimeDelta)
{
    gameInstance->AddRenderObject(Renderer::RG_NONBLEND, this);
    // m_pGameInst->AddRenderObject(CRenderer::RG_SHADOW, this);
}

HRESULT PlayerBody::Render()
{
    if (FAILED(BindShaderResources()))
        return E_FAIL;

    // 현재 사용하고 있는 모델의 메쉬 개수를 가져온다.
    _uint   iNumMeshes = modelComs[GetCurrentModelIndex()]->GetNumMeshes();

    _int iMd = GetCurrentModelIndex();

    for (_uint i = 0; i < iNumMeshes; ++i)
    {
        if (FAILED(modelComs[GetCurrentModelIndex()]->BindMaterial(shaderCom, "g_DiffuseTexture", i, aiTextureType_DIFFUSE)))
            return E_FAIL;

        if (FAILED(modelComs[GetCurrentModelIndex()]->BindBoneMatrices(shaderCom, "g_BoneMatrices", i)))
            return E_FAIL;

  /*      if (i == 0)
            continue;*/
        shaderCom->ApplyPass(SkinnedMeshPass::GBuffer);
        modelComs[GetCurrentModelIndex()]->Render(i);
    }

    return S_OK;
}

HRESULT PlayerBody::RenderShadow()
{
    if (FAILED(shaderCom->BindMatrix("g_WorldMatrix", &worldMatrix)))
        return E_FAIL;

    if (FAILED(shaderCom->BindMatrix("g_ViewMatrix", gameInstance->GetShadowTransform(Shadow::D3DTS_VIEW))))
        return E_FAIL;

    if (FAILED(shaderCom->BindMatrix("g_ProjMatrix", gameInstance->GetShadowTransform(Shadow::D3DTS_PROJ))))
        return E_FAIL;

    _uint		iNumMeshes = modelComs[GetCurrentModelIndex()]->GetNumMeshes();

    for (_uint i = 0; i < iNumMeshes; i++)
    {
        if (FAILED(modelComs[GetCurrentModelIndex()]->BindMaterial(shaderCom, "g_DiffuseTexture", i, aiTextureType_DIFFUSE, 0)))
            return E_FAIL;
        if (FAILED(modelComs[GetCurrentModelIndex()]->BindBoneMatrices(shaderCom, "g_BoneMatrices", i)))
            return E_FAIL;

        shaderCom->ApplyPass(SkinnedMeshPass::ShadowDepth);
        modelComs[GetCurrentModelIndex()]->Render(i);
    }

    return S_OK;
}

HRESULT PlayerBody::LoadPlayerAnimations()
{
    // 1201_Right, 0 : FIRE, 2 : RELOAD, 4 : IDLE, 5, WALK, 6 : JUMP

    for (_uint i = 0; i < numModels; ++i)
    {
        if (nullptr != modelComs[i])
        {
            if (PLAYER_MODEL_INDEX::RIGHT_1201 == (PLAYER_MODEL_INDEX)i)
            {
                modelComs[i]->LoadAnimFile(LOADANIMTYPE::LOADANIM_IDLE, "1201_Right");
                modelComs[i]->LoadAnimFile(LOADANIMTYPE::LOADANIM_WALK, "1201_Right");
                modelComs[i]->LoadAnimFile(LOADANIMTYPE::LOADANIM_JUMP, "1201_Right");
                modelComs[i]->LoadAnimFile(LOADANIMTYPE::LOADANIM_PUT, "1201_Right");
                modelComs[i]->LoadAnimFile(LOADANIMTYPE::LOADANIM_DRAW, "1201_Right");
                modelComs[i]->LoadAnimFile(LOADANIMTYPE::LOADANIM_HOME, "1201_Right");

                modelComs[i]->SetAnimationName(0, "FIRE");
                modelComs[i]->GetAnimation(0)->SetInterpolationTime(0.1f);

                modelComs[i]->SetAnimationName(2, "RELOAD");

                modelComs[i]->SetAnimationName(4, "IDLE");
                modelComs[i]->GetAnimation(4)->SetInterpolationTime(0.1f);

                modelComs[i]->SetAnimationName(5, "WALK");
                modelComs[i]->GetAnimation(5)->SetInterpolationTime(0.1f);

                modelComs[i]->SetAnimationName(6, "JUMP");
                modelComs[i]->GetAnimation(6)->SetInterpolationTime(0.1f);


                modelComs[i]->SetAnimationName(7, "PUT");
                modelComs[i]->GetAnimation(7)->SetInterpolationTime(0.1f);
                {
                    Animation* pPutAnim = modelComs[0]->GetAnimation(7);
                    pPutAnim->InsertAlertPointSound("PUT", 0.1f);
                }

                modelComs[i]->SetAnimationName(8, "DRAW");
                Animation* pDrawAnim = modelComs[0]->GetAnimation(8);
                {
                    pDrawAnim->InsertAlertPoint("DRAW", 1.5f);
                    pDrawAnim->InsertAlertPointSound("DRAW", 0.8f);
                }


                modelComs[i]->GetAnimation(8)->SetInterpolationTime(0.1f);
                modelComs[i]->SetAnimationName(9, "HOME");


                modelsAnimationNames[i].insert({ "IDLE", 4 });
                modelsAnimationNames[i].insert({ "WALK", 5 });
                modelsAnimationNames[i].insert({ "JUMP", 6 });
                modelsAnimationNames[i].insert({ "FIRE", 0 });
                modelsAnimationNames[i].insert({ "RELOAD", 2 });
                {
                    Animation* pAnim = modelComs[0]->GetAnimation(2);
                    pAnim->InsertAlertPointSound("RELOAD_START", 0.25f);
                    pAnim->InsertAlertPointSound("RELOAD_END", 0.5f);
                    pAnim->InsertAlertPointSound("RELOAD_FINAL", 1.25f);
                }





                modelsAnimationNames[i].insert({ "PUT", 7 });
                modelsAnimationNames[i].insert({ "DRAW", 8 });
                modelsAnimationNames[i].insert({ "HOME", 9 });
            }
            else if (PLAYER_MODEL_INDEX::RIGHT_1004 == (PLAYER_MODEL_INDEX)i)
            {

                // 1004 불꽃비늘
                // 0 : 못씀, 1 : 장전, 2 : 못씀, 3 : 못씀, 4 : 발사, 5 : IDLE, 6 : WALk, 7 : PUT, 8 : DRAW
                modelComs[i]->LoadAnimFile(LOADANIMTYPE::LOADANIM_IDLE, "1004_Right");
                modelComs[i]->LoadAnimFile(LOADANIMTYPE::LOADANIM_WALK, "1004_Right");
                modelComs[i]->LoadAnimFile(LOADANIMTYPE::LOADANIM_PUT, "1004_Right");
                modelComs[i]->LoadAnimFile(LOADANIMTYPE::LOADANIM_DRAW, "1004_Right");

                modelComs[i]->SetAnimationName(5, "IDLE");
                modelComs[i]->GetAnimation(5)->SetInterpolationTime(0.1f);

                modelComs[i]->SetAnimationName(6, "WALK");
                modelComs[i]->GetAnimation(6)->SetInterpolationTime(0.1f);

                modelComs[i]->SetAnimationName(4, "FIRE");
                modelComs[i]->SetAnimationName(1, "RELOAD");
                {
                    Animation* pAnim = modelComs[1]->GetAnimation(1);
                    pAnim->InsertAlertPointSound("RELOAD", 0.5);
                }

                modelComs[i]->SetAnimationName(7, "PUT");
                modelComs[i]->GetAnimation(7)->SetInterpolationTime(0.1f);
                {
                    Animation* pPutAnim = modelComs[1]->GetAnimation(7);
                    pPutAnim->InsertAlertPointSound("PUT", 0.1f);
                }

                modelComs[i]->SetAnimationName(8, "DRAW");
                Animation* pDrawAnim = modelComs[1]->GetAnimation(8);
                {
                    pDrawAnim->InsertAlertPoint("DRAW", 1.5f);
                    pDrawAnim->InsertAlertPointSound("DRAW", 0.5f);
                }

                modelComs[i]->GetAnimation(8)->SetInterpolationTime(0.1f);

                modelsAnimationNames[i].insert({ "IDLE", 5 });
                modelsAnimationNames[i].insert({ "WALK", 6 });
                modelsAnimationNames[i].insert({ "FIRE", 4 });
                modelsAnimationNames[i].insert({ "RELOAD", 1 });
                modelsAnimationNames[i].insert({ "PUT", 7 });
                modelsAnimationNames[i].insert({ "DRAW", 8 });
            }
            else if (PLAYER_MODEL_INDEX::RIGHT_1503 == (PLAYER_MODEL_INDEX)i)
            {
                // 0 : 못씀, 1 : RELOAD, 2 : X, 3 : FIRE, 4 : X, 5 : X
                modelComs[i]->LoadAnimFile(LOADANIMTYPE::LOADANIM_IDLE, "1503_Right");
                modelComs[i]->LoadAnimFile(LOADANIMTYPE::LOADANIM_WALK, "1503_Right");
                modelComs[i]->LoadAnimFile(LOADANIMTYPE::LOADANIM_PUT, "1503_Right");
                modelComs[i]->LoadAnimFile(LOADANIMTYPE::LOADANIM_DRAW, "1503_Right");

                modelComs[i]->SetAnimationName(6, "IDLE");
                modelComs[i]->SetAnimationName(7, "WALK");
                modelComs[i]->SetAnimationName(3, "FIRE");
                modelComs[i]->SetAnimationName(1, "RELOAD");
                modelComs[i]->SetAnimationName(8, "PUT");
                {
                    Animation* pPutAnim = modelComs[2]->GetAnimation(8);
                    pPutAnim->InsertAlertPoint("PUT", 0.15f);
                }


                modelComs[i]->SetAnimationName(9, "DRAW");
                Animation* pDrawAnim = modelComs[2]->GetAnimation(9);
                pDrawAnim->InsertAlertPoint("DRAW", 1.5f);
                {
                    pDrawAnim->InsertAlertPointSound("DRAW", 0.5f);
                }

                modelsAnimationNames[i].insert({ "IDLE", 6 });
                modelsAnimationNames[i].insert({ "WALK", 7 });
                modelsAnimationNames[i].insert({ "FIRE", 3 });
                modelsAnimationNames[i].insert({ "RELOAD", 1 });
                {
                    {
                        Animation* pAnim = modelComs[2]->GetAnimation(1);
                        pAnim->InsertAlertPointSound("RELOAD", 0.35f);
                    }
                }



                modelsAnimationNames[i].insert({ "PUT", 8 });
                modelsAnimationNames[i].insert({ "DRAW", 9 });
            }
            else if (PLAYER_MODEL_INDEX::RIGHT_1508 == (PLAYER_MODEL_INDEX)i)
            {
                // 0 : FIRE(2발 발싸), 1 : X, 2 : X, 3 : X, 4 : FIRE(X), 5 : FIRE(1발, X), 6 : RELOAD, 7 : X, 8 : X, 9 : X, 10 : X, 11 : X 
                modelComs[i]->LoadAnimFile(LOADANIMTYPE::LOADANIM_IDLE, "1508_Right");
                modelComs[i]->LoadAnimFile(LOADANIMTYPE::LOADANIM_WALK, "1508_Right");
                modelComs[i]->LoadAnimFile(LOADANIMTYPE::LOADANIM_PUT, "1508_Right");
                modelComs[i]->LoadAnimFile(LOADANIMTYPE::LOADANIM_DRAW, "1508_Right");

                modelComs[i]->SetAnimationName(12, "IDLE");
                modelComs[i]->SetAnimationName(13, "WALK");
                modelComs[i]->SetAnimationName(0, "FIRE");
                modelComs[i]->SetAnimationName(6, "RELOAD");
                modelComs[i]->SetAnimationName(14, "PUT");
                {
                    Animation* pPutAnim = modelComs[3]->GetAnimation(14);
                    pPutAnim->InsertAlertPointSound("PUT", 0.1f);
                }


                modelComs[i]->SetAnimationName(15, "DRAW");
                Animation* pAnim = modelComs[3]->GetAnimation(15);
                pAnim->InsertAlertPoint("DRAW", 1.5f);
                {
                    pAnim->InsertAlertPointSound("DRAW", 0.5f);
                }

                modelsAnimationNames[i].insert({ "IDLE", 12 });
                modelsAnimationNames[i].insert({ "WALK", 13 });
                modelsAnimationNames[i].insert({ "FIRE", 0 });
                modelsAnimationNames[i].insert({ "RELOAD", 6 });
                {
                    Animation* pAnim = modelComs[3]->GetAnimation(6);
                    pAnim->InsertAlertPointSound("RELOAD_START", 0.15f);
                    pAnim->InsertAlertPointSound("RELOAD_DO", 0.5f);
                    pAnim->InsertAlertPointSound("RELOAD_END", 1.3f);
                }


                modelsAnimationNames[i].insert({ "PUT", 14 });
                modelsAnimationNames[i].insert({ "DRAW", 15 });
            }
        }
    }

    return S_OK;
}

HRESULT PlayerBody::SetupPlayerModelFristTransformationMatrices()
{
    for (_uint i = 0; i < numModels; ++i)
    {
        if (nullptr != modelComs[i])
        {
            // 1201_Right
            if (PLAYER_MODEL_INDEX::RIGHT_1201 == (PLAYER_MODEL_INDEX)i)
                modelComs[(_uint)PLAYER_MODEL_INDEX::RIGHT_1201]->SetTransformationMatriciesFirstTime(GetAnimationIndexByAnimationName("RELOAD", (_uint)PLAYER_MODEL_INDEX::RIGHT_1201), 2.f);
            else if (PLAYER_MODEL_INDEX::RIGHT_1004 == (PLAYER_MODEL_INDEX)i)
                modelComs[(_uint)PLAYER_MODEL_INDEX::RIGHT_1004]->SetTransformationMatriciesFirstTime(GetAnimationIndexByAnimationName("RELOAD", (_uint)PLAYER_MODEL_INDEX::RIGHT_1004), 2.f);
            else if (PLAYER_MODEL_INDEX::RIGHT_1503 == (PLAYER_MODEL_INDEX)i)
                modelComs[(_uint)PLAYER_MODEL_INDEX::RIGHT_1503]->SetTransformationMatriciesFirstTime(GetAnimationIndexByAnimationName("RELOAD", (_uint)PLAYER_MODEL_INDEX::RIGHT_1503), 5.f);
            else if (PLAYER_MODEL_INDEX::RIGHT_1508 == (PLAYER_MODEL_INDEX)i)
                modelComs[(_uint)PLAYER_MODEL_INDEX::RIGHT_1508]->SetTransformationMatriciesFirstTime(GetAnimationIndexByAnimationName("RELOAD", (_uint)PLAYER_MODEL_INDEX::RIGHT_1508), 5.f);
        }
    }

    return S_OK;
}

HRESULT PlayerBody::SetupPlayerModelFirstAnimationsState()
{
    // 1201_Right
    {
        _int iIndex = GetAnimationIndexByAnimationName("WALK", (_uint)PLAYER_MODEL_INDEX::RIGHT_1201);
        if (-1 != iIndex)
            modelComs[(_uint)PLAYER_MODEL_INDEX::RIGHT_1201]->SetupAnimation(iIndex, Animation::LOOP);
        else
            return E_FAIL;

        iIndex = GetAnimationIndexByAnimationName("IDLE", (_uint)PLAYER_MODEL_INDEX::RIGHT_1201);
        if (-1 != iIndex)
            modelComs[(_uint)PLAYER_MODEL_INDEX::RIGHT_1201]->SetupAnimation(iIndex, Animation::LOOP);
        else
            return E_FAIL;
    }

    // 1004_Right
    {

        _int iIndex = GetAnimationIndexByAnimationName("WALK", (_uint)PLAYER_MODEL_INDEX::RIGHT_1004);
        if (-1 != iIndex)
            modelComs[(_uint)PLAYER_MODEL_INDEX::RIGHT_1004]->SetupAnimation(iIndex, Animation::LOOP);
        else
            return E_FAIL;

        iIndex = GetAnimationIndexByAnimationName("IDLE", (_uint)PLAYER_MODEL_INDEX::RIGHT_1004);
        if (-1 != iIndex)
            modelComs[(_uint)PLAYER_MODEL_INDEX::RIGHT_1004]->SetupAnimation(iIndex, Animation::LOOP);
        else
            return E_FAIL;

        Animation* pAnim = modelComs[(_uint)PLAYER_MODEL_INDEX::RIGHT_1004]->GetAnimation(GetAnimationIndexByAnimationName("FIRE", (_uint)PLAYER_MODEL_INDEX::RIGHT_1004));
        pAnim->SetFireName("1004");
        pAnim->SetFireInterpolationSP(5.f);
    }

    // 1503_Right
    {

        _int iIndex = GetAnimationIndexByAnimationName("WALK", (_uint)PLAYER_MODEL_INDEX::RIGHT_1503);
        if (-1 != iIndex)
            modelComs[(_uint)PLAYER_MODEL_INDEX::RIGHT_1503]->SetupAnimation(iIndex, Animation::LOOP);
        else
            return E_FAIL;

        iIndex = GetAnimationIndexByAnimationName("IDLE", (_uint)PLAYER_MODEL_INDEX::RIGHT_1503);
        if (-1 != iIndex)
            modelComs[(_uint)PLAYER_MODEL_INDEX::RIGHT_1503]->SetupAnimation(iIndex, Animation::LOOP);
        else
            return E_FAIL;
    }

    // 1508_Right
    {

        _int iIndex = GetAnimationIndexByAnimationName("WALK", (_uint)PLAYER_MODEL_INDEX::RIGHT_1508);
        if (-1 != iIndex)
            modelComs[(_uint)PLAYER_MODEL_INDEX::RIGHT_1508]->SetupAnimation(iIndex, Animation::LOOP);
        else
            return E_FAIL;


        iIndex = GetAnimationIndexByAnimationName("IDLE", (_uint)PLAYER_MODEL_INDEX::RIGHT_1508);
        if (-1 != iIndex)
            modelComs[(_uint)PLAYER_MODEL_INDEX::RIGHT_1508]->SetupAnimation(iIndex, Animation::LOOP);
        else
            return E_FAIL;
    }

    return S_OK;
}

void PlayerBody::SetPlayAnimation(_uint iState)
{
    _int iIndex = -1;
    if (*state & StateObjectContainer::STATE_IDLE)
    {
        iIndex = GetAnimationIndexByAnimationName("IDLE", GetCurrentModelIndex());
        if (-1 != iIndex)
            modelComs[GetCurrentModelIndex()]->SetupAnimation(iIndex, Animation::LOOP);
        else
            SHOW_ERROR_MESSAGE("SetPlayAnimaion Index Error!");
    }
    else if (*state & StateObjectContainer::STATE_WALK)
    {
        iIndex = GetAnimationIndexByAnimationName("WALK", GetCurrentModelIndex());
        if (-1 != iIndex)
            modelComs[GetCurrentModelIndex()]->SetupAnimation(iIndex, Animation::LOOP);
        else
            SHOW_ERROR_MESSAGE("SetPlayAnimaion Index Error!");
    }
    else if (*state & StateObjectContainer::STATE_JUMP)
    {
        iIndex = GetAnimationIndexByAnimationName("JUMP", GetCurrentModelIndex());
        if (-1 != iIndex)
            modelComs[GetCurrentModelIndex()]->SetupAnimation(iIndex, Animation::ONCE);
        else
            SHOW_ERROR_MESSAGE("SetPlayAnimaion Index Error!");
    }
    else if (*state & StateObjectContainer::STATE_FIRE)
    {
        iIndex = GetAnimationIndexByAnimationName("FIRE", GetCurrentModelIndex());
        if (-1 != iIndex)
            modelComs[GetCurrentModelIndex()]->SetupAnimation(iIndex, Animation::ONCE);
        else
            SHOW_ERROR_MESSAGE("SetPlayAnimaion Index Error!");
    }
    else if (*state & StateObjectContainer::STATE_RELOAD)
    {
        iIndex = GetAnimationIndexByAnimationName("RELOAD", GetCurrentModelIndex());
        if (-1 != iIndex)
            modelComs[GetCurrentModelIndex()]->SetupAnimation(iIndex, Animation::ONCE);
        else
            SHOW_ERROR_MESSAGE("SetPlayAnimaion Index Error!");
    }
    else if (*state & StateObjectContainer::STATE_PUT)
    {
        iIndex = GetAnimationIndexByAnimationName("PUT", GetCurrentModelIndex());
        if (-1 != iIndex)
            modelComs[GetCurrentModelIndex()]->SetupAnimation(iIndex, Animation::ONCE);
        else
            SHOW_ERROR_MESSAGE("SetPlayAnimaion Index Error!");
    }
    else if (*state & StateObjectContainer::STATE_DRAW)
    {
        iIndex = GetAnimationIndexByAnimationName("DRAW", GetCurrentModelIndex());
        if (-1 != iIndex)
            modelComs[GetCurrentModelIndex()]->SetupAnimation(iIndex, Animation::ONCE);
        else
            SHOW_ERROR_MESSAGE("SetPlayAnimaion Index Error!");
    }
}

void PlayerBody::ChangeAnimationByAnimIndex(_uint iFrom, _uint iTo, _uint iModelIndex)
{
    // 내가 직접 만든 애니매이션으로 부터 iTo로 변경해야하는 경우
    if (GetAnimIndex("IDLE", iModelIndex) == iFrom)
    {
        if (GetAnimIndex("WALK", iModelIndex) == iTo)
        {
            modelComs[iModelIndex]->ResetAnimation(iTo);
            ChangeAnimationInterpolationByAnimIndex(iFrom, iTo, iModelIndex);
        }
        else if (GetAnimIndex("JUMP", iModelIndex) == iTo)
            modelComs[iModelIndex]->SetInterpolationAnimationIndex(iFrom, iTo);
        else if (GetAnimIndex("FIRE", iModelIndex) == iTo)
            ChangeAnimationImmediatelyByAnimIndex(iTo, iModelIndex);
        else if (GetAnimIndex("PUT", iModelIndex) == iTo)
        {
            modelComs[iModelIndex]->ResetAnimation(iTo);
            ChangeAnimationImmediatelyByAnimIndex(iTo, iModelIndex);
        }
        else if (GetAnimIndex("RELOAD", iModelIndex) == iTo)
        {
            modelComs[iModelIndex]->ResetAnimation(iTo);
            ChangeAnimationImmediatelyByAnimIndex(iTo, iModelIndex);
        }
    }
    else if (GetAnimIndex("WALK", iModelIndex) == iFrom)
    {
        if (GetAnimIndex("IDLE", iModelIndex) == iTo)
        {
            ChangeAnimationInterpolationByAnimIndex(iFrom, iTo, iModelIndex);
        }
        else if (GetAnimIndex("FIRE", iModelIndex) == iTo)
        {
            ChangeAnimationImmediatelyByAnimIndex(iTo, iModelIndex);
        }
        else if (GetAnimIndex("RELOAD", iModelIndex) == iTo)
        {
            modelComs[iModelIndex]->ResetAnimation(iTo);
            ChangeAnimationImmediatelyByAnimIndex(iTo, iModelIndex);
        }
        else if (GetAnimIndex("PUT", iModelIndex) == iTo)
        {
            modelComs[iModelIndex]->ResetAnimation(iTo);
            ChangeAnimationImmediatelyByAnimIndex(iTo, iModelIndex);
        }
    }
    else if (GetAnimIndex("JUMP", iModelIndex) == iFrom)
    {

    }
    else if (GetAnimIndex("FIRE", iModelIndex) == iFrom)
    {
        if (iFrom == iTo)
        {
            if (1 == iModelIndex)
            {
                // m_pModelComs[iModelIndex]->InterpolationAnimationIndex();
                // m_pModelComs[iModelIndex]->SetInterpolationWithSameAnim();
                modelComs[iModelIndex]->ResetCurrentAnimation();

            }
            else
            {
                modelComs[iModelIndex]->ResetCurrentAnimation();
            }
        }
        else
            ChangeAnimationWhenFireEnd(iFrom, iTo, iModelIndex);
    }
    else if (GetAnimIndex("RELOAD", iModelIndex) == iFrom)
    {
        ChangeAnimationImmediatelyByAnimIndex(iTo, iModelIndex);
    }
    else if (GetAnimIndex("PUT", iModelIndex) == iFrom)
    {
        modelComs[iModelIndex]->ResetAnimation(iFrom);

        SetCurrentModelIndex(player->GetNextDrawModelIndex());

        _uint iCurModelIdx = GetCurrentModelIndex();

        _int iNextAnimIndex = GetAnimationIndexByAnimationName("DRAW", iCurModelIdx);
        ChangeAnimationImmediatelyByAnimIndex(iNextAnimIndex, iCurModelIdx);
    }
    else if (GetAnimIndex("DRAW", iModelIndex) == iFrom)
    {
        modelComs[iModelIndex]->ResetAnimation(iFrom);
        ChangeAnimationWhenDrawEnd(iFrom, iTo, iModelIndex);
    }
}

void PlayerBody::AnimationEnd(_uint iCurrentModelIndex)
{
    _int iCurrentEndAnimIndex = GetAnimationIndexByState(*state, iCurrentModelIndex);

    if (GetAnimationIndexByAnimationName("IDLE", iCurrentModelIndex) == iCurrentEndAnimIndex)
    {
        if (isInterpolationing)
        {
            modelComs[iCurrentModelIndex]->ResetAnimationTrackPosition(iCurrentEndAnimIndex);
        }
    }
    else if (GetAnimationIndexByAnimationName("WALK", iCurrentModelIndex) == iCurrentEndAnimIndex)
    {

    }
    else if (GetAnimationIndexByAnimationName("RELOAD", iCurrentModelIndex) == iCurrentEndAnimIndex)
    {
        player->SetCurrentEndAnimationName("RELOAD");
        currentEndAnimName = "RELOAD";
    }
    else if (GetAnimationIndexByAnimationName("FIRE", iCurrentModelIndex) == iCurrentEndAnimIndex)
    {
        //// 끝난 애니매이션이 FIRE인데 보간중이 아니였다면 -> FIRE를 그대로 재생해서 끝난 상태이다.
        //if (false == m_bIsInterpolationing)
        //{
        //    // FIRE 애니매이션은 ONCE이기 때문에 여기서 Reset해준다.
        //    m_pModelComs[iCurrentModelIndex]->ResetCurrentAnimation();

        //    // 다음틱에 플레이어가 FIRE애니매이션이 끝났다고 인지할 수 있도록 값을 설정한다. -> 플레이어 UpdateEndAnimation에서 확인후, 상태를 변경한다.
        //    m_pPlayer->SetCurrentEndAnimationName("FIRE");

        //    // 현재 끝난 애니매이션의 이름을 설정한다.
        //    m_strCurrentEndAnimName = "FIRE";
        //}

        modelComs[iCurrentModelIndex]->ResetCurrentAnimation();
        player->SetCurrentEndAnimationName("FIRE");
        currentEndAnimName = "FIRE";


        if (1 == GetCurrentModelIndex())
        {
            // m_pModelComs[(_uint)PLAYER_MODEL_INDEX::RIGHT_1004]->SetTransformationMatriciesFirstTime(GetAnimationIndexByAnimationName("FIRE", (_uint)PLAYER_MODEL_INDEX::RIGHT_1004), 10.f);
        }


    }
    else if (GetAnimationIndexByAnimationName("PUT", iCurrentModelIndex) == iCurrentEndAnimIndex)
    {
        modelComs[iCurrentModelIndex]->ResetCurrentAnimation();
        player->SetCurrentEndAnimationName("PUT");
        currentEndAnimName = "PUT";
    }
    else if (GetAnimationIndexByAnimationName("DRAW", iCurrentModelIndex) == iCurrentEndAnimIndex)
    {
        modelComs[iCurrentModelIndex]->ResetCurrentAnimation();
        player->SetCurrentEndAnimationName("DRAW");
        currentEndAnimName = "DRAW";
    }
}

void PlayerBody::ChangeAnimationInterpolationByAnimIndex(_uint iFrom, _uint iTo, _uint iCurrentModelIndex)
{
    modelComs[iCurrentModelIndex]->SetInterpolationAnimationIndex(iFrom, iTo);
    isInterpolationing = true;
}


void PlayerBody::ChangeAnimationWhenFireEnd(_uint iFrom, _uint iTo, _uint iModelIndex)
{
    if (GetAnimIndex("IDLE", iModelIndex) == iTo)
    {
        ChangeAnimationImmediatelyByAnimIndex(iTo, iModelIndex);
        modelComs[iModelIndex]->ResetInterpolation();
        modelComs[iModelIndex]->ResetAnimation(iTo);

    }
    else if (GetAnimIndex("WALK", iModelIndex) == iTo)
    {
        ChangeAnimationImmediatelyByAnimIndex(iTo, iModelIndex);
        modelComs[iModelIndex]->ResetInterpolation();
        modelComs[iModelIndex]->ResetAnimation(iTo);

    }
}

void PlayerBody::ChangeAnimationWhenPutEnd(_uint iFrom, _uint iTo, _uint iModelIndex)
{
    // 아래 경우 하나밖에 없다.
    if (GetAnimIndex("DRAW", iModelIndex) == iTo)
    {
        ChangeAnimationImmediatelyByAnimIndex(iTo, iModelIndex);
    }
}

void PlayerBody::ChangeAnimationWhenDrawEnd(_uint iFrom, _uint iTo, _uint iModelIndex)
{
    if (GetAnimIndex("IDLE", iModelIndex) == iTo)
    {
        ChangeAnimationImmediatelyByAnimIndex(iTo, iModelIndex);
    }
    else if (GetAnimIndex("WALK", iModelIndex) == iTo)
    {
        ChangeAnimationImmediatelyByAnimIndex(iTo, iModelIndex);
    }
}

_uint PlayerBody::GetAnimIndex(string strAnimName, _uint iModelIndex)
{
    if ((_uint)PLAYER_MODEL_INDEX::RIGHT_1201 == iModelIndex)
    {
        if (false == strcmp("IDLE", strAnimName.c_str()))
            return (_uint)PLAYER_MODEL_ANIM_INDEX_1201::IDLE;
        if (false == strcmp("WALK", strAnimName.c_str()))
            return (_uint)PLAYER_MODEL_ANIM_INDEX_1201::WALK;
        if (false == strcmp("JUMP", strAnimName.c_str()))
            return (_uint)PLAYER_MODEL_ANIM_INDEX_1201::JUMP;
        if (false == strcmp("FIRE", strAnimName.c_str()))
            return (_uint)PLAYER_MODEL_ANIM_INDEX_1201::FIRE;
        if (false == strcmp("RELOAD", strAnimName.c_str()))
            return (_uint)PLAYER_MODEL_ANIM_INDEX_1201::RELOAD;
        if (false == strcmp("PUT", strAnimName.c_str()))
            return (_uint)PLAYER_MODEL_ANIM_INDEX_1201::PUT;
        if (false == strcmp("DRAW", strAnimName.c_str()))
            return (_uint)PLAYER_MODEL_ANIM_INDEX_1201::DRAW;

    }
    else if ((_uint)PLAYER_MODEL_INDEX::RIGHT_1004 == iModelIndex)
    {
        if (false == strcmp("IDLE", strAnimName.c_str()))
            return (_uint)PLAYER_MODEL_ANIM_INDEX_1004::IDLE;
        if (false == strcmp("WALK", strAnimName.c_str()))
            return (_uint)PLAYER_MODEL_ANIM_INDEX_1004::WALK;
        if (false == strcmp("JUMP", strAnimName.c_str()))
            return (_uint)PLAYER_MODEL_ANIM_INDEX_1004::JUMP;
        if (false == strcmp("FIRE", strAnimName.c_str()))
            return (_uint)PLAYER_MODEL_ANIM_INDEX_1004::FIRE;
        if (false == strcmp("RELOAD", strAnimName.c_str()))
            return (_uint)PLAYER_MODEL_ANIM_INDEX_1004::RELOAD;
        if (false == strcmp("PUT", strAnimName.c_str()))
            return (_uint)PLAYER_MODEL_ANIM_INDEX_1004::PUT;
        if (false == strcmp("DRAW", strAnimName.c_str()))
            return (_uint)PLAYER_MODEL_ANIM_INDEX_1004::DRAW;
    }
    else if ((_uint)PLAYER_MODEL_INDEX::RIGHT_1503 == iModelIndex)
    {
        if (false == strcmp("IDLE", strAnimName.c_str()))
            return (_uint)PLAYER_MODEL_ANIM_INDEX_1503::IDLE;
        if (false == strcmp("WALK", strAnimName.c_str()))
            return (_uint)PLAYER_MODEL_ANIM_INDEX_1503::WALK;
        if (false == strcmp("JUMP", strAnimName.c_str()))
            return (_uint)PLAYER_MODEL_ANIM_INDEX_1503::JUMP;
        if (false == strcmp("FIRE", strAnimName.c_str()))
            return (_uint)PLAYER_MODEL_ANIM_INDEX_1503::FIRE;
        if (false == strcmp("RELOAD", strAnimName.c_str()))
            return (_uint)PLAYER_MODEL_ANIM_INDEX_1503::RELOAD;
        if (false == strcmp("PUT", strAnimName.c_str()))
            return (_uint)PLAYER_MODEL_ANIM_INDEX_1503::PUT;
        if (false == strcmp("DRAW", strAnimName.c_str()))
            return (_uint)PLAYER_MODEL_ANIM_INDEX_1503::DRAW;
    }
    else if ((_uint)PLAYER_MODEL_INDEX::RIGHT_1508 == iModelIndex)
    {
        if (false == strcmp("IDLE", strAnimName.c_str()))
            return (_uint)PLAYER_MODEL_ANIM_INDEX_1508::IDLE;
        if (false == strcmp("WALK", strAnimName.c_str()))
            return (_uint)PLAYER_MODEL_ANIM_INDEX_1508::WALK;
        if (false == strcmp("JUMP", strAnimName.c_str()))
            return (_uint)PLAYER_MODEL_ANIM_INDEX_1508::JUMP;
        if (false == strcmp("FIRE", strAnimName.c_str()))
            return (_uint)PLAYER_MODEL_ANIM_INDEX_1508::FIRE;
        if (false == strcmp("RELOAD", strAnimName.c_str()))
            return (_uint)PLAYER_MODEL_ANIM_INDEX_1508::RELOAD;
        if (false == strcmp("PUT", strAnimName.c_str()))
            return (_uint)PLAYER_MODEL_ANIM_INDEX_1508::PUT;
        if (false == strcmp("DRAW", strAnimName.c_str()))
            return (_uint)PLAYER_MODEL_ANIM_INDEX_1508::DRAW;
    }

    SHOW_ERROR_MESSAGE("GetAnimIndex Error!");
    return 999;
}

const _float4x4* PlayerBody::GetModelSocketMatrix(string strSocketBoneName, _uint iModelIndex)
{
    if (nullptr != modelComs[iModelIndex])
        return modelComs[iModelIndex]->GetBoneCombinedMatrix(strSocketBoneName.c_str());
    return nullptr;
}

_bool PlayerBody::CanChangeAnimation()
{
    if (prevTickState == *state)
    {
        if (player->GetResetState() & Player::FIRE)
        {
            player->SetResetState(0);
            return true;
        }

        return false;
    }

    // 이전에 끝난 애니매이션의 이름이 FIRE인경우 변경할 수 있도록 한다.
    if (false == strcmp("FIRE", currentEndAnimName.c_str()))
    {
        ResetCurrentEndAnimName();
        return true;
    }
    else if (false == strcmp("PUT", currentEndAnimName.c_str()))
    {
        // ResetCurrentEndAnimName();
        return true;
    }
    else if (false == strcmp("DRAW", currentEndAnimName.c_str()))
    {
        ResetCurrentEndAnimName();
        return true;
    }
    else if (false == strcmp("RELOAD", currentEndAnimName.c_str()))
    {
        ResetCurrentEndAnimName();
        return true;
    }

    _int    iCurModelIdx = (_int)GetCurrentModelIndex();
    _int    iNextAnimIndex = (_int)GetAnimationIndexByState(*state, iCurModelIdx);
    _int    iCurPlayingAnimIndex = modelComs[GetCurrentModelIndex()]->GetCurrentAnimationIndex();
    _bool   bIsPlaying = modelComs[GetCurrentModelIndex()]->IsAnimationPlaying();

    // 변경할 애니매이션이 IDLE인경우
    if (GetAnimIndex("IDLE", iCurModelIdx) == iNextAnimIndex)
    {
        if (GetAnimIndex("WALK", iCurModelIdx) == iCurPlayingAnimIndex)
        {
            interpolationIndex = iNextAnimIndex;
            curAnimIndex = iNextAnimIndex;
            return true;
        }
        // FIRE가 재생중인 경우 변경하지 못하도록 한다.
        else if (GetAnimIndex("FIRE", iCurModelIdx) == iCurPlayingAnimIndex)
            return false;
        // PUT이 재생중인 경우 변경하지 못하도록 한다.
        else if (GetAnimIndex("PUT", iCurModelIdx) == iCurPlayingAnimIndex)
            return false;
        // DRAW가 재생중인 경우 변경하지 못하도록 한다.
        else if (GetAnimIndex("DRAW", iCurModelIdx) == iCurPlayingAnimIndex)
            return false;

        interpolationIndex = -1;
        return false;
    }
    // 변경할 애니매이션이 WALK인경우
    else if (GetAnimIndex("WALK", iCurModelIdx) == iNextAnimIndex)
    {
        if (GetAnimIndex("IDLE", iCurModelIdx) == iCurPlayingAnimIndex)
        {
            interpolationIndex = iNextAnimIndex;
            curAnimIndex = iNextAnimIndex;
            return true;
        }
        // FIRE가 재생중인 경우 변경하지 못하도록 한다.
        if (GetAnimIndex("FIRE", iCurModelIdx) == iCurPlayingAnimIndex)
        {
            return false;
        }
        // PUT이 재생중인 경우 변경하지 못하도록 한다.
        else if (GetAnimIndex("PUT", iCurModelIdx) == iCurPlayingAnimIndex)
        {
            return false;
        }
        // DRAW가 재생중인 경우 변경하지 못하도록 한다.
        if (GetAnimIndex("DRAW", iCurModelIdx) == iCurPlayingAnimIndex)
        {
            return false;
        }

        interpolationIndex = -1;
        return false;
    }
    // 변경할 애니매이션이 FIRE인경우
    else if (GetAnimIndex("FIRE", iCurModelIdx) == iNextAnimIndex)
    {
        // IDLE -> WALK || WALK -> IDLE로 보간중일 때 호출되는 경우
        if (-1 != interpolationIndex)
        {
            // IDLE이 재생중인 경우 변경할 수 있도록 한다.
            if (GetAnimIndex("IDLE", iCurModelIdx) == iCurPlayingAnimIndex)
            {
                curAnimIndex = iNextAnimIndex;
                return true;
            }
            // WALK가 재생중인경우 변경할 수 있도록 한다.
            else if (GetAnimIndex("WALK", iCurModelIdx) == iCurPlayingAnimIndex)
            {
                curAnimIndex = iNextAnimIndex;
                return true;
            }
            interpolationIndex = -1;
        }
        else
        {
            // IDLE이 재생중인 경우 변경할 수 있도록 한다.
            if (GetAnimIndex("IDLE", iCurModelIdx) == iCurPlayingAnimIndex)
            {
                curAnimIndex = iNextAnimIndex;
                return true;
            }
            // WALK가 재생중인경우 변경할 수 있도록 한다.
            else if (GetAnimIndex("WALK", iCurModelIdx) == iCurPlayingAnimIndex)
            {
                curAnimIndex = iNextAnimIndex;
                return true;
            }
            // 현재 재생중인 애니매이션이 DRAW인경우 변경할 수 없도록 한다.
            else if (GetAnimIndex("DRAW", iCurModelIdx) == iCurPlayingAnimIndex)
            {
                return false;
            }
            // 현재 재생중인 애니매이션이 PUT인경우 변경할 수 없도록 한다.
            else if (GetAnimIndex("PUT", iCurModelIdx) == iCurPlayingAnimIndex)
            {
                return false;
            }
            interpolationIndex = -1;
        }
        
        return false;
    }
    // 변경할 애니매이션이 RELOAD인경우
    else if (GetAnimIndex("RELOAD", iCurModelIdx) == iNextAnimIndex)
    {
        if (GetAnimIndex("RELOAD", iCurModelIdx) == iCurPlayingAnimIndex)
                return false;
        if (GetAnimIndex("FIRE", iCurModelIdx) == iCurPlayingAnimIndex)
            return false;
        else if (GetAnimIndex("DRAW", iCurModelIdx) == iCurPlayingAnimIndex)
            return false;
        else if (GetAnimIndex("PUT", iCurModelIdx) == iCurPlayingAnimIndex)
            return false;

        interpolationIndex = -1;
        curAnimIndex = iNextAnimIndex;
        return true;
    }
    else if (GetAnimIndex("PUT", iCurModelIdx) == iNextAnimIndex)
    {
        curAnimIndex = iNextAnimIndex;
        return true;
    }
    else if (GetAnimIndex("DRAW", iCurModelIdx) == iNextAnimIndex)
    {
        if (false == strcmp("PUT", currentEndAnimName.c_str()))
        {
            ResetCurrentEndAnimName();
            return true;
        }
    }
        
    return false;
}

void PlayerBody::FindAlertPoint(_uint iCurState, _uint iState, string strCompAnimName, string AlertPointName)
{
    if (iCurState & iState)
    {
        _int iCurAttackAnimIndex = GetAnimationIndexByState(iState);
        if (false == strcmp(strCompAnimName.c_str(), GetAnimationNameByAnimationIndex(iCurAttackAnimIndex).c_str()))
        {
            string strCurrentAlertName = modelComs[GetCurrentModelIndex()]->GetAnimation(iCurAttackAnimIndex)->GetAlertPointName();
            if (false == strcmp(AlertPointName.c_str(), strCurrentAlertName.c_str()))
                player->SetCurrentAlertAnimationName(AlertPointName);
        }
    }
}

void PlayerBody::CheckAlertPointSoundName()
{
    string strCurName = modelComs[GetCurrentModelIndex()]->GetAlertPointSoundName();

    if (prevAlertName == strCurName)
    {
        _uint iTmp = GetCurrentModelIndex();
        return;
    }

    _int iCurAttackAnimIndex = GetAnimationIndexByState(*state);
    string str = GetAnimationNameByAnimationIndex(iCurAttackAnimIndex, GetCurrentModelIndex());

    _uint iCur = GetCurrentModelIndex();



    if (iCur == 0)
    {
        if (str == "RELOAD")
        {
            if (strCurName == "RELOAD_START")
            {
                gameInstance->PlaySoundEffect(TEXT("1205_ReloadStart.ogg"), 1.f);
            }

            else if (strCurName == "RELOAD_END")
            {
                gameInstance->PlaySoundEffect(TEXT("1205_ReloadEnd.ogg"), 1.f);
            }

            else if (strCurName == "RELOAD_FINAL")
            {
                gameInstance->PlaySoundEffect(TEXT("1205_ReloadFinal.ogg"), 1.f);
            }
        }
        else if (str == "PUT")
        {
            if (strCurName == "PUT")
                gameInstance->PlaySoundEffect(TEXT("GunPut.mp3"), 1.f);

        }
        else if (str == "DRAW")
        {
            if (strCurName == "PUT")
                gameInstance->PlaySoundEffect(TEXT("GunDraw.mp3"), 1.f);
        }
    }
    else if (iCur == 1)
    {

        if (strCurName == "RELOAD")
        {
            gameInstance->PlaySoundEffect(TEXT("1004_Reload.ogg"), 1.f);
        }
        else if (strCurName == "PUT")
        {
            gameInstance->PlaySoundEffect(TEXT("GunPut.mp3"), 1.f);

        }
        else if (strCurName == "DRAW")
        {
            gameInstance->PlaySoundEffect(TEXT("GunDraw.mp3"), 1.f);

        }
    }
    else if (iCur == 2)
    {
        if (strCurName == "RELOAD")
        {
            gameInstance->PlaySoundEffect(TEXT("1503_Reload.ogg"), 1.f);
        }
        else if (strCurName == "PUT")
        {
            gameInstance->PlaySoundEffect(TEXT("ArrpwPut.mp3"), 1.f);

        }
        else if (strCurName == "DRAW")
        {
            gameInstance->PlaySoundEffect(TEXT("ArrowDraw.mp3"), 1.f);

        }
    }
    else if (iCur == 3)
    {
        if (strCurName == "RELOAD_START")
            gameInstance->PlaySoundEffect(TEXT("1508_ReloadStart.ogg"), 1.f);
        else if (strCurName == "RELOAD_DO")
            gameInstance->PlaySoundEffect(TEXT("1508_ReloadDo.ogg"), 3.f);
        else if (strCurName == "RELOAD_END")
        {
            // m_pGameInst->PlaySoundEffect(TEXT("1508_ReloadEnd.ogg"), 3.f);
            gameInstance->PlaySoundEffect(TEXT("1508_ReloadFinal2.mp3"), 1.f);
        }
        else if (strCurName == "PUT")
        {
            gameInstance->PlaySoundEffect(TEXT("ArrpwPut.mp3"), 1.f);

        }
        else if (strCurName == "DRAW")
        {
            gameInstance->PlaySoundEffect(TEXT("ArrowDraw.mp3"), 1.f);

        }
    }

    prevAlertName = strCurName;
}

HRESULT PlayerBody::ReadyComponents()
{
    modelComs.assign(numModels, nullptr);
    modelsAnimationNames.resize(numModels);

    // Com_Shader
    {
        if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Shader_VtxAnimMesh"), TEXT("Com_Shader"), reinterpret_cast<Component**>(&shaderCom))))
            return E_FAIL;
    }

    // Com_Model
    {
        if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Model_Player_1201"), TEXT("Com_Model_1201"), reinterpret_cast<Component**>(&modelComs[(_uint)PLAYER_MODEL_INDEX::RIGHT_1201]))))
            return E_FAIL;

        if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Model_Player_1004"), TEXT("Com_Model_1004"), reinterpret_cast<Component**>(&modelComs[(_uint)PLAYER_MODEL_INDEX::RIGHT_1004]))))
            return E_FAIL;

        if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Model_Player_1503"), TEXT("Com_Model_1503"), reinterpret_cast<Component**>(&modelComs[(_uint)PLAYER_MODEL_INDEX::RIGHT_1503]))))
            return E_FAIL;

        if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Model_Player_1508"), TEXT("Com_Model_1508"), reinterpret_cast<Component**>(&modelComs[(_uint)PLAYER_MODEL_INDEX::RIGHT_1508]))))
            return E_FAIL;
    }
    
    return S_OK;
}

HRESULT PlayerBody::BindShaderResources()
{
    if (FAILED(shaderCom->BindMatrix("g_WorldMatrix", &worldMatrix))) 
        return E_FAIL;

    _float4x4 viewMatrix = gameInstance->GetTransformMatrixFloat4x4(CameraMatrices::DTS::D3DTS_VIEW);
    _float4x4 projMatrix = gameInstance->GetTransformMatrixFloat4x4(CameraMatrices::DTS::D3DTS_PROJ);

    if (FAILED(shaderCom->BindMatrix("g_ViewMatrix", &viewMatrix))) 
        return E_FAIL;

    if (FAILED(shaderCom->BindMatrix("g_ProjMatrix", &projMatrix))) 
        return E_FAIL;

    return S_OK;
}

PlayerBody* PlayerBody::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
    PlayerBody* pInstance = new PlayerBody(pDevice, pContext);

    if (FAILED(pInstance->InitializePrototype()))
    {
        SHOW_ERROR_MESSAGE("Failed to Created : CPlayerBody");
        SafeRelease(pInstance);
    }

    return pInstance;
}

GameObject* PlayerBody::Clone(void* pArg)
{
    PlayerBody* pInstance = new PlayerBody(*this);

    if (FAILED(pInstance->Initialize(pArg)))
    {
        SHOW_ERROR_MESSAGE("Failed to Cloned : CPlayerBody");
        SafeRelease(pInstance);
    }

    return pInstance;
}

void PlayerBody::Free()
{
    __super::Free();

    SafeRelease(shaderCom);

    for (auto& pModel : modelComs)
        if (nullptr != pModel)
            SafeRelease(pModel);

    modelComs.clear();
}