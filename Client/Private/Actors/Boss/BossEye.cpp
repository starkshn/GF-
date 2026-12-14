#include "pch.h"
#include "SphereBounds.h"
#include "BossEye.h"
#include "GameInstance.h"
#include "Bounding.h"

BossEye::BossEye(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:
	MonsterWeaponBase(pDevice, pContext)
{

}

BossEye::BossEye(const BossEye& Prototype)
	:
	MonsterWeaponBase(Prototype)
{

}

HRESULT BossEye::InitializePrototype()
{
	return S_OK;
}

HRESULT BossEye::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	if (FAILED(ReadyComponents()))
		return E_FAIL;

	return S_OK;
}

void BossEye::PriorityUpdate(_float fTimeDelta)
{

}

void BossEye::Update(_float fTimeDelta)
{
	_matrix     SocketMatrix = XMLoadFloat4x4(socketMatrix);

	for (_int i = 0; i < 3; ++i)
		SocketMatrix.r[i] = XMVector3Normalize(SocketMatrix.r[i]);

	transformCom->Scaling(0.3f, 0.3f, 0.3f);
	transformCom->SetTransformState(Transform::STATE_POS, XMVectorSet(0.0f, 0.f, 0.f, 1.f));
	XMStoreFloat4x4(&worldMatrix, transformCom->GetWorldMatrix() * SocketMatrix * XMLoadFloat4x4(parentMatrix));
	colliderCom->Update(XMLoadFloat4x4(&worldMatrix));

	// Update Boss Rock World Pos
	transformCom->SetTransformState(Transform::STATE_POS, XMVectorSet(1.5f, 3.5f, 0.f, 1.f));
	XMStoreFloat4x4(&bossHandMatrix, transformCom->GetWorldMatrix() * SocketMatrix * XMLoadFloat4x4(parentMatrix));

	// Update Boss Smash World Pos
	transformCom->SetTransformState(Transform::STATE_POS, XMVectorSet(1.5f, 3.5f, 0.f, 1.f));
	XMStoreFloat4x4(&bossSmashMatrix, transformCom->GetWorldMatrix() * SocketMatrix * XMLoadFloat4x4(parentMatrix));
}

void BossEye::LateUpdate(_float fTimeDelta)
{
	gameInstance->AddRenderObject(Renderer::RG_NONBLEND, this);

#ifdef _DEBUG
	// m_pGameInst->AddDebugComponent(m_pColliderCom);
#endif
}

HRESULT BossEye::Render()
{
	// m_pColliderCom->Render();

	return S_OK;
}

HRESULT BossEye::ReadyComponents()
{
	/* Com_Collider */
	SphereBounds::BOUND_SPHERE_DESC		ColliderDesc{};

	ColliderDesc.vCenter = _float3(0.f, 0.f, 0.f);
	ColliderDesc.fRadius = 5.f;

	if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Collider_Sphere"), TEXT("Com_Collider"), reinterpret_cast<Component**>(&colliderCom), &ColliderDesc)))
		return E_FAIL;

	return S_OK;
}

HRESULT BossEye::BindShaderResources()
{
	return S_OK;
}

shared_ptr<BossEye> BossEye::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	auto pInstance = make_shared<BossEye>(pDevice, pContext);

	if (FAILED(pInstance->InitializePrototype()))
	{
		SHOW_ERROR_MESSAGE("Failed to Created : CBossEye");
		return nullptr;
	}

	return pInstance;
}

shared_ptr<GameObject> BossEye::Clone(void* pArg)
{
	auto pInstance = make_shared<BossEye>(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		SHOW_ERROR_MESSAGE("Failed to Cloned : CBossEye");
		return nullptr;
	}

	return pInstance;
}

BossEye::~BossEye() = default;
