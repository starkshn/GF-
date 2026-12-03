#include "pch.h"
#include "StateObjectBody.h"
#include "GameInstance.h"
#include "Model.h"
#include "StateObjectContainer.h"

StateObjectBody::StateObjectBody(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    PartObject(pDevice, pContext)
{
}

StateObjectBody::StateObjectBody(const StateObjectBody& Prototype)
    :
    PartObject(Prototype)
{
}

HRESULT StateObjectBody::InitializePrototype()
{
    return S_OK;
}

HRESULT StateObjectBody::Initialize(void* pArg)
{
    STATE_OBJECT_BODY_DESC* pDesc = static_cast<STATE_OBJECT_BODY_DESC*>(pArg);

    if (nullptr != pDesc)
    {
        state = pDesc->pState;
        prevState = pDesc->pPrevState;
        numModels = pDesc->iNumModels;
        owner = pDesc->pOwner;
        numModels = pDesc->iNumModels;

        SafeAddRef(owner);
    }

    if (FAILED(__super::Initialize(pDesc)))
        return E_FAIL;

    return S_OK;
}

void StateObjectBody::PriorityUpdate(_float fTimeDelta)
{

}

void StateObjectBody::Update(_float fTimeDelta)
{

}

void StateObjectBody::LateUpdate(_float fTimeDelta)
{

}

HRESULT StateObjectBody::Render()
{
    return S_OK;
}

Model* StateObjectBody::GetModelByName(string strName)
{
    auto iter = find_if(modelComs.begin(), modelComs.end(), [&strName](Model* pModel) 
        {
            if (false == strcmp(pModel->GetModelName().c_str(), strName.c_str()))
                return true;
            return false;
        }
    );

    if (iter != modelComs.end())
        return *iter;
    return nullptr;
}

_int StateObjectBody::GetAnimationIndexByState(_uint iState, _uint iModelIndex)
{
    if (iModelIndex >= numModels)
        return -1;
    
    string strCurrentAnimationName = GetAnimationNameByState(iState);
    if (false == strcmp(strCurrentAnimationName.c_str(), "NONE"))
    {
        SHOW_ERROR_MESSAGE("GetModelAnimationIndexByState Error, 잘못된 iState 값");
        return -1;
    }
    else 
        return GetAnimationIndexByAnimationName(strCurrentAnimationName, iModelIndex);
}

string StateObjectBody::GetAnimationNameByAnimationName(string strAnimKeyName, _uint iModelIndex)
{
    auto iter = modelsAnimationNames[iModelIndex].find(strAnimKeyName);
    if (iter != modelsAnimationNames[iModelIndex].end())
        return (*iter).first;
    return "";
}

_int StateObjectBody::GetAnimationIndexByAnimationName(string strAnimName, _uint iModelIndex)
{
    if (iModelIndex >= numModels)
        return -1;
        
    auto iter = modelsAnimationNames[iModelIndex].find(strAnimName);
    if (iter == modelsAnimationNames[iModelIndex].end())
        return -1;
    return (*iter).second;
}

string StateObjectBody::GetAnimationNameByState(_uint iState)
{
    if (StateObjectContainer::STATE_IDLE & iState) 
        return "IDLE";
    else if (StateObjectContainer::STATE_WALK & iState) 
        return "WALK";
    else if (StateObjectContainer::STATE_JUMP & iState)
        return "JUMP";
    else if (StateObjectContainer::STATE_FIRE & iState)
        return "FIRE";
    else if (StateObjectContainer::STATE_RELOAD & iState)
        return "RELOAD";
    else if (StateObjectContainer::STATE_PUT & iState)
        return "PUT";
    else if (StateObjectContainer::STATE_DRAW & iState)
        return "DRAW";
    

    return "NONE";
}

string StateObjectBody::GetAnimationNameByAnimationIndex(_int iAnimationIndex, _uint iModelIndex)
{
    if (iModelIndex >= numModels)
        return "NONE";

    auto iter = find_if(modelsAnimationNames[iModelIndex].begin(), modelsAnimationNames[iModelIndex].end(), [&](const pair<string, _int>& pair) 
        {
            if (pair.second == iAnimationIndex)
                return true;
            return false;
        });

    if (iter != modelsAnimationNames[iModelIndex].end())
        return iter->first;
    return "NONE";
}


HRESULT StateObjectBody::ReadyComponents()
{
    return S_OK;
}

HRESULT StateObjectBody::BindShaderResources()
{
    return S_OK;
}

void StateObjectBody::Free()
{
    __super::Free();

    if (nullptr != owner)
        SafeRelease(owner);
}
