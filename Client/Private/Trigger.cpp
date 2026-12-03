#include "pch.h"
#include "Trigger.h"
#include "GameInstance.h"

Trigger::Trigger(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    GameObject(pDevice, pContext)
{

}

Trigger::Trigger(const Trigger& Prototype)
    :
    GameObject(Prototype)
{
}

HRESULT Trigger::InitializePrototype()
{
    return S_OK;
}

HRESULT Trigger::Initialize(void* pArg)
{
    if (nullptr != pArg)
    {
        TRIGGER_DESC* pDesc = static_cast<TRIGGER_DESC*>(pArg);
        triggerType = pDesc->eTriggerType;

        Collider* pTargetCol = static_cast<Collider*>(gameInstance->GetComponent(pDesc->iLevelIndex, TEXT("A"), TEXT("Com_Collider")));
        if (nullptr != pTargetCol)
            SetTargetCollider(pTargetCol);
        else
            return E_FAIL;
    }

    if (FAILED(__super::Initialize(pArg)))
        return E_FAIL;

    return S_OK;
}

HRESULT Trigger::ReadyComponents()
{
    return S_OK;
}

void Trigger::Free()
{
    __super::Free();

    if (nullptr != colliderCom)
        SafeRelease(colliderCom);

    if (nullptr != targetCollider)
        SafeRelease(targetCollider);
}
