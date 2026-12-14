#include "pch.h"
#include "BoundingOBB.h"
#include "MonsterWeapon06.h"
#include "GameInstance.h"
#include "GameObject.h"

MonsterWeapon06::MonsterWeapon06(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:
	MonsterWeaponBase(pDevice, pContext)
{

}

MonsterWeapon06::MonsterWeapon06(const MonsterWeapon06& Prototype)
	:
	MonsterWeaponBase(Prototype)
{

}

HRESULT MonsterWeapon06::InitializePrototype()
{
	return S_OK;
}

HRESULT MonsterWeapon06::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	if (FAILED(ReadyComponents()))
		return E_FAIL;

	return S_OK;
}

void MonsterWeapon06::PriorityUpdate(_float fTimeDelta)
{

}

void MonsterWeapon06::Update(_float fTimeDelta)
{
	_matrix     SocketMatrix = XMLoadFloat4x4(socketMatrix);

	for (_int i = 0; i < 3; ++i)
		SocketMatrix.r[i] = XMVector3Normalize(SocketMatrix.r[i]);

	transformCom->Scaling(0.1f, 0.1f, 0.1f);
	// m_pTransformCom->Rotation(XMVectorSet(0.f, 0.f, 0.f, 0.f), XMConvertToRadians(90.f));
	transformCom->SetTransformState(Transform::STATE_POS, XMVectorSet(0.0f, -0.15f, -2.0f, 1.f));

	XMStoreFloat4x4(&worldMatrix, transformCom->GetWorldMatrix() * SocketMatrix * XMLoadFloat4x4(parentMatrix));


	colliderCom->Update(XMLoadFloat4x4(&worldMatrix));
}

void MonsterWeapon06::LateUpdate(_float fTimeDelta)
{
	if (colliderCom->Intersect(otherCol))
	{
		auto pOwner = otherCol->GetCollisionOwner();
		if (pOwner)
		{
			if ("Player" == pOwner->GetObjectTag())
			{
				auto pPlayer = static_cast<Player*>(pOwner);
				pPlayer->SetDamage(10);
			}
		}
	}

	gameInstance->AddRenderObject(Renderer::RG_NONBLEND, this);

#ifdef _DEBUG
	//m_pGameInst->AddDebugComponent(m_pColliderCom);
#endif
}

HRESULT MonsterWeapon06::Render()
{
	//m_pColliderCom->Render();

	return S_OK;
}

HRESULT MonsterWeapon06::ReadyComponents()
{
	/* Com_Collider */
	BoundingOBB::BOUND_OBB_DESC		ColliderDesc{};

	ColliderDesc.vExtents = _float3(0.6f, 1.3f, 8.f);
	ColliderDesc.vCenter = _float3(0.f, ColliderDesc.vExtents.y, 0.f);
	ColliderDesc.vRotation = _float3(XMConvertToRadians(0.f), XMConvertToRadians(0.f), XMConvertToRadians(0.f));

	if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Collider_OBB"),
		TEXT("Com_Collider"), reinterpret_cast<Component**>(&colliderCom), &ColliderDesc)))
		return E_FAIL;

	return S_OK;
}

HRESULT MonsterWeapon06::BindShaderResources()
{
	return S_OK;
}

shared_ptr<MonsterWeapon06> MonsterWeapon06::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	auto pInstance = make_shared<MonsterWeapon06>(pDevice, pContext);

	if (FAILED(pInstance->InitializePrototype()))
	{
		SHOW_ERROR_MESSAGE("Failed to Created : CMonsterWeapon06");
		return nullptr;
	}

	return pInstance;
}

shared_ptr<GameObject> MonsterWeapon06::Clone(void* pArg)
{
	auto pInstance = make_shared<MonsterWeapon06>(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		SHOW_ERROR_MESSAGE("Failed to Cloned : CMonsterWeapon06");
		return nullptr;
	}

	return pInstance;
}

MonsterWeapon06::~MonsterWeapon06() = default;
