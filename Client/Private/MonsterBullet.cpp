#include "pch.h"
#include "SphereBounds.h"
#include "MonsterBullet.h"
#include "GameInstance.h"


MonsterBullet::MonsterBullet(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:
	Bullet(pDevice, pContext)
{

}

MonsterBullet::MonsterBullet(const MonsterBullet& Prototype)
	:
	Bullet(Prototype)
{

}

HRESULT MonsterBullet::InitializePrototype()
{
	return S_OK;
}

HRESULT MonsterBullet::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	if (FAILED(ReadyComponents()))
		return E_FAIL;

	return S_OK;
}

void MonsterBullet::PriorityUpdate(_float fTimeDelta)
{

}

void MonsterBullet::Update(_float fTimeDelta)
{
	if (fire)
	{
		if (MoveProjectile(fTimeDelta))
		{
			
		}
	}

	colliderCom->Update(transformCom->GetWorldMatrix());
}

void MonsterBullet::LateUpdate(_float fTimeDelta)
{
	gameInstance->AddRenderObject(Renderer::RG_NONBLEND, this);
	CheckColWall();
	CheckColPlayer();
}

HRESULT MonsterBullet::Render()
{
#ifdef _DEBUG
	colliderCom->Render();
#endif
	return S_OK;
}

HRESULT MonsterBullet::ReadyComponents()
{
	/* Com_Collider */
	SphereBounds::BOUND_SPHERE_DESC		ColliderDesc{};
	ColliderDesc.vCenter = _float3(0.f, 0.f, 0.f);
	ColliderDesc.fRadius = 0.15f;

	if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Collider_Sphere"), TEXT("Com_Collider"), reinterpret_cast<Component**>(&colliderCom), &ColliderDesc)))
		return E_FAIL;

	return S_OK;
}

HRESULT MonsterBullet::BindShaderResources()
{
	return S_OK;
}

shared_ptr<MonsterBullet> MonsterBullet::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	auto pInstance = make_shared<MonsterBullet>(pDevice, pContext);

	if (FAILED(pInstance->InitializePrototype()))
	{
		SHOW_ERROR_MESSAGE("Failed to Created : CMonsterBullet");
		return nullptr;
	}

	return pInstance;
}

shared_ptr<GameObject> MonsterBullet::Clone(void* pArg)
{
	auto pInstance = make_shared<MonsterBullet>(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		SHOW_ERROR_MESSAGE("Failed to Cloned : CMonsterBullet");
		return nullptr;
	}

	return pInstance;
}

MonsterBullet::~MonsterBullet() = default;
