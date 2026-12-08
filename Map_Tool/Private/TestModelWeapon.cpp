#include "TestModelWeapon.h"
#include "BoundingOBB.h"
#include "Collider.h"
#include "Shader.h"

#include "GameInstance.h"
#include "TestModel.h"
#include "Model.h"

TestModelWeapon::TestModelWeapon(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:
	PartObject(pDevice, pContext)
{
}

TestModelWeapon::TestModelWeapon(const TestModelWeapon& Prototype)
	:
	PartObject(Prototype)
{
}

HRESULT TestModelWeapon::InitializePrototype()
{
	return S_OK;
}

HRESULT TestModelWeapon::Initialize(void* pArg)
{
	TESTMODELWEAPON_DESC* pDesc = static_cast<TESTMODELWEAPON_DESC*>(pArg);

	state = pDesc->pState;
	socketMatrix = pDesc->pSocketMatrix;

	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	if (FAILED(ReadyComponents()))
		return E_FAIL;

	return S_OK;
}

void TestModelWeapon::PriorityUpdate(_float fTimeDelta)
{
}

void TestModelWeapon::Update(_float fTimeDelta)
{
	_matrix     SocketMatrix = XMLoadFloat4x4(socketMatrix);

	for (_int i = 0; i < 3; ++i)
		SocketMatrix.r[i] = XMVector3Normalize(SocketMatrix.r[i]);

	transformCom->Scaling(0.1f, 0.1f, 0.1f);
	transformCom->Rotation(XMVectorSet(0.f, 1.f, 0.f, 0.f), XMConvertToRadians(90.f));
	transformCom->SetTransformState(Transform::STATE_POS, XMVectorSet(0.6f, 0.f, 0.f, 1.f));

	XMStoreFloat4x4(&worldMatrix, transformCom->GetWorldMatrix() * SocketMatrix * XMLoadFloat4x4(parentMatrix));


	colliderCom->Update(XMLoadFloat4x4(&worldMatrix));
}

void TestModelWeapon::LateUpdate(_float fTimeDelta)
{
	Collider* pOtherCollider = static_cast<Collider*>(gameInstance->GetComponent(LEVEL_TOOL, TEXT("Layer_Tool_Player"), TEXT("Com_Collider")));
	colliderCom->Intersect(pOtherCollider);

	gameInstance->AddRenderObject(Renderer::RG_NONBLEND, this);
}

HRESULT TestModelWeapon::Render()
{
	if (FAILED(BindShaderResources())) 
		return E_FAIL;

	_uint		iNumMeshes = modelCom->GetNumMeshes();
	for (_uint i = 0; i < iNumMeshes; i++)
	{
		if (FAILED(modelCom->BindMaterial(shaderCom, "g_DiffuseTexture", i, aiTextureType_DIFFUSE, 0))) return E_FAIL;
		shaderCom->Begin(0);
		modelCom->Render(i);
	}


#ifdef _DEBUG
	colliderCom->Render();
#endif

	return S_OK;
}

HRESULT TestModelWeapon::ReadyComponents()
{
	/* Com_Shader */
	if (FAILED(AddComponent(LEVEL_TOOL, TEXT("Prototype_Component_00_Shader_VtxMesh"), TEXT("Com_Shader"), reinterpret_cast<Component**>(&shaderCom))))
		return E_FAIL;

	/* Com_Model */
	if (FAILED(AddComponent(LEVEL_TOOL, TEXT("Prototype_Component_Model_ForkLift"), TEXT("Com_Model"), reinterpret_cast<Component**>(&modelCom)))) 
		return E_FAIL;


	/* Com_Collider */
	BoundingOBB::BOUND_OBB_DESC		ColliderDesc{};

	ColliderDesc.vExtents = _float3(0.6f, 1.3f, 2.f);
	ColliderDesc.vCenter = _float3(0.f, ColliderDesc.vExtents.y, 0.f);
	ColliderDesc.vRotation = _float3(XMConvertToRadians(0.f), XMConvertToRadians(0.f), XMConvertToRadians(0.f));

	if (FAILED(AddComponent(LEVEL_TOOL, TEXT("Prototype_Component_Collider_OBB"),
		TEXT("Com_Collider"), reinterpret_cast<Component**>(&colliderCom), &ColliderDesc)))
		return E_FAIL;

	return S_OK;
}

HRESULT TestModelWeapon::BindShaderResources()
{
	if (FAILED(shaderCom->BindMatrix("g_WorldMatrix", &worldMatrix))) return E_FAIL;

	_float4x4 viewMatrix = gameInstance->GetTransformMatrixFloat4x4(CameraMatrices::DTS::D3DTS_VIEW);
	_float4x4 projMatrix = gameInstance->GetTransformMatrixFloat4x4(CameraMatrices::DTS::D3DTS_PROJ);

	if (FAILED(shaderCom->BindMatrix("g_ViewMatrix", &viewMatrix))) return E_FAIL;
	if (FAILED(shaderCom->BindMatrix("g_ProjMatrix", &projMatrix))) return E_FAIL;

	const LIGHT_DESC* pLightDesc = gameInstance->GetLightDesc(0);
	if (FAILED(shaderCom->BindRawValue("g_vLightDir", &pLightDesc->vDirection, sizeof(_float4)))) return E_FAIL;
	if (FAILED(shaderCom->BindRawValue("g_vLightDiffuse", &pLightDesc->vDiffuse, sizeof(_float4)))) return E_FAIL;
	if (FAILED(shaderCom->BindRawValue("g_vLightAmbient", &pLightDesc->vAmbient, sizeof(_float4)))) return E_FAIL;
	if (FAILED(shaderCom->BindRawValue("g_vLightSpecular", &pLightDesc->vSpecular, sizeof(_float4)))) return E_FAIL;
	if (FAILED(shaderCom->BindRawValue("g_vCamPosition", gameInstance->GetCameraPosition(), sizeof(_float4)))) return E_FAIL;

	return S_OK;
}

shared_ptr<TestModelWeapon> TestModelWeapon::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	auto pInstance = make_shared<TestModelWeapon>(pDevice, pContext);

	if (FAILED(pInstance->InitializePrototype()))
	{
		SHOW_ERROR_MESSAGE("Failed to Created : CTestModelWeapon");
		return nullptr;
	}

	return pInstance;
}

shared_ptr<GameObject> TestModelWeapon::Clone(void* pArg)
{
	auto pInstance = make_shared<TestModelWeapon>(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		SHOW_ERROR_MESSAGE("Failed to Cloned : CTestModelWeapon");
		return nullptr;
	}

	return pInstance;
}

TestModelWeapon::~TestModelWeapon()
{

	shaderCom = nullptr;
	modelCom = nullptr;
}
