#include "ToolPlayerWeapon.h"
#include "BoundingOBB.h"
#include "Collider.h"
#include "Shader.h"
#include "GameInstance.h"
#include "TestModel.h"
#include "Model.h"

ToolPlayerWeapon::ToolPlayerWeapon(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:
	PartObject(pDevice, pContext)
{
}

ToolPlayerWeapon::ToolPlayerWeapon(const ToolPlayerWeapon& Prototype)
	:
	PartObject(Prototype)
{
}

HRESULT ToolPlayerWeapon::InitializePrototype()
{
	return S_OK;
}

HRESULT ToolPlayerWeapon::Initialize(void* pArg)
{
	TOOL_PLAYER_WEAPON_DESC* pDesc = static_cast<TOOL_PLAYER_WEAPON_DESC*>(pArg);

	state = pDesc->pState;
	socketMatrix = pDesc->pSocketMatrix;

	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	if (FAILED(ReadyComponents()))
		return E_FAIL;

	return S_OK;
}

void ToolPlayerWeapon::PriorityUpdate(_float fTimeDelta)
{
}

void ToolPlayerWeapon::Update(_float fTimeDelta)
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

void ToolPlayerWeapon::LateUpdate(_float fTimeDelta)
{
	Collider* pOtherCollider = static_cast<Collider*>(gameInstance->GetComponent(LEVEL_TOOL, TEXT("Layer_Tool_Player"), TEXT("Com_Collider")));
	colliderCom->Intersect(pOtherCollider);

	gameInstance->AddRenderObject(Renderer::RG_NONPICKING, this);
	gameInstance->AddRenderObject(Renderer::RG_SHADOW, this);

#ifdef _DEBUG
	gameInstance->AddDebugComponent(colliderCom);
#endif
}

HRESULT ToolPlayerWeapon::Render()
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

HRESULT ToolPlayerWeapon::RenderShadow()
{
	if (FAILED(shaderCom->BindMatrix("g_WorldMatrix", &worldMatrix)))
		return E_FAIL;

	if (FAILED(shaderCom->BindMatrix("g_ViewMatrix", gameInstance->GetShadowTransform(Shadow::D3DTS_VIEW))))
		return E_FAIL;

	if (FAILED(shaderCom->BindMatrix("g_ProjMatrix", gameInstance->GetShadowTransform(Shadow::D3DTS_PROJ))))
		return E_FAIL;

	_uint		iNumMeshes = modelCom->GetNumMeshes();

	for (size_t i = 0; i < iNumMeshes; i++)
	{
		if (FAILED(modelCom->BindMaterial(shaderCom, "g_DiffuseTexture", i, aiTextureType_DIFFUSE, 0)))
			return E_FAIL;
		if (FAILED(modelCom->BindBoneMatrices(shaderCom, "g_BoneMatrices", i)))
			return E_FAIL;

		shaderCom->Begin(2);
		modelCom->Render(i);
	}


	return S_OK;
}

HRESULT ToolPlayerWeapon::ReadyComponents()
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

HRESULT ToolPlayerWeapon::BindShaderResources()
{
	if (FAILED(shaderCom->BindMatrix("g_WorldMatrix", &worldMatrix))) return E_FAIL;

	_float4x4 viewMatrix = gameInstance->GetTransformMatrixFloat4x4(CameraMatrices::DTS::D3DTS_VIEW);
	_float4x4 projMatrix = gameInstance->GetTransformMatrixFloat4x4(CameraMatrices::DTS::D3DTS_PROJ);

	if (FAILED(shaderCom->BindMatrix("g_ViewMatrix", &viewMatrix))) return E_FAIL;
	if (FAILED(shaderCom->BindMatrix("g_ProjMatrix", &projMatrix))) return E_FAIL;

	return S_OK;
}

shared_ptr<ToolPlayerWeapon> ToolPlayerWeapon::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	auto pInstance = make_shared<ToolPlayerWeapon>(pDevice, pContext);

	if (FAILED(pInstance->InitializePrototype()))
	{
		SHOW_ERROR_MESSAGE("Failed to Created : CToolPlayerWeapon");
		return nullptr;
	}

	return pInstance;
}

shared_ptr<GameObject> ToolPlayerWeapon::Clone(void* pArg)
{
	auto pInstance = make_shared<ToolPlayerWeapon>(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		SHOW_ERROR_MESSAGE("Failed to Cloned : CToolPlayerWeapon");
		return nullptr;
	}

	return pInstance;
}

ToolPlayerWeapon::~ToolPlayerWeapon()
{

	shaderCom = nullptr;
	modelCom = nullptr;
}
