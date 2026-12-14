#include "pch.h"
#include "BoundingOBB.h"
#include "MonsterWeapon05.h"
#include "GameInstance.h"

MonsterWeapon05::MonsterWeapon05(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:
	MonsterWeaponBase(pDevice, pContext)
{

}

MonsterWeapon05::MonsterWeapon05(const MonsterWeapon05& Prototype)
	:
	MonsterWeaponBase(Prototype)
{

}

HRESULT MonsterWeapon05::InitializePrototype()
{
	return S_OK;
}

HRESULT MonsterWeapon05::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	if (FAILED(ReadyComponents()))
		return E_FAIL;

	return S_OK;
}

void MonsterWeapon05::PriorityUpdate(_float fTimeDelta)
{

}

void MonsterWeapon05::Update(_float fTimeDelta)
{
	_matrix     SocketMatrix = XMLoadFloat4x4(socketMatrix);

	for (_int i = 0; i < 3; ++i)
		SocketMatrix.r[i] = XMVector3Normalize(SocketMatrix.r[i]);

	transformCom->Scaling(0.1f, 0.1f, 0.1f);
	// m_pTransformCom->Rotation(XMVectorSet(0.f, 0.f, 0.f, 0.f), XMConvertToRadians(90.f));
	transformCom->SetTransformState(Transform::STATE_POS, XMVectorSet(0.0f, -0.12f, -1.f, 1.f));

	XMStoreFloat4x4(&worldMatrix, transformCom->GetWorldMatrix() * SocketMatrix * XMLoadFloat4x4(parentMatrix));


	colliderCom->Update(XMLoadFloat4x4(&worldMatrix));
}

void MonsterWeapon05::LateUpdate(_float fTimeDelta)
{
	if (colliderCom->Intersect(otherCol))
	{
		// TODO
	}

	gameInstance->AddRenderObject(Renderer::RG_NONBLEND, this);

#ifdef _DEBUG
	//m_pGameInst->AddDebugComponent(m_pColliderCom);
#endif
}

HRESULT MonsterWeapon05::Render()
{
	//m_pColliderCom->Render();

	return S_OK;
}

HRESULT MonsterWeapon05::ReadyComponents()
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

HRESULT MonsterWeapon05::BindShaderResources()
{
	return S_OK;
}

shared_ptr<MonsterWeapon05> MonsterWeapon05::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	auto pInstance = make_shared<MonsterWeapon05>(pDevice, pContext);

	if (FAILED(pInstance->InitializePrototype()))
	{
		SHOW_ERROR_MESSAGE("Failed to Created : CMonsterWeapon05");
		return nullptr;
	}

	return pInstance;
}

shared_ptr<GameObject> MonsterWeapon05::Clone(void* pArg)
{
	auto pInstance = make_shared<MonsterWeapon05>(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		SHOW_ERROR_MESSAGE("Failed to Cloned : CMonsterWeapon05");
		return nullptr;
	}

	return pInstance;
}

MonsterWeapon05::~MonsterWeapon05() = default;
