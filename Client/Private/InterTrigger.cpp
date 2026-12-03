#include "pch.h"
#include "InterTrigger.h"

InterTrigger::InterTrigger(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    Trigger(pDevice, pContext)
{
}

InterTrigger::InterTrigger(const InterTrigger& Prototype)
    :
    Trigger(Prototype)
{

}

HRESULT InterTrigger::InitializePrototype()
{
    return S_OK;
}

HRESULT InterTrigger::Initialize(void* pArg)
{
    if (nullptr != pArg)
    {
        INTER_TRIGGER_DESC* pDesc = static_cast<INTER_TRIGGER_DESC*>(pArg);
        interType = pDesc->eInterType;
    }

    if (FAILED(__super::Initialize(pArg)))
        return E_FAIL;

    return S_OK;
}

void InterTrigger::PriorityUpdate(_float fTimeDelta)
{
    
}

void InterTrigger::Update(_float fTimeDelta)
{

}

void InterTrigger::LateUpdate(_float fTimeDelta)
{
    
}

HRESULT InterTrigger::Render()
{
    return S_OK;
}

HRESULT InterTrigger::ReadyComponents()
{
    return S_OK;
}

HRESULT InterTrigger::ReadyComponents(void* pArg)
{
    return S_OK;
}

void InterTrigger::Free()
{
    __super::Free();
}
