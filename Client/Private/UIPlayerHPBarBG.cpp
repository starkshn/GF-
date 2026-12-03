#include "pch.h"
#include "UIPlayerHPBarBG.h"
#include "GameInstance.h"
#include "VIBuffer.h"
#include "Shader.h"
#include "Texture.h"
#include "Transform.h"

UIPlayerHPBarBG::UIPlayerHPBarBG(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:
	UIElement(pDevice, pContext)
{

}

UIPlayerHPBarBG::UIPlayerHPBarBG(const UIPlayerHPBarBG& Prototype)
	:
	UIElement(Prototype)
{

}

HRESULT UIPlayerHPBarBG::InitializePrototype()
{
	return S_OK;
}

HRESULT UIPlayerHPBarBG::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	if (FAILED(ReadyComponents(nullptr)))
		return E_FAIL;

	return S_OK;
}

void UIPlayerHPBarBG::PriorityUpdate(_float fTimeDelta)
{
}

void UIPlayerHPBarBG::Update(_float fTimeDelta)
{
}

void UIPlayerHPBarBG::LateUpdate(_float fTimeDelta)
{
	if (IsActiveRender())
		gameInstance->AddRenderObject(Renderer::RG_UI, this);
}

HRESULT UIPlayerHPBarBG::Render()
{
	if (FAILED(BindShaderResources()))
		return E_FAIL;

	shaderCom->ApplyPass(UIPass::BarBackground);
	viBufferCom->BindBufferDesc();
	viBufferCom->Render();

	return S_OK;
}

HRESULT UIPlayerHPBarBG::BindShaderResources()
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

HRESULT UIPlayerHPBarBG::ReadyComponents(void* pArg)
{
	if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Shader_VtxPosTex_UI"), TEXT("Com_Shader"), reinterpret_cast<Component**>(&shaderCom))))
		return E_FAIL;

	if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_VIBuffer_Rect"), TEXT("Com_VIBuffer"), reinterpret_cast<Component**>(&viBufferCom))))
		return E_FAIL;

	if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_PlayerHPBarBG"), TEXT("Com_Texture"), reinterpret_cast<Component**>(&textureCom))))
		return E_FAIL;

	return S_OK;
}

UIPlayerHPBarBG* UIPlayerHPBarBG::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	UIPlayerHPBarBG* pInst = new UIPlayerHPBarBG(pDevice, pContext);

	if (FAILED(pInst->InitializePrototype()))
	{
		SHOW_ERROR_MESSAGE("Failed to Created : CUIPlayerHPBarBG");
		SafeRelease(pInst);
	}

	return pInst;
}

UIPlayerHPBarBG* UIPlayerHPBarBG::Clone(void* pArg)
{
	UIPlayerHPBarBG* pInst = new UIPlayerHPBarBG(*this);

	if (FAILED(pInst->Initialize(pArg)))
	{
		SHOW_ERROR_MESSAGE("Failed to Cloned : CUIPlayerHPBarBG");
		SafeRelease(pInst);
	}

	return pInst;
}

void UIPlayerHPBarBG::Free()
{
	__super::Free();

	SafeRelease(shaderCom);
	SafeRelease(viBufferCom);
	SafeRelease(textureCom);
}
