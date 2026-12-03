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

Bullet* Bullet::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	Bullet* pInstance = new Bullet(pDevice, pContext);

	if (FAILED(pInstance->InitializePrototype()))
	{
		SHOW_ERROR_MESSAGE("Failed to Created : CBullet");
		SafeRelease(pInstance);
	}

	return pInstance;
}

GameObject* Bullet::Clone(void* pArg)
{
	Bullet* pInstance = new Bullet(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		SHOW_ERROR_MESSAGE("Failed to Cloned : CBullet");
		SafeRelease(pInstance);
	}

	return pInstance;
}

void Bullet::Free()
{
	__super::Free();
}
