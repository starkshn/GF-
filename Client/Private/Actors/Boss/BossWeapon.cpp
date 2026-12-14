#include "pch.h"
#include "SphereBounds.h"
#include "BossWeapon.h"
#include "GameInstance.h"
#include "Bounding.h"
#include "CameraFree.h"

BossWeapon::BossWeapon(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:
	MonsterWeaponBase(pDevice, pContext)
{

}

BossWeapon::BossWeapon(const BossWeapon& Prototype)
	:
	MonsterWeaponBase(Prototype)
{

}

HRESULT BossWeapon::InitializePrototype()
{
	return S_OK;
}

HRESULT BossWeapon::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	if (FAILED(ReadyComponents()))
		return E_FAIL;

	return S_OK;
}

void BossWeapon::PriorityUpdate(_float fTimeDelta)
{

}

void BossWeapon::Update(_float fTimeDelta)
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

void BossWeapon::LateUpdate(_float fTimeDelta)
{
	static _float fAcc = 0.f;
	static _bool bCool = true;

	auto pObj = gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, LEVEL_BOSS, TEXT("A"));
	if (pObj)
	{
		auto pCom = static_cast<Collider*>(pObj->GetComponent(TEXT("Com_Collider")));

		if (colliderCom->Intersect(pCom))
		{
			Player* pPlayer = static_cast<Player*>(pCom->GetCollisionOwner());
			if (pPlayer)
			{
				pPlayer->SetDamage(20);

				if (bCool)
				{
					auto pCam = gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, LEVEL_BOSS, TEXT("B"));
					if (pCam)
						static_cast<CameraFree*>(pCam)->SetCameraEffectType(CameraFree::EFFECT_SHAKE);

					bCool = false;
				}
			}
		}
	}

	gameInstance->AddRenderObject(Renderer::RG_NONBLEND, this);

#ifdef _DEBUG
	// m_pGameInst->AddDebugComponent(m_pColliderCom);
#endif


	if (!bCool)
	{
		fAcc += fTimeDelta;
		if (fAcc > 3.f)
		{
			fAcc = 0.f;
			bCool = true;
		}
	}
}

HRESULT BossWeapon::Render()
{
	// m_pColliderCom->Render();

	return S_OK;
}

HRESULT BossWeapon::ReadyComponents()
{
	/* Com_Collider */
	SphereBounds::BOUND_SPHERE_DESC		ColliderDesc{};

	ColliderDesc.vCenter = _float3(0.f, 0.f, 0.f);
	ColliderDesc.fRadius = 30.f;

	if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Collider_Sphere"), TEXT("Com_Collider"), reinterpret_cast<Component**>(&colliderCom), &ColliderDesc)))
		return E_FAIL;

	return S_OK;
}

HRESULT BossWeapon::BindShaderResources()
{
	return S_OK;
}

shared_ptr<BossWeapon> BossWeapon::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	auto pInstance = make_shared<BossWeapon>(pDevice, pContext);

	if (FAILED(pInstance->InitializePrototype()))
	{
		SHOW_ERROR_MESSAGE("Failed to Created : CBossWeapon");
		return nullptr;
	}

	return pInstance;
}

shared_ptr<GameObject> BossWeapon::Clone(void* pArg)
{
	auto pInstance = make_shared<BossWeapon>(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		SHOW_ERROR_MESSAGE("Failed to Cloned : CBossWeapon");
		return nullptr;
	}

	return pInstance;
}

BossWeapon::~BossWeapon() = default;
