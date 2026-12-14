#include "pch.h"
#include "Bullet.h"

Bullet::Bullet(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:
	Projectile(pDevice, pContext)
{
}

Bullet::Bullet(const Bullet& Prototype)
	:
	Projectile(Prototype)
{
}

HRESULT Bullet::InitializePrototype()
{
	return S_OK;
}

HRESULT Bullet::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	return S_OK;
}

void Bullet::PriorityUpdate(_float fTimeDelta)
{

}

void Bullet::Update(_float fTimeDelta)
{

}

void Bullet::LateUpdate(_float fTimeDelta)
{

}

HRESULT Bullet::Render()
{
	return S_OK;
}

HRESULT Bullet::ReadyComponents()
{
	return S_OK;
}

HRESULT Bullet::BindShaderResources()
{
	return S_OK;
}

shared_ptr<Bullet> Bullet::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	auto pInstance = make_shared<Bullet>(pDevice, pContext);

	if (FAILED(pInstance->InitializePrototype()))
	{
		SHOW_ERROR_MESSAGE("Failed to Created : CBullet");
		return nullptr;
	}

	return pInstance;
}

shared_ptr<GameObject> Bullet::Clone(void* pArg)
{
	auto pInstance = make_shared<Bullet>(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		SHOW_ERROR_MESSAGE("Failed to Cloned : CBullet");
		return nullptr;
	}

	return pInstance;
}

Bullet::~Bullet() = default;
