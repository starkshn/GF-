#include "pch.h"
#include "Torch.h"
#include "GameInstance.h"
#include "Shader.h"
#include "Transform.h"
#include "Model.h"
#include "Navigation.h"

Torch::Torch(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:
	GameObject(pDevice, pContext)
{
}

Torch::Torch(const Torch& Prototype)
	:
	GameObject(Prototype)
{
}

HRESULT Torch::InitializePrototype()
{
	return S_OK;
}

HRESULT Torch::Initialize(void* pArg)
{
	if (__super::Initialize(pArg))
		return E_FAIL;

	if (FAILED(ReadyComponents()))
		return E_FAIL;

	_vector vCurPos = transformCom->GetTransformState(Transform::STATE_POS);
	vCurPos.m128_f32[1] -= 1.25f;
	transformCom->SetTransformState(Transform::STATE_POS, vCurPos);
	transformCom->Scaling(0.1f, 0.1f, 0.1f);

	return S_OK;
}

void Torch::PriorityUpdate(_float fTimeDelta)
{
	// m_pNavMesh->Update();
}

void Torch::Update(_float fTimeDelta)
{
}

void Torch::LateUpdate(_float fTimeDelta)
{
	gameInstance->AddRenderObject(Renderer::RG_NONBLEND, this);
}

HRESULT Torch::Render()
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

HRESULT Torch::ReadyComponents()
{
	// Com_Shader
	{
		if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Shader_VtxMesh"), TEXT("Com_Shader"), reinterpret_cast<Component**>(&shaderCom))))
			return E_FAIL;
	}

	// Com_Model
	{
		if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Model_Torch"), TEXT("Com_Model"), reinterpret_cast<Component**>(&modelCom))))
			return E_FAIL;
	}

	return S_OK;
}

HRESULT Torch::BindShaderResources()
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

shared_ptr<Torch> Torch::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	auto pInst = make_shared<Torch>(pDevice, pContext);

	if (FAILED(pInst->InitializePrototype()))
	{
		SHOW_ERROR_MESSAGE("Failed to Created : CTorch");
		return nullptr;
	}

	return pInst;
}

shared_ptr<GameObject> Torch::Clone(void* pArg)
{
	auto pInst = make_shared<Torch>(*this);

	if (FAILED(pInst->Initialize(pArg)))
	{
		SHOW_ERROR_MESSAGE("Failed to Cloned : CTorch");
		return nullptr;
	}

	return pInst;
}

Torch::~Torch()
{

	shaderCom = nullptr;
	modelCom = nullptr;
}
