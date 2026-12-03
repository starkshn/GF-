#include "ToolStage01.h"
#include "GameInstance.h"
#include "Shader.h"
#include "Transform.h"
#include "Model.h"

ToolStage01::ToolStage01(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    GameObject(pDevice, pContext)
{
}

ToolStage01::ToolStage01(const ToolStage01& Prototype)
    :
    GameObject(Prototype)
{
}

HRESULT ToolStage01::InitializePrototype()
{
    return S_OK;
}

HRESULT ToolStage01::Initialize(void* pArg)
{
	if (__super::Initialize(pArg))
		return E_FAIL;

	if (FAILED(ReadyComponents()))
		return E_FAIL;


	return S_OK;
}

void ToolStage01::PriorityUpdate(_float fTimeDelta)
{
	// m_pTransformCom->Rotation(_vector{ 0.f, 1.f, 0.f, 0.f }, XM_PI / 2.f);
	// m_pTransformCom->Rotation(_vector{ 1.f, 0.f, 0.f, 0.f }, XM_PI / 2.f);
	// +XM_PI / 20.f
}

void ToolStage01::Update(_float fTimeDelta)
{
}

void ToolStage01::LateUpdate(_float fTimeDelta)
{
    gameInstance->AddRenderObject(Renderer::RG_NONBLEND, this);
}

HRESULT ToolStage01::Render()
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
		shaderCom->Begin(0);

		modelCom->Render(i);
	}

	return S_OK;
}

HRESULT ToolStage01::ReadyComponents()
{
	// Com_Shader
	{
		if (FAILED(AddComponent(LEVEL_TOOL, TEXT("Prototype_Component_00_Shader_VtxMesh"), TEXT("Com_Shader"), reinterpret_cast<Component**>(&shaderCom))))
			return E_FAIL;
	}

	// Com_Model
	{
		if (FAILED(AddComponent(LEVEL_TOOL, TEXT("Prototype_Component_Stage01"), TEXT("Com_Model"), reinterpret_cast<Component**>(&modelCom))))
			return E_FAIL;
	}


	return S_OK;
}

HRESULT ToolStage01::BindShaderResources()
{
	if (FAILED(transformCom->BindShaderResource(shaderCom, "g_WorldMatrix")))
		return E_FAIL;

	_float4x4 viewMatrix = gameInstance->GetTransformMatrixFloat4x4(CameraMatrices::DTS::D3DTS_VIEW);
	_float4x4 projMatrix = gameInstance->GetTransformMatrixFloat4x4(CameraMatrices::DTS::D3DTS_PROJ);

	if (FAILED(shaderCom->BindMatrix("g_ViewMatrix", &viewMatrix)))
		return E_FAIL;
	if (FAILED(shaderCom->BindMatrix("g_ProjMatrix", &projMatrix)))
		return E_FAIL;

	const LIGHT_DESC* pLightDesc = gameInstance->GetLightDesc(0);

	if (FAILED(shaderCom->BindRawValue("g_vLightDir", &pLightDesc->vDirection, sizeof(_float4))))
		return E_FAIL;
	if (FAILED(shaderCom->BindRawValue("g_vLightDiffuse", &pLightDesc->vDiffuse, sizeof(_float4))))
		return E_FAIL;
	if (FAILED(shaderCom->BindRawValue("g_vLightAmbient", &pLightDesc->vAmbient, sizeof(_float4))))
		return E_FAIL;
	if (FAILED(shaderCom->BindRawValue("g_vLightSpecular", &pLightDesc->vSpecular, sizeof(_float4))))
		return E_FAIL;

	if (FAILED(shaderCom->BindRawValue("g_vCamPosition", gameInstance->GetCameraPosition(), sizeof(_float4))))
		return E_FAIL;

	return S_OK;
}

ToolStage01* ToolStage01::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	ToolStage01* pInst = new ToolStage01(pDevice, pContext);

	if (FAILED(pInst->InitializePrototype()))
	{
		SHOW_ERROR_MESSAGE("Failed to Created : CTool_Stage_01");
		SafeRelease(pInst);
	}

	return pInst;
}

GameObject* ToolStage01::Clone(void* pArg)
{
	ToolStage01* pInst = new ToolStage01(*this);

	if (FAILED(pInst->Initialize(pArg)))
	{
		SHOW_ERROR_MESSAGE("Failed to Cloned : CTool_Stage_01");
		SafeRelease(pInst);
	}

	return pInst;
}

void ToolStage01::Free()
{
	__super::Free();

	SafeRelease(shaderCom);
	SafeRelease(modelCom);
}
