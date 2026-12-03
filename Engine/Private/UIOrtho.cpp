#include "UIOrtho.h"

UIOrtho::UIOrtho(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    UIParent(pDevice, pContext)
{
}

UIOrtho::UIOrtho(const UIOrtho& Prototype)
    :
    UIParent(Prototype)
{
    showType = UI_SHOW_TYPE::UI_ORTHO;
}

HRESULT UIOrtho::InitializePrototype()
{
    showType = UI_SHOW_TYPE::UI_ORTHO;
    return S_OK;
}

HRESULT UIOrtho::Initialize(void* pArg)
{
    if (!pArg) return E_FAIL;
    if (FAILED(__super::Initialize(pArg)))
        return E_FAIL;

    return S_OK;
}

void UIOrtho::Free()
{
    __super::Free();
}
