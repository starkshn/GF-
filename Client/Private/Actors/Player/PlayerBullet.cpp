#include "pch.h"
#include "SphereBounds.h"
#include "PlayerBullet.h"
#include "GameInstance.h"


PlayerBullet::PlayerBullet(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:
	Bullet(pDevice, pContext)
{

}

PlayerBullet::PlayerBullet(const PlayerBullet& Prototype)
	:
	Bullet(Prototype)
{

}

HRESULT PlayerBullet::InitializePrototype()
{
	return S_OK;
}

HRESULT PlayerBullet::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	if (FAILED(ReadyComponents()))
		return E_FAIL;

	return S_OK;
}

void PlayerBullet::PriorityUpdate(_float fTimeDelta)
{

}

void PlayerBullet::Update(_float fTimeDelta)
{
	if (fire)
	{
		if (MoveProjectile(fTimeDelta))
		{

		}
	}
	
	colliderCom->Update(transformCom->GetWorldMatrix());
}

void PlayerBullet::LateUpdate(_float fTimeDelta)
{
	gameInstance->AddRenderObject(Renderer::RG_NONBLEND, this);
	CheckColWall();
	CheckColMonster();
}

HRESULT PlayerBullet::Render()
{
	// m_pColliderCom->Render();
	return S_OK;
}

HRESULT PlayerBullet::ReadyComponents()
{
	/* Com_Collider */
	SphereBounds::BOUND_SPHERE_DESC		ColliderDesc{};
	ColliderDesc.vCenter = _float3(0.f, 0.f, 0.f);
	ColliderDesc.fRadius = 0.15f;

	if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Collider_Sphere"), TEXT("Com_Collider"), reinterpret_cast<Component**>(&colliderCom), &ColliderDesc)))
		return E_FAIL;

	return S_OK;
}

HRESULT PlayerBullet::BindShaderResources()
{
	return S_OK;
}

shared_ptr<PlayerBullet> PlayerBullet::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	auto pInstance = make_shared<PlayerBullet>(pDevice, pContext);

	if (FAILED(pInstance->InitializePrototype()))
	{
		SHOW_ERROR_MESSAGE("Failed to Created : CPlayerBullet");
		return nullptr;
	}

	return pInstance;
}

shared_ptr<GameObject> PlayerBullet::Clone(void* pArg)
{
	auto pInstance = make_shared<PlayerBullet>(*this);

	if (FAILED(pInstance->Initialize(pArg)))	
	{
		SHOW_ERROR_MESSAGE("Failed to Cloned : CPlayerBullet");
		return nullptr;
	}

	return pInstance;
}

PlayerBullet::~PlayerBullet() = default;
