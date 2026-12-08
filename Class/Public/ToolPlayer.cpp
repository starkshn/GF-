#include "ToolPlayer.h"
#include "BoundingAABB.h"
#include "Collider.h"
#include "GameInstance.h"
#include "Shader.h"
#include "Transform.h"
#include "Model.h"
#include "ColBoundingBox.h"
#include "Animation.h"
#include "ToolPlayerBody.h"
#include "ToolPlayerWeapon.h"

ToolPlayer::ToolPlayer(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:
	ContainerObject(pDevice, pContext)
{
}

ToolPlayer::ToolPlayer(const ToolPlayer& Prototype)
	:
	ContainerObject(Prototype)
{
}

HRESULT ToolPlayer::InitializePrototype()
{
	return S_OK;
}

HRESULT ToolPlayer::Initialize(void* pArg)
{
	CONTAINER_OBJECT_DESC Desc = {};
	Desc.iNumPartObjects = PART_END;
	Desc.fSpeedPerSec = 10.f;
	Desc.fRotSpeedPerSec = XMConvertToRadians(90.f);

	if (FAILED(__super::Initialize(&Desc)))
		return E_FAIL;

	if (FAILED(ReadyComponents()))
		return E_FAIL;

	if (FAILED(ReadyPartObjects()))
		return E_FAIL;


	transformCom->SetTransformState(Transform::STATE_POS, XMVectorSet(gameInstance->ComputeRandom(0.f, 10.f), 0.f, gameInstance->ComputeRandom(0.f, 10.f), 1.f));

	return S_OK;
}

void ToolPlayer::PriorityUpdate(_float fTimeDelta)
{

}

void ToolPlayer::Update(_float fTimeDelta)
{
	__super::Update(fTimeDelta);

	if (gameInstance->MouseDown(MOUSE_KEY::LB))
	{
		_float4 vPickingPos;
		if (gameInstance->IsPicked(&vPickingPos))
		{
			transformCom->SetTransformState(Transform::STATE_POS, XMLoadFloat4(&vPickingPos));
		}
	}

	if (gameInstance->KeyPressing(KEY::W))
	{
		transformCom->GoFoward(fTimeDelta);
	}

	if (gameInstance->KeyPressing(KEY::S))
	{
		transformCom->GoBackward(fTimeDelta);
	}

	if (gameInstance->KeyPressing(KEY::A))
	{
		transformCom->GoLeft(fTimeDelta);
	}

	if (gameInstance->KeyPressing(KEY::D))
	{
		transformCom->GoRight(fTimeDelta);
	}

	


	boundingBox->UpdateBounds(transformCom);
	colliderCom[COLL_AABB]->Update(transformCom->GetWorldMatrix());
}

void ToolPlayer::LateUpdate(_float fTimeDelta)
{
	__super::LateUpdate(fTimeDelta);

	Collider* pOtherCollider = static_cast<Collider*>(gameInstance->GetComponent(LEVEL_TOOL, TEXT("Layer_Tool_Player"), TEXT("Com_Collider")));
	colliderCom[COLL_AABB]->Intersect(pOtherCollider);

	gameInstance->AddRenderObject(Renderer::RG_NONPICKING, this);
	// m_pGameInst->AddRenderObject(CRenderer::RG_NONPICKING, this);

#ifdef _DEBUG
	gameInstance->AddDebugComponent(colliderCom[COLL_AABB]);
#endif

	// 후처리 지형 타기
	/*_vector		vWorldPos = m_pTransformCom->GetTransformState(CTransform::STATE_POS);
	m_pTransformCom->SetTransformState(CTransform::STATE_POS, XMVectorSetY(vWorldPos, m_pGameInst->ComputeHeight(vWorldPos)));*/
}

HRESULT ToolPlayer::Render()
{
	// 바운딩 박스 렌더
	{
		_float4x4 viewMatrix = gameInstance->GetTransformMatrixFloat4x4(CameraMatrices::DTS::D3DTS_VIEW);
		_float4x4 projMatrix = gameInstance->GetTransformMatrixFloat4x4(CameraMatrices::DTS::D3DTS_PROJ);

		if (FAILED(boundingBox->DrawBounds(transformCom, XMLoadFloat4x4(&viewMatrix), XMLoadFloat4x4(&projMatrix))))
			return E_FAIL;
	}

#ifdef _DEBUG
	colliderCom[COLL_AABB]->Render();
#endif

	return S_OK;
}

HRESULT ToolPlayer::ReadyComponents()
{
	// Com_BoudingBox
	{
		if (FAILED(AddComponent(LEVEL_TOOL, TEXT("Prototype_Component_BoundingBox"), TEXT("Com_BoundingBox"), reinterpret_cast<Component**>(&boundingBox))))
			return E_FAIL;
	}

	{
		/* Com_Collider */
		BoundingAABB::BOUND_AABB_DESC		ColliderDesc{};
		ColliderDesc.vExtents = _float3(0.3f, 0.7f, 0.3f);
		ColliderDesc.vCenter = _float3(0.f, ColliderDesc.vExtents.y, 0.f);

		if (FAILED(AddComponent(LEVEL_TOOL, TEXT("Prototype_Component_Collider_AABB"),
			TEXT("Com_Collider"), reinterpret_cast<Component**>(&colliderCom[COLL_AABB]), &ColliderDesc)))
			return E_FAIL;

		return S_OK;
	}

	return S_OK;
}

HRESULT ToolPlayer::ReadyPartObjects()
{
	ToolPlayerBody::TOOL_PLAYER_BODY_DESC BodyDesc = {};
	BodyDesc.pParentMatrix = transformCom->GetWorldMatrixPtr();
	BodyDesc.pState = &state;

	partObjects[PART_BODY] = gameInstance->CloneGameObject(LEVEL_TOOL, TEXT("Prototype_GameObject_ToolPlayerBody"), &BodyDesc);
	if (partObjects[PART_BODY]) partObjects[PART_BODY]->SetParentObject(shared_from_this());
	if (nullptr == partObjects[PART_BODY]) return E_FAIL;


	ToolPlayerWeapon::TOOL_PLAYER_WEAPON_DESC	WeaponDesc = {};
	WeaponDesc.pParentMatrix = transformCom->GetWorldMatrixPtr();
	WeaponDesc.pState = &state;
	WeaponDesc.pSocketMatrix = static_cast<ToolPlayerBody*>(partObjects[PART_BODY].get())->GetBoneCombiedMatrix("SWORD");

	partObjects[PART_WEAPON] = gameInstance->CloneGameObject(LEVEL_TOOL, TEXT("Prototype_GameObject_ToolPlayerWeapon"), &WeaponDesc);
	if (partObjects[PART_WEAPON]) partObjects[PART_WEAPON]->SetParentObject(shared_from_this());
	if (nullptr == partObjects[PART_WEAPON]) return E_FAIL;

	return S_OK;
}


shared_ptr<ToolPlayer> ToolPlayer::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	auto pInst = make_shared<ToolPlayer>(pDevice, pContext);

	if (FAILED(pInst->InitializePrototype()))
	{
		SHOW_ERROR_MESSAGE("Failed to Created : CTool_Player");
		return nullptr;
	}

	return pInst;
}

shared_ptr<GameObject> ToolPlayer::Clone(void* pArg)
{
	auto pInst = make_shared<ToolPlayer>(*this);

	if (FAILED(pInst->Initialize(pArg)))
	{
		SHOW_ERROR_MESSAGE("Failed to Cloned : CTool_Player");
		return nullptr;
	}

	return pInst;
}

ToolPlayer::~ToolPlayer() = default;
