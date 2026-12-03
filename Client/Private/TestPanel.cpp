#include "pch.h"
#include "TestPanel.h"
#include "GameInstance.h"
#include "VIBuffer.h"
#include "Shader.h"
#include "Texture.h"
#include "Transform.h"

TestPanel::TestPanel(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:
	UIPanel(pDevice, pContext)
{
}

TestPanel::TestPanel(const TestPanel& Prototype)
	:
	UIPanel(Prototype)
{
}

HRESULT TestPanel::InitializePrototype()
{
	return S_OK;
}

HRESULT TestPanel::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	if (FAILED(ReadyComponents(nullptr)))
		return E_FAIL;

	return S_OK;
}

void TestPanel::PriorityUpdate(_float fTimeDelta)
{
}

void TestPanel::Update(_float fTimeDelta)
{
}

void TestPanel::LateUpdate(_float fTimeDelta)
{
	gameInstance->AddRenderObject(Renderer::RG_UI, this);
}

HRESULT TestPanel::Render()
{
	if (FAILED(BindShaderResources()))
		return E_FAIL;

	shaderCom->ApplyPass(SpriteEffectsPass::Textured);
	viBufferCom->BindBufferDesc();
	viBufferCom->Render();

	return S_OK;
}

HRESULT TestPanel::BindShaderResources()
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

HRESULT TestPanel::ReadyComponents(void* pArg)
{
	if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Shader_VtxPosTex"), TEXT("Com_Shader"), reinterpret_cast<Component**>(&shaderCom))))
		return E_FAIL;

	if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_VIBuffer_Rect"), TEXT("Com_VIBuffer"), reinterpret_cast<Component**>(&viBufferCom))))
		return E_FAIL;

	if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_TestPanel"), TEXT("Com_Texture"), reinterpret_cast<Component**>(&textureCom))))
		return E_FAIL;

	return S_OK;
}

TestPanel* TestPanel::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	TestPanel* pInst = new TestPanel(pDevice, pContext);

	if (FAILED(pInst->InitializePrototype()))
	{
		SHOW_ERROR_MESSAGE("Failed to Created : CTestPanel");
		SafeRelease(pInst);
	}

	return pInst;
}

TestPanel* TestPanel::Clone(void* pArg)
{
	TestPanel* pInst = new TestPanel(*this);

	if (FAILED(pInst->Initialize(pArg)))
	{
		SHOW_ERROR_MESSAGE("Failed to Cloned : CTestPanel");
		SafeRelease(pInst);
	}

	return pInst;
}

void TestPanel::Free()
{
	__super::Free();

	SafeRelease(shaderCom);
	SafeRelease(viBufferCom);
	SafeRelease(textureCom);
}
