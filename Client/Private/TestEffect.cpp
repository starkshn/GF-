#include "pch.h"
#include "TestEffect.h"
#include "GameInstance.h"
#include "Shader.h"
#include "Transform.h"
#include "Model.h"
#include "Texture.h"

TestEffect::TestEffect(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:
	GameObject(pDevice, pContext)
{
}

TestEffect::TestEffect(const TestEffect& Prototype)
	:
	GameObject(Prototype)
{
}

HRESULT TestEffect::InitializePrototype()
{
	return S_OK;
}

HRESULT TestEffect::Initialize(void* pArg)
{
	if (__super::Initialize(pArg))
		return E_FAIL;

	if (FAILED(ReadyComponents()))
		return E_FAIL;


	return S_OK;
}

void TestEffect::PriorityUpdate(_float fTimeDelta)
{

}

void TestEffect::Update(_float fTimeDelta)
{
	transformCom->SetTransformState(Transform::STATE_POS, _vector{ 0.f, 2.f, 2.f, 1.f });
	transformCom->Scaling(3.f, 3.f, 3.f);


	accLifeTime += fTimeDelta;
	if (accLifeTime >= maxLifeTime)
	{
		accLifeTime = 0.f;
	}
}

void TestEffect::LateUpdate(_float fTimeDelta)
{
	gameInstance->AddRenderObject(Renderer::RG_NONBLEND, this);
}

HRESULT TestEffect::Render()
{
	if (FAILED(BindShaderResources()))
		return E_FAIL;

	_uint		iNumMeshes = modelCom->GetNumMeshes();

	for (_uint i = 0; i < iNumMeshes; ++i)
	{
		// i 번째에 해당하는 텍스쳐를 Bind 해준다.
		// if (FAILED(m_pModelCom->BindMaterial(m_pShaderCom, "g_DiffuseTexture", i, aiTextureType_DIFFUSE, 0)))
		// 	return E_FAIL;

		// 0 default, 1 wireframe
		shaderCom->ApplyPass(StaticMeshPass::AlphaThreshold);

		modelCom->Render(i);
	}

	return S_OK;
}

HRESULT TestEffect::ReadyComponents()
{
	// Com_Shader
	{
		if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Shader_VtxMesh"), TEXT("Com_Shader"), reinterpret_cast<Component**>(&shaderCom))))
			return E_FAIL;
	}

	// Com_Model
	{
		if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Model_EffectSphere"), TEXT("Com_Model"), reinterpret_cast<Component**>(&modelCom))))
			return E_FAIL;
	}


	if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_Effect_Test"), TEXT("Com_Texture"), reinterpret_cast<Component**>(&textureCom))))
		return E_FAIL;

	if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_Effect_TestEffectColor"), TEXT("Com_Texture_Color"), reinterpret_cast<Component**>(&textureColorCom))))
		return E_FAIL;
	


	return S_OK;
}

HRESULT TestEffect::BindShaderResources()
{
	if (FAILED(transformCom->BindShaderResource(shaderCom, "g_WorldMatrix")))
		return E_FAIL;

	_float4x4 viewMatrix = gameInstance->GetTransformMatrixFloat4x4(CameraMatrices::DTS::D3DTS_VIEW);
	_float4x4 projMatrix = gameInstance->GetTransformMatrixFloat4x4(CameraMatrices::DTS::D3DTS_PROJ);

	if (FAILED(shaderCom->BindMatrix("g_ViewMatrix", &viewMatrix)))
		return E_FAIL;

	if (FAILED(shaderCom->BindMatrix("g_ProjMatrix", &projMatrix)))
		return E_FAIL;

	if (FAILED(textureCom->BindShaderResource(shaderCom, "g_ColorTexture")))
		return E_FAIL;

	if (FAILED(shaderCom->BindRawValue("g_MaxLifeTime", &maxLifeTime, sizeof _float)))
		return E_FAIL;

	if (FAILED(shaderCom->BindRawValue("g_CurLifeTime", &accLifeTime, sizeof _float)))
		return E_FAIL;

	if (FAILED(textureColorCom->BindShaderResource(shaderCom, "g_ColorTestTexture")))
		return E_FAIL;

	return S_OK;
}

TestEffect* TestEffect::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	TestEffect* pInst = new TestEffect(pDevice, pContext);

	if (FAILED(pInst->InitializePrototype()))
	{
		SHOW_ERROR_MESSAGE("Failed to Created : CTestEffect");
		SafeRelease(pInst);
	}

	return pInst;
}

GameObject* TestEffect::Clone(void* pArg)
{
	TestEffect* pInst = new TestEffect(*this);

	if (FAILED(pInst->Initialize(pArg)))
	{
		SHOW_ERROR_MESSAGE("Failed to Cloned : CTestEffect");
		SafeRelease(pInst);
	}

	return pInst;
}

void TestEffect::Free()
{
	__super::Free();

	SafeRelease(shaderCom);
	SafeRelease(modelCom);
}
