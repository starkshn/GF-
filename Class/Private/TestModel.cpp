#include "TestModel.h"
#include "BoundingAABB.h"
#include "Collider.h"
#include "GameInstance.h"
#include "Shader.h"
#include "Transform.h"
#include "Model.h"
#include "ColBoundingBox.h"
#include "Animation.h"

#include "TestModelWeapon.h"
#include "TestModelBody.h"

TestModel::TestModel(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:
	ContainerObject(pDevice, pContext)
{
}

TestModel::TestModel(const TestModel& Prototype)
	:
	ContainerObject(Prototype)
{
}

HRESULT TestModel::InitializePrototype()
{
	return S_OK;
}

HRESULT TestModel::Initialize(void* pArg)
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

void TestModel::PriorityUpdate(_float fTimeDelta)
{
	
}

void TestModel::Update(_float fTimeDelta)
{
	__super::Update(fTimeDelta);

	boundingBox->UpdateBounds(transformCom);
	colliderCom[COLL_AABB]->Update(transformCom->GetWorldMatrix());

}

void TestModel::LateUpdate(_float fTimeDelta)
{
	_vector vPos = transformCom->GetTransformState(Transform::STATE_POS);

	__super::LateUpdate(fTimeDelta);

	Collider* pOtherCollider = static_cast<Collider*>(gameInstance->GetComponent(LEVEL_TOOL, TEXT("Layer_Tool_Player"), TEXT("Com_Collider")));
	colliderCom[COLL_AABB]->Intersect(pOtherCollider);

	gameInstance->AddRenderObject(Renderer::RG_NONBLEND, this);
}

HRESULT TestModel::Render()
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

HRESULT TestModel::ReadyComponents()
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

HRESULT TestModel::ReadyPartObjects()
{
	TestModelBody::TESTMODELBODY_DESC TestModelBodyDesc = {};
	TestModelBodyDesc.pParentMatrix = transformCom->GetWorldMatrixPtr();
	TestModelBodyDesc.pState = &state;

	partObjects[PART_BODY] = gameInstance->CloneGameObject(LEVEL_TOOL, TEXT("Prototype_GameObject_TestModelBody"), &TestModelBodyDesc);
	if (partObjects[PART_BODY]) partObjects[PART_BODY]->SetParentObject(shared_from_this());
	if (nullptr == partObjects[PART_BODY]) return E_FAIL;


	TestModelWeapon::TESTMODELWEAPON_DESC TestModelWeaponDesc = {};
	TestModelWeaponDesc.pParentMatrix = transformCom->GetWorldMatrixPtr();
	TestModelWeaponDesc.pState = &state;
	TestModelWeaponDesc.pSocketMatrix = static_cast<TestModelBody*>(partObjects[PART_BODY].get())->GetBoneCombiedMatrix("SWORD");

	partObjects[PART_WEAPON] = gameInstance->CloneGameObject(LEVEL_TOOL, TEXT("Prototype_GameObject_TestModelWeapon"), &TestModelWeaponDesc);
	if (partObjects[PART_WEAPON]) partObjects[PART_WEAPON]->SetParentObject(shared_from_this());
	if (nullptr == partObjects[PART_WEAPON]) return E_FAIL;

	return S_OK;
}



shared_ptr<TestModel> TestModel::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	auto pInst = make_shared<TestModel>(pDevice, pContext);

	if (FAILED(pInst->InitializePrototype()))
	{
		SHOW_ERROR_MESSAGE("Failed to Created : CTestModel");
		return nullptr;
	}

	return pInst;
}

shared_ptr<GameObject> TestModel::Clone(void* pArg)
{
	auto pInst = make_shared<TestModel>(*this);

	if (FAILED(pInst->Initialize(pArg)))
	{
		SHOW_ERROR_MESSAGE("Failed to Cloned : CTestModel");
		return nullptr;
	}

	return pInst;
}

TestModel::~TestModel() = default;
