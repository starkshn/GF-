#include "pch.h"
#include "UICrossHair.h"
#include "GameInstance.h"
#include "VIBuffer.h"
#include "Shader.h"
#include "Texture.h"
#include "Transform.h"

UICrossHair::UICrossHair(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    UIElement(pDevice, pContext)
{
}

UICrossHair::UICrossHair(const UICrossHair& Prototype)
    :
    UIElement(Prototype)
{
}

HRESULT UICrossHair::InitializePrototype()
{
    return S_OK;
}

HRESULT UICrossHair::Initialize(void* pArg)
{
    if (!pArg)
        return E_FAIL;

    if (FAILED(__super::Initialize(pArg)))
        return E_FAIL;

    if (FAILED(ReadyComponents(nullptr)))
        return E_FAIL;

    return S_OK;
}

void UICrossHair::PriorityUpdate(_float fTimeDelta)
{
}

void UICrossHair::Update(_float fTimeDelta)
{
    static _float fAcc = 0.f;
    static _float fAccTime = 0.f;
    static _bool bOnce = true;
    const static _float fInitScale = 50.f;

    if (start)
    {
        fAccTime += fTimeDelta;

        if (bOnce)
        {
            fAcc += fTimeDelta * 250.f;

            if (fAccTime > 0.1f)
            {
                bOnce = false;
                fAccTime = 0.f;
            }
        }
        else
        {
            fAcc -= fTimeDelta * 250.f;
            if (fAccTime > 0.1f)
            {
                bOnce = true;
                fAcc = 0.f;
                fAccTime = 0.f;
                start = false;
                transformCom->Scaling(fInitScale, fInitScale, fInitScale);
            }
        }

        transformCom->Scaling(fInitScale + fAcc, fInitScale + fAcc, fInitScale + fAcc);
    }
}

void UICrossHair::LateUpdate(_float fTimeDelta)
{
    if (!IsActiveRender())
        return;

    gameInstance->AddRenderObject(Renderer::RG_UI, this);
}

HRESULT UICrossHair::Render()
{
    if (FAILED(BindShaderResources()))
        return E_FAIL;

    shaderCom->ApplyPass(UIPass::Textured);
    viBufferCom->BindBufferDesc();
    viBufferCom->Render();

    return S_OK;
}

HRESULT UICrossHair::BindShaderResources()
{
    if (FAILED(transformCom->BindShaderResource(shaderCom, "g_WorldMatrix")))
        return E_FAIL;

    if (FAILED(shaderCom->BindMatrix("g_ViewMatrix", &viewMatrix)))
        return E_FAIL;

    if (FAILED(shaderCom->BindMatrix("g_ProjMatrix", &projMatrix)))
        return E_FAIL;

    if (FAILED(textureCom->BindShaderResource(shaderCom, "g_Texture", 0)))
        return E_FAIL;

    return S_OK;
}

HRESULT UICrossHair::ReadyComponents(void* pArg)
{
    if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Shader_VtxPosTex_UI"), TEXT("Com_Shader"), reinterpret_cast<Component**>(&shaderCom))))
        return E_FAIL;

    if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_VIBuffer_Rect"), TEXT("Com_VIBuffer"), reinterpret_cast<Component**>(&viBufferCom))))
        return E_FAIL;

    if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Tex_CrossHair"), TEXT("Com_Texture"), reinterpret_cast<Component**>(&textureCom))))
        return E_FAIL;

    return S_OK;
}

UICrossHair* UICrossHair::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
    UICrossHair* pInst = new UICrossHair(pDevice, pContext);

    if (FAILED(pInst->InitializePrototype()))
    {
        SHOW_ERROR_MESSAGE("Failed to Created : CUICrossHair");
        SafeRelease(pInst);
    }

    return pInst;
}

UICrossHair* UICrossHair::Clone(void* pArg)
{
    UICrossHair* pInst = new UICrossHair(*this);

    if (FAILED(pInst->Initialize(pArg)))
    {
        SHOW_ERROR_MESSAGE("Failed to Cloned : CUICrossHair");
        SafeRelease(pInst);
    }

    return pInst;
}

void UICrossHair::Free()
{
    __super::Free();

    SafeRelease(shaderCom);
    SafeRelease(viBufferCom);
    SafeRelease(textureCom);
}
