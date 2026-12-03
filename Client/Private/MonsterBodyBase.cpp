#include "pch.h"
#include "MonsterBodyBase.h"
#include "MonsterBase.h"


MonsterBodyBase::MonsterBodyBase(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    StateObjectBody(pDevice, pContext)
{

}

MonsterBodyBase::MonsterBodyBase(const MonsterBodyBase& Prototype)
    :
    StateObjectBody(Prototype)
{

}

HRESULT MonsterBodyBase::InitializePrototype()
{
    return S_OK;
}
HRESULT MonsterBodyBase::Initialize(void* pArg)
{
    if (nullptr != pArg)
    {
        STATE_OBJECT_BODY_DESC*  pDesc = static_cast<STATE_OBJECT_BODY_DESC*>(pArg);
        ownerMonster = static_cast<MonsterBase*>(pDesc->pOwner);
        if (nullptr == ownerMonster)
            return E_FAIL;
    }

    if (FAILED(__super::Initialize(pArg)))
        return E_FAIL;

    return S_OK;
}

void MonsterBodyBase::PriorityUpdate(_float fTimeDelta)
{

}

void MonsterBodyBase::Update(_float fTimeDelta)
{

}

void MonsterBodyBase::LateUpdate(_float fTimeDelta)
{

}

HRESULT MonsterBodyBase::Render()
{
    return S_OK;
}

void MonsterBodyBase::SetPlayAnimation(_uint iState)
{
    _int iCurAnimIndex = 0;

    if (*state & MonsterBase::MONSTER_STATE::MS_IDLE)
    {
        iCurAnimIndex = GetAnimationIndexByAnimationName("IDLE", GetCurrentModelIndex());
        if (-1 != iCurAnimIndex)
            modelComs[GetCurrentModelIndex()]->SetupAnimation(iCurAnimIndex, Animation::LOOP);
        else
            SHOW_ERROR_MESSAGE("SetPlayAnimaion Index Error!");
    }
    else if (*state & MonsterBase::MONSTER_STATE::MS_CHASE)
    {
        iCurAnimIndex = GetAnimationIndexByAnimationName("CHASE", GetCurrentModelIndex());
        if (-1 != iCurAnimIndex)
            modelComs[GetCurrentModelIndex()]->SetupAnimation(iCurAnimIndex, Animation::LOOP);
        else
            SHOW_ERROR_MESSAGE("SetPlayAnimaion Index Error!");
    }
    else if (*state & MonsterBase::MONSTER_STATE::MS_DEACTIVE)
    {
        iCurAnimIndex = GetAnimationIndexByAnimationName("SPAWN", GetCurrentModelIndex());
        if (-1 != iCurAnimIndex)
            modelComs[GetCurrentModelIndex()]->SetupAnimation(iCurAnimIndex, Animation::ONCE);
        else
            SHOW_ERROR_MESSAGE("SetPlayAnimaion Index Error!");
    }
    else if (*state & MonsterBase::MONSTER_STATE::MS_ATTACK)
    {
        // TODO 
        // 특정 조건에 따라서 ATTACK01, ATTACK02중 선택해야한다.


        iCurAnimIndex = GetAnimationIndexByAnimationName("ATTACK01", GetCurrentModelIndex());
        if (-1 != iCurAnimIndex)
            modelComs[GetCurrentModelIndex()]->SetupAnimation(iCurAnimIndex, Animation::ONCE);
        else
            SHOW_ERROR_MESSAGE("SetPlayAnimaion Index Error!");
    }
    else if (*state & MonsterBase::MONSTER_STATE::MS_GETHIT)
    {
        iCurAnimIndex = GetAnimationIndexByAnimationName("GETHIT", GetCurrentModelIndex());
        if (-1 != iCurAnimIndex)
            modelComs[GetCurrentModelIndex()]->SetupAnimation(iCurAnimIndex, Animation::ONCE);
        else
            SHOW_ERROR_MESSAGE("SetPlayAnimaion Index Error!");
    }
    else if (*state & MonsterBase::MONSTER_STATE::MS_ROLL_RIGHT)
    {
        // TODO
        // 특정 조건에 따라서 ROLLRIGHT, ROOLLEFT중 선택해야한다.

        iCurAnimIndex = GetAnimationIndexByAnimationName("ROLLRIGHT", GetCurrentModelIndex());
        if (-1 != iCurAnimIndex)
            modelComs[GetCurrentModelIndex()]->SetupAnimation(iCurAnimIndex, Animation::ONCE);
        else
            SHOW_ERROR_MESSAGE("SetPlayAnimaion Index Error!");
    }
    else if (*state & MonsterBase::MONSTER_STATE::MS_ROLL_LEFT)
    {
        // TODO
        // 특정 조건에 따라서 ROLLRIGHT, ROOLLEFT중 선택해야한다.

        iCurAnimIndex = GetAnimationIndexByAnimationName("ROLLLEFT", GetCurrentModelIndex());
        if (-1 != iCurAnimIndex)
            modelComs[GetCurrentModelIndex()]->SetupAnimation(iCurAnimIndex, Animation::ONCE);
        else
            SHOW_ERROR_MESSAGE("SetPlayAnimaion Index Error!");
    }
}

void MonsterBodyBase::ChangeAnimation(_uint iState, _uint iCurrentModelIndex)
{
    // 현재 애니매이션 재생중이라면
    if (modelComs[iCurrentModelIndex]->IsAnimationPlaying())
        ChangeAnimationWhenPlaying(iState, iCurrentModelIndex);
}

void MonsterBodyBase::ChangeAnimation(_uint iFrom, _uint iTo, _uint iCurrentModelIndex)
{
    modelComs[iCurrentModelIndex]->SetInterpolationAnimationIndex(iFrom, iTo);
    isInterpolationing = true;
}

void MonsterBodyBase::ChangeAnimationByAnimIndex(_uint iFrom, _uint iTo, _uint iCurrentModelIndex)
{
    modelComs[iCurrentModelIndex]->SetInterpolationAnimationIndex(iFrom, iTo);
    isInterpolationing = true;
}


void MonsterBodyBase::ChangeAnimationWhenEnd(_uint iCurrentModelIndex)
{
    // TODO
}

void MonsterBodyBase::ChangeAnimationWhenPlaying(_uint iState, _uint iCurrentModelIndex)
{
    ChangeAnimationInterpolation();
}

void MonsterBodyBase::ChangeAnimationImmediately(_uint iState, _uint iCurrentModelIndex)
{
    // TODO
}

void MonsterBodyBase::ChangeAnimationInterpolation(_uint iCurrentModelIndex)
{
    _int iFrom = GetAnimationIndexByState(prevTickState, iCurrentModelIndex);
    _int iTo = GetAnimationIndexByState(*state, iCurrentModelIndex);
    modelComs[iCurrentModelIndex]->SetInterpolationAnimationIndex(iFrom, iTo);
    isInterpolationing = true;
}

string MonsterBodyBase::GetAnimationNameByState(_uint iState)
{
    if (MonsterBase::MONSTER_STATE::MS_IDLE & iState)
        return "IDLE";
    else if (MonsterBase::MONSTER_STATE::MS_CHASE & iState)
        return "CHASE";
    else if (MonsterBase::MONSTER_STATE::MS_ATTACK & iState)
        return "ATTACK01";
    else if (MonsterBase::MONSTER_STATE::MS_DEACTIVE & iState)
        return "SPAWN";
    else if (MonsterBase::MONSTER_STATE::MS_GETHIT & iState)
        return "GETHIT";
    else if (MonsterBase::MONSTER_STATE::MS_ROLL_LEFT & iState)
        return "ROLLLEFT";
    else if (MonsterBase::MONSTER_STATE::MS_ROLL_RIGHT & iState)
        return "ROLLRIGHT";
    else if (MonsterBase::MONSTER_STATE::MS_DEACTIVE & iState)
        return "DEACTIVE";
    else if (MonsterBase::MONSTER_STATE::MS_ACTIVE & iState)
        return "ACTIVE";

    return "NONE";
}

void MonsterBodyBase::FindAlertPoint(_uint iMonsterState, _uint iState, string strCompAnimName, string AlertPointName)
{
    if (iMonsterState & iState)
    {
        _int iCurAttackAnimIndex = GetAnimationIndexByState(iState);
        if (false == strcmp(strCompAnimName.c_str(), GetAnimationNameByAnimationIndex(iCurAttackAnimIndex).c_str()))
        {
            string strCurrentAlertName = modelComs[GetCurrentModelIndex()]->GetAnimation(iCurAttackAnimIndex)->GetAlertPointName();
            if (false == strcmp(AlertPointName.c_str(), strCurrentAlertName.c_str()))
            {
                if (0 == alertCnt[iCurAttackAnimIndex])
                {
                    alertCnt[iCurAttackAnimIndex]++;
                    ownerMonster->SetAlertPointName(AlertPointName);
                }
            }
        }
    }
}


HRESULT MonsterBodyBase::ReadyComponents()
{
    return S_OK;
}

HRESULT MonsterBodyBase::BindShaderResources()
{
    return S_OK;
}

void MonsterBodyBase::Free()
{
    __super::Free();
}

