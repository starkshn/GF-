#include "pch.h"
#include "StateObjectWeapon.h"
#include "GameInstance.h"
#include "Model.h"
#include "StateObjectContainer.h"

StateObjectWeapon::StateObjectWeapon(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    PartObject(pDevice, pContext)
{

}

StateObjectWeapon::StateObjectWeapon(const StateObjectWeapon& Prototype)
    :
    PartObject(Prototype)
{

}

HRESULT StateObjectWeapon::InitializePrototype()
{
    return S_OK;
}

HRESULT StateObjectWeapon::Initialize(void* pArg)
{
    if (nullptr != pArg)
    {
        STATE_OBJECT_WEAPON_DESC* pDesc = static_cast<STATE_OBJECT_WEAPON_DESC*>(pArg);
        if (nullptr != pDesc)
        {
            owner = pDesc->pOwner;
            state = pDesc->pState;
            socketMatrix = pDesc->pSocketMatrix;
        }

    }

    if (FAILED(__super::Initialize(pArg)))
        return E_FAIL;

    return S_OK;
}

StateObjectWeapon::~StateObjectWeapon()
{

    if (nullptr != shaderCom)
        shaderCom = nullptr;

    if (nullptr != modelCom)
        modelCom = nullptr;

    if (nullptr != colliderCom)
        colliderCom = nullptr;

    if (nullptr != owner)
        SafeRelease(owner);
}
