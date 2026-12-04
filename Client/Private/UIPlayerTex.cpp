#include "pch.h"
#include "UIPlayerTex.h"
#include "GameInstance.h"
#include "VIBuffer.h"
#include "Shader.h"
#include "Texture.h"
#include "Transform.h"

UIPlayerTex::UIPlayerTex(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:
	UIElement(pDevice, pContext)
{
}

UIPlayerTex::UIPlayerTex(const UIPlayerTex& Prototype)
	:
	UIElement(Prototype)
{
}

HRESULT UIPlayerTex::InitializePrototype()
{
	return S_OK;
}

HRESULT UIPlayerTex::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	if (FAILED(ReadyComponents(nullptr)))
		return E_FAIL;

	return S_OK;
}

void UIPlayerTex::PriorityUpdate(_float fTimeDelta)
{
}

void UIPlayerTex::Update(_float fTimeDelta)
{
}

void UIPlayerTex::LateUpdate(_float fTimeDelta)
{
	if (IsActiveRender())
		gameInstance->AddRenderObject(Renderer::RG_UI, this);
}

HRESULT UIPlayerTex::Render()
{
	if (FAILED(BindShaderResources()))
		return E_FAIL;

	shaderCom->ApplyPass(UIPass::Textured);
	viBufferCom->BindBufferDesc();
	viBufferCom->Render();

	return S_OK;
}

HRESULT UIPlayerTex::BindShaderResources()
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

HRESULT UIPlayerTex::ReadyComponents(void* pArg)
{
	if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Shader_VtxPosTex_UI"), TEXT("Com_Shader"), reinterpret_cast<Component**>(&shaderCom))))
		return E_FAIL;

	if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_VIBuffer_Rect"), TEXT("Com_VIBuffer"), reinterpret_cast<Component**>(&viBufferCom))))
		return E_FAIL;

	if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_PlayerTex"), TEXT("Com_Texture"), reinterpret_cast<Component**>(&textureCom))))
		return E_FAIL;

	return S_OK;
}

shared_ptr<UIPlayerTex> UIPlayerTex::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	auto pInst = make_shared<UIPlayerTex>(pDevice, pContext);

	if (FAILED(pInst->InitializePrototype()))
	{
		SHOW_ERROR_MESSAGE("Failed to Created : CUIPlayerTex");
		return nullptr;
	}

	return pInst;
}

shared_ptr<GameObject> UIPlayerTex::Clone(void* pArg)
{
	auto pInst = make_shared<UIPlayerTex>(*this);

	if (FAILED(pInst->Initialize(pArg)))
	{
		SHOW_ERROR_MESSAGE("Failed to Cloned : CUIPlayerTex");
		return nullptr;
	}

	return pInst;
}

UIPlayerTex::~UIPlayerTex()
{

	shaderCom = nullptr;
	viBufferCom = nullptr;
	textureCom = nullptr;
}
