#include "pch.h"
#include "BoundingOBB.h"
#include "MonsterWeapon01.h"
#include "GameInstance.h"


MonsterWeapon01::MonsterWeapon01(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:
	MonsterWeaponBase(pDevice, pContext)
{

}

MonsterWeapon01::MonsterWeapon01(const MonsterWeapon01& Prototype)
	:
	MonsterWeaponBase(Prototype)
{

}

HRESULT MonsterWeapon01::InitializePrototype()
{
	return S_OK;
}

HRESULT MonsterWeapon01::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	if (FAILED(ReadyComponents()))
		return E_FAIL;

	return S_OK;
}

void MonsterWeapon01::PriorityUpdate(_float fTimeDelta)
{

}

void MonsterWeapon01::Update(_float fTimeDelta)
{
	_matrix     SocketMatrix = XMLoadFloat4x4(socketMatrix);

	for (_int i = 0; i < 3; ++i)
		SocketMatrix.r[i] = XMVector3Normalize(SocketMatrix.r[i]);

	transformCom->Scaling(0.1f, 0.1f, 0.1f);
	transformCom->SetTransformState(Transform::STATE_POS, XMVectorSet(0.0f, -0.12f, -1.f, 1.f));
	XMStoreFloat4x4(&worldMatrix, transformCom->GetWorldMatrix() * SocketMatrix * XMLoadFloat4x4(parentMatrix));

	// Col Update
	colliderCom->Update(XMLoadFloat4x4(&worldMatrix));

}

void MonsterWeapon01::LateUpdate(_float fTimeDelta)
{
	if (colliderCom->Intersect(otherCol))
	{
		// TODO
	}

	gameInstance->AddRenderObject(Renderer::RG_NONBLEND, this);

#ifdef _DEBUG
	gameInstance->AddDebugComponent(colliderCom);
#endif
}

HRESULT MonsterWeapon01::Render()
{
	// m_pColliderCom->Render();
	return S_OK;
}

HRESULT MonsterWeapon01::ReadyComponents()
{
	/* Com_Collider */
	BoundingOBB::BOUND_OBB_DESC		ColliderDesc{};

	ColliderDesc.vExtents = _float3(0.6f, 1.3f, 5.f);
	ColliderDesc.vCenter = _float3(0.f, ColliderDesc.vExtents.y, 0.f);
	ColliderDesc.vRotation = _float3(XMConvertToRadians(0.f), XMConvertToRadians(0.f), XMConvertToRadians(0.f));

	if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Collider_OBB"),
		TEXT("Com_Collider"), reinterpret_cast<Component**>(&colliderCom), &ColliderDesc)))
		return E_FAIL;

	return S_OK;
}

HRESULT MonsterWeapon01::BindShaderResources()
{
	return S_OK;
}

shared_ptr<MonsterWeapon01> MonsterWeapon01::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	auto pInstance = make_shared<MonsterWeapon01>(pDevice, pContext);

	if (FAILED(pInstance->InitializePrototype()))
	{
		SHOW_ERROR_MESSAGE("Failed to Created : CMonsterWeapon01");
		return nullptr;
	}

	return pInstance;
}

shared_ptr<GameObject> MonsterWeapon01::Clone(void* pArg)
{
	auto pInstance = make_shared<MonsterWeapon01>(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		SHOW_ERROR_MESSAGE("Failed to Cloned : CMonsterWeapon01");
		return nullptr;
	}

	return pInstance;
}

MonsterWeapon01::~MonsterWeapon01() = default;
