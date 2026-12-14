#include "pch.h"
#include "ToonSphere.h"
#include "GameInstance.h"
#include "Shader.h"
#include "Transform.h"
#include "Model.h"

namespace Client
{
	ToonSphere::ToonSphere(ID3D11Device* device, ID3D11DeviceContext* deviceContext)
		: GameObject(device, deviceContext)
	{
	}

	ToonSphere::ToonSphere(const ToonSphere& prototype)
		: GameObject(prototype)
	{
	}

	shared_ptr<ToonSphere> ToonSphere::Create(ID3D11Device* device, ID3D11DeviceContext* deviceContext)
	{
		return make_shared<ToonSphere>(device, deviceContext);
	}

	shared_ptr<GameObject> ToonSphere::Clone(void* arg)
	{
		auto sphere = make_shared<ToonSphere>(*this);
		if (FAILED(sphere->Initialize(arg)))
			return nullptr;
		return sphere;
	}

	HRESULT ToonSphere::Initialize(void* arg)
	{
		if (FAILED(GameObject::Initialize(arg)))
			return E_FAIL;
		return ReadyComponents();
	}

	void ToonSphere::LateUpdate(_float timeDelta)
	{
		gameInstance->AddRenderObject(Renderer::RG_NONBLEND, this);
	}

	HRESULT ToonSphere::Render()
	{
		if (FAILED(BindShaderResources()))
			return E_FAIL;
		for (_uint i = 0; i < modelCom->GetNumMeshes(); ++i)
		{
			if (FAILED(modelCom->BindMaterial(shaderCom, "g_DiffuseTexture", i, aiTextureType_DIFFUSE, 0)))
				return E_FAIL;
			if (FAILED(shaderCom->ApplyPass(StaticMeshPass::GBuffer)))
				return E_FAIL;
			if (FAILED(modelCom->Render(i)))
				return E_FAIL;
		}
		return S_OK;
	}

	HRESULT ToonSphere::ReadyComponents()
	{
		if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Shader_VtxMesh"), TEXT("Com_Shader"), reinterpret_cast<Component**>(&shaderCom))))
			return E_FAIL;
		if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Model_ToonSphere"), TEXT("Com_Model"), reinterpret_cast<Component**>(&modelCom))))
			return E_FAIL;
		return S_OK;
	}

	HRESULT ToonSphere::BindShaderResources()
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
}
