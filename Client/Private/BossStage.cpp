#include "pch.h"
#include "BossStage.h"
#include "GameInstance.h"
#include "Shader.h"
#include "Transform.h"
#include "Model.h"
#include "Navigation.h"

BossStage::BossStage(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:
	GameObject(pDevice, pContext)
{
}

BossStage::BossStage(const BossStage& Prototype)
	:
	GameObject(Prototype)
{
}

HRESULT BossStage::InitializePrototype()
{
	return S_OK;
}

HRESULT BossStage::Initialize(void* pArg)
{
	if (__super::Initialize(pArg))
		return E_FAIL;

	if (FAILED(ReadyComponents()))
		return E_FAIL;

	transformCom->SetTransformState(Transform::STATE_POS, _fvector{ 7.f, 0.f, 28.f, 1.f });


	return S_OK;
}

void BossStage::PriorityUpdate(_float fTimeDelta)
{
	// m_pNavMesh->Update();
}

void BossStage::Update(_float fTimeDelta)
{
}

void BossStage::LateUpdate(_float fTimeDelta)
{
	gameInstance->AddRenderObject(Renderer::RG_NONBLEND, this);
}

HRESULT BossStage::Render()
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

	// m_pNavMesh->Render();

	return S_OK;
}

HRESULT BossStage::ReadyComponents()
{
	// Com_Shader
	{
		if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Shader_VtxMesh"), TEXT("Com_Shader"), reinterpret_cast<Component**>(&shaderCom))))
			return E_FAIL;
	}

	// Com_Model
	{
		if (FAILED(AddComponent(LEVEL_BOSS, TEXT("Prototype_Component_Model_BossStage"), TEXT("Com_Model"), reinterpret_cast<Component**>(&modelCom))))
			return E_FAIL;
	}

	if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Navigation_Boss"), TEXT("Com_Navigation"), reinterpret_cast<Component**>(&navMesh), nullptr)))
		return E_FAIL;

	return S_OK;
}

HRESULT BossStage::BindShaderResources()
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

BossStage* BossStage::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	BossStage* pInst = new BossStage(pDevice, pContext);

	if (FAILED(pInst->InitializePrototype()))
	{
		SHOW_ERROR_MESSAGE("Failed to Created : CBossStage");
		SafeRelease(pInst);
	}

	return pInst;
}

GameObject* BossStage::Clone(void* pArg)
{
	BossStage* pInst = new BossStage(*this);

	if (FAILED(pInst->Initialize(pArg)))
	{
		SHOW_ERROR_MESSAGE("Failed to Cloned : CBossStage");
		SafeRelease(pInst);
	}

	return pInst;
}

void BossStage::Free()
{
	__super::Free();

	SafeRelease(shaderCom);
	SafeRelease(modelCom);
}
