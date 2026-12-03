#include "pch.h"
#include "UIPlayerInfoBG.h"
#include "GameInstance.h"
#include "VIBuffer.h"
#include "Shader.h"
#include "Texture.h"
#include "Transform.h"

UIPlayerInfoBG::UIPlayerInfoBG(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:
	UIPanel(pDevice, pContext)
{
}

UIPlayerInfoBG::UIPlayerInfoBG(const UIPlayerInfoBG& Prototype)
	:
	UIPanel(Prototype)
{
}

HRESULT UIPlayerInfoBG::InitializePrototype()
{
	return S_OK;
}

HRESULT UIPlayerInfoBG::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	if (FAILED(ReadyComponents(nullptr)))
		return E_FAIL;

	return S_OK;
}

void UIPlayerInfoBG::PriorityUpdate(_float fTimeDelta)
{
}

void UIPlayerInfoBG::Update(_float fTimeDelta)
{
}

void UIPlayerInfoBG::LateUpdate(_float fTimeDelta)
{
	if (IsActiveRender())
		gameInstance->AddRenderObject(Renderer::RG_UI, this);
}

HRESULT UIPlayerInfoBG::Render()
{
	if (FAILED(BindShaderResources()))
		return E_FAIL;

	shaderCom->ApplyPass(UIPass::Background);
	viBufferCom->BindBufferDesc();
	viBufferCom->Render();

	return S_OK;
}

HRESULT UIPlayerInfoBG::BindShaderResources()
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

HRESULT UIPlayerInfoBG::ReadyComponents(void* pArg)
{
	if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Shader_VtxPosTex_UI"), TEXT("Com_Shader"), reinterpret_cast<Component**>(&shaderCom))))
		return E_FAIL;

	if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_VIBuffer_Rect"), TEXT("Com_VIBuffer"), reinterpret_cast<Component**>(&viBufferCom))))
		return E_FAIL;

	if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_PlayerInfoBG"), TEXT("Com_Texture"), reinterpret_cast<Component**>(&textureCom))))
		return E_FAIL;

	return S_OK;
}

UIPlayerInfoBG* UIPlayerInfoBG::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	UIPlayerInfoBG* pInst = new UIPlayerInfoBG(pDevice, pContext);

	if (FAILED(pInst->InitializePrototype()))
	{
		SHOW_ERROR_MESSAGE("Failed to Created : CUIPlayerInfoBG");
		SafeRelease(pInst);
	}

	return pInst;
}

UIPlayerInfoBG* UIPlayerInfoBG::Clone(void* pArg)
{
	UIPlayerInfoBG* pInst = new UIPlayerInfoBG(*this);

	if (FAILED(pInst->Initialize(pArg)))
	{
		SHOW_ERROR_MESSAGE("Failed to Cloned : CUIPlayerInfoBG");
		SafeRelease(pInst);
	}

	return pInst;
}

void UIPlayerInfoBG::Free()
{
	__super::Free();

	SafeRelease(shaderCom);
	SafeRelease(viBufferCom);
	SafeRelease(textureCom);
}
