#include "pch.h"
#include "UIHPVertical.h"
#include "GameInstance.h"
#include "VIBuffer.h"
#include "Shader.h"
#include "Texture.h"
#include "Transform.h"
#include "GlobalFuncs.h"

UIHPVertical::UIHPVertical(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:
	UIElement(pDevice, pContext)
{

}

UIHPVertical::UIHPVertical(const UIHPVertical& Prototype)
	:
	UIElement(Prototype)
{

}

HRESULT UIHPVertical::InitializePrototype()
{
	return S_OK;
}

HRESULT UIHPVertical::Initialize(void* pArg)
{
	if (!pArg)
		return E_FAIL;

	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	if (FAILED(ReadyComponents(nullptr)))
		return E_FAIL;

	return S_OK;
}

void UIHPVertical::PriorityUpdate(_float fTimeDelta)
{
}

void UIHPVertical::Update(_float fTimeDelta)
{
	if (IsActiveRender())
	{
		if (once)
		{
			acc += fTimeDelta;
			if (acc > scalingTimeMax / 2.f)
			{
				once = 0;
			}

			accReal = acc * 10.f;
		}
		else
		{
			acc -= fTimeDelta;
			if (acc < 0.f)
			{
				once = 1;
				acc = 0.f;
				DeActiveRender();
			}

			accReal = acc * 10.f;
		}

		transformCom->Scaling(5.f + acc * 100.f, 20.f + acc * 200.f, 1.f);
	}
}

void UIHPVertical::LateUpdate(_float fTimeDelta)
{
	if (IsActiveRender())
		gameInstance->AddRenderObject(Renderer::RG_UI, this);
}

HRESULT UIHPVertical::Render()
{
	if (IsActiveRender())
	{
		if (FAILED(BindShaderResources()))
			return E_FAIL;

		shaderCom->ApplyPass(UIPass::VerticalFill);
		viBufferCom->BindBufferDesc();
		viBufferCom->Render();
	}

	return S_OK;
}

HRESULT UIHPVertical::BindShaderResources()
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

HRESULT UIHPVertical::ReadyComponents(void* pArg)
{
	if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Shader_VtxPosTex_UI"), TEXT("Com_Shader"), reinterpret_cast<Component**>(&shaderCom))))
		return E_FAIL;

	if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_VIBuffer_Rect"), TEXT("Com_VIBuffer"), reinterpret_cast<Component**>(&viBufferCom))))
		return E_FAIL;

	if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Tex_VerticalHP"), TEXT("Com_Texture"), reinterpret_cast<Component**>(&textureCom))))
		return E_FAIL;

	if (FAILED(shaderCom->BindRawValue("g_fAlphaAccVertical", &accReal, sizeof _float)))
		return E_FAIL;
	// g_AlphaAccVertical

	return S_OK;
}

UIHPVertical* UIHPVertical::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	UIHPVertical* pInst = new UIHPVertical(pDevice, pContext);

	if (FAILED(pInst->InitializePrototype()))
	{
		SHOW_ERROR_MESSAGE("Failed to Created : CUIHPVertical");
		SafeRelease(pInst);
	}

	return pInst;
}

UIHPVertical* UIHPVertical::Clone(void* pArg)
{
	UIHPVertical* pInst = new UIHPVertical(*this);

	if (FAILED(pInst->Initialize(pArg)))
	{
		SHOW_ERROR_MESSAGE("Failed to Cloned : CUIHPVertical");
		SafeRelease(pInst);
	}

	return pInst;
}

void UIHPVertical::Free()
{
	__super::Free();

	SafeRelease(shaderCom);
	SafeRelease(viBufferCom);
	SafeRelease(textureCom);
}
