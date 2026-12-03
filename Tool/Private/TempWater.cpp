#include "TempWater.h"
#include "GameInstance.h"
#include "VIBufferTempWater.h"
#include "Shader.h"
#include "Transform.h"


TempWater::TempWater(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:
	GameObject(pDevice, pContext)
{
}

TempWater::TempWater(const TempWater& Prototype)
	:
	GameObject(Prototype)
{
}

HRESULT TempWater::InitializePrototype()
{
	return S_OK;
}

HRESULT TempWater::Initialize(void* pArg)
{
	if (__super::Initialize(pArg))
		return E_FAIL;

	if (FAILED(Ready_Components()))
		return E_FAIL;

	return S_OK;
}

void TempWater::PriorityUpdate(_float fTimeDelta)
{
}

void TempWater::Update(_float fTimeDelta)
{
	viBufferCom->Update_Y_Pos(fTimeDelta, 0.2f);

	transformCom->SetState(Transform::STATE_POS, _vector{- 100.f, 0.f, 0.f, 1.f });
}

void TempWater::LateUpdate(_float fTimeDelta)
{
	gameInstance->AddRenderObject(Renderer::RG_NONBLEND, this);
}

HRESULT TempWater::Render()
{
	if(FAILED(Bind_ShaderResources()))
		return E_FAIL;

	// 0 default, 1 wireframe
	shaderCom->Begin(1);

	viBufferCom->Bind_Buffer_Desc();

	viBufferCom->Render();

	return S_OK;
}

HRESULT TempWater::Ready_Components()
{
	// Com_Shader
	{
		if (FAILED(AddComponent(LEVEL_TOOL, TEXT("Prototype_Component_Shader_VtxNorTex_TempWater"), TEXT("Com_Shader"), reinterpret_cast<Component**>(&shaderCom))))
			return E_FAIL;
	}

	// Com_VIBuffer
	{
		if (FAILED(AddComponent(LEVEL_TOOL, TEXT("Prototype_Component_VIBuffer_TempWater"), TEXT("Com_VIBuffer"), reinterpret_cast<Component**>(&viBufferCom))))
			return E_FAIL;
	}

	// Com_Texture
	{
		if (FAILED(AddComponent(LEVEL_TOOL, TEXT("Prototype_Component_Texture_Water"), TEXT("Com_Texture"), reinterpret_cast<Component**>(&textureCom))))
			return E_FAIL;
	}

	return S_OK;
}

static _float fTest = 0.1f;


HRESULT TempWater::Bind_ShaderResources()
{
	if (FAILED(transformCom->BindShaderResource(shaderCom, "g_WorldMatrix")))
		return E_FAIL;

	_float4x4 viewMatrix = gameInstance->GetTransformMatrixFloat4x4(CameraMatrices::DTS::D3DTS_VIEW);
	_float4x4 projMatrix = gameInstance->GetTransformMatrixFloat4x4(CameraMatrices::DTS::D3DTS_PROJ);

	if (FAILED(shaderCom->BindMatrix("g_ViewMatrix", &viewMatrix)))
		return E_FAIL;
	if (FAILED(shaderCom->BindMatrix("g_ProjMatrix", &projMatrix)))
		return E_FAIL;

	if (FAILED(shaderCom->Bind_Val("g_DT", 0.002f)))
		return E_FAIL;

	if (FAILED(shaderCom->Bind_Val("g_SP", fTest)))
		return E_FAIL;

	if (FAILED(shaderCom->Bind_Val_Test("g_LightDir", lightDir)))
		return E_FAIL;

	if (FAILED(shaderCom->Bind_Val_Test("g_AmbientLightColor", ambientLightColor)))
		return E_FAIL;

	if (FAILED(shaderCom->Bind_Val_Test("g_AmbientMaterial", ambientMaterial)))
		return E_FAIL;

	fTest += 7.f;

	if (FAILED(textureCom->BindShaderResource(shaderCom, "g_Texture", 0)))
		return E_FAIL;

	return S_OK;
}

void TempWater::Reset_Vtx_Cnt(_int iCntX, _int iCntZ)
{
	viBufferCom->Reset_Vtx_Cnt(iCntX, iCntZ);
}

TempWater* TempWater::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	TempWater* pInst = new TempWater(pDevice, pContext);

	if (FAILED(pInst->InitializePrototype()))
	{
		SHOW_ERROR_MESSAGE("Failed to Created : CTempWater");
		Safe_Release(pInst);
	}

	return pInst;
}

GameObject* TempWater::Clone(void* pArg)
{
	TempWater* pInst = new TempWater(*this);

	if (FAILED(pInst->Initialize(pArg)))
	{
		SHOW_ERROR_MESSAGE("Failed to Cloned : CTempWater");
		Safe_Release(pInst);
	}

	return pInst;
}

void TempWater::Free()
{
	__super::Free();

	Safe_Release(shaderCom);
	Safe_Release(viBufferCom);
	Safe_Release(textureCom);
}
