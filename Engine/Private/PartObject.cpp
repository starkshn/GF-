#include "PartObject.h"

PartObject::PartObject(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    GameObject(pDevice, pContext)
{
}

PartObject::PartObject(const PartObject& Prototype)
    :
    GameObject(Prototype)
{
}

HRESULT PartObject::InitializePrototype()
{
    return S_OK;
}

HRESULT PartObject::Initialize(void* pArg)
{
    PARTOBJECT_DESC* pDesc = static_cast<PARTOBJECT_DESC*>(pArg);
    if (nullptr != pDesc)
    {
        parentMatrix = pDesc->pParentMatrix;
    }

    if (FAILED(__super::Initialize(pDesc)))
        return E_FAIL;

    return S_OK;
}

void PartObject::PriorityUpdate(_float fTimeDelta)
{
}

void PartObject::Update(_float fTimeDelta)
{
}

void PartObject::LateUpdate(_float fTimeDelta)
{
}

HRESULT PartObject::Render()
{
    return S_OK;
}

void PartObject::Free()
{
    __super::Free();
}
