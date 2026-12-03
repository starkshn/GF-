#include "UIElement.h"

UIElement::UIElement(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    UIParent(pDevice, pContext)
{

}

UIElement::UIElement(const UIElement& Prototype)
    :
    UIParent(Prototype)
{

}

HRESULT UIElement::InitializePrototype()
{
    return S_OK;
}

HRESULT UIElement::Initialize(void* pArg)
{
    if (!pArg) 
        return E_FAIL;

    if (FAILED(__super::Initialize(pArg)))
        return E_FAIL;

    return S_OK;
}

void UIElement::Free()
{
    __super::Free();
}
