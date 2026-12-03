#include "pch.h"
#include "Stage01.h"
#include "GameInstance.h"
#include "Shader.h"
#include "Transform.h"
#include "Model.h"
#include "LevelLoading.h"
#include "LevelBoss.h"

Stage01::Stage01(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    GameObject(pDevice, pContext)
{
}

Stage01::Stage01(const Stage01& Prototype)
    :
    GameObject(Prototype)
{
}

HRESULT Stage01::InitializePrototype()
{
    return S_OK;
}

HRESULT Stage01::Initialize(void* pArg)
{
	if (__super::Initialize(pArg))
		return E_FAIL;

	if (FAILED(ReadyComponents()))
		return E_FAIL;

	return S_OK;
}

void Stage01::PriorityUpdate(_float fTimeDelta)
{
	
}

void Stage01::Update(_float fTimeDelta)
{
}

void Stage01::LateUpdate(_float fTimeDelta)
{
    gameInstance->AddRenderObject(Renderer::RG_NONBLEND, this);
}

HRESULT Stage01::Render()
{
	if (FAILED(BindShaderResources()))
		return E_FAIL;

	_uint		iNumMeshes = modelCom->GetNumMeshes();

	for (_uint i = 0; i < iNumMeshes; ++i)
	{
		// i 번째에 해당하는 텍스쳐를 Bind 해준다.
		if (FAILED(modelCom->BindMaterial(shaderCom, "g_DiffuseTexture", i, aiTextureType_DIFFUSE, 0)))
			return E_FAIL;

		// 0 default, 1 wireframe
		shaderCom->ApplyPass(StaticMeshPass::GBuffer);

		modelCom->Render(i);
	}

	return S_OK;
}

HRESULT Stage01::ReadyComponents()
{
	// Com_Shader
	{
		if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Shader_VtxMesh"), TEXT("Com_Shader"), reinterpret_cast<Component**>(&shaderCom))))
			return E_FAIL;
	}

	// Com_Model
	{
		if (FAILED(AddComponent(LEVEL_GAMEPLAY, TEXT("Prototype_Component_Model_Stage01"), TEXT("Com_Model"), reinterpret_cast<Component**>(&modelCom))))
			return E_FAIL;
	}


	return S_OK;
}

HRESULT Stage01::BindShaderResources()
{
	if (FAILED(transformCom->BindShaderResource(shaderCom, "g_WorldMatrix")))
		return E_FAIL;

	_float4x4 viewMatrix = gameInstance->GetTransformMatrixFloat4x4(CameraMatrices::DTS::D3DTS_VIEW);
	_float4x4 projMatrix = gameInstance->GetTransformMatrixFloat4x4(CameraMatrices::DTS::D3DTS_PROJ);

	if (FAILED(shaderCom->BindMatrix("g_ViewMatrix", &viewMatrix)))
		return E_FAIL;

	if (FAILED(shaderCom->BindMatrix("g_ProjMatrix", &projMatrix)))
		return E_FAIL;

	return S_OK;
}

Stage01* Stage01::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	Stage01* pInst = new Stage01(pDevice, pContext);

	if (FAILED(pInst->InitializePrototype()))
	{
		SHOW_ERROR_MESSAGE("Failed to Created : CStage01");
		SafeRelease(pInst);
	}

	return pInst;
}

GameObject* Stage01::Clone(void* pArg)
{
	Stage01* pInst = new Stage01(*this);

	if (FAILED(pInst->Initialize(pArg)))
	{
		SHOW_ERROR_MESSAGE("Failed to Cloned : CStage01");
		SafeRelease(pInst);
	}

	return pInst;
}

void Stage01::Free()
{
	__super::Free();

	SafeRelease(shaderCom);
	SafeRelease(modelCom);
}
