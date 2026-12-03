#include "pch.h"
#include "Arrow.h"

Arrow::Arrow(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:
	Projectile(pDevice, pContext)
{
}

Arrow::Arrow(const Arrow& Prototype)
	:
	Projectile(Prototype)
{
}

HRESULT Arrow::InitializePrototype()
{
	return S_OK;
}

HRESULT Arrow::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	return S_OK;
}

void Arrow::PriorityUpdate(_float fTimeDelta)
{
}

void Arrow::Update(_float fTimeDelta)
{
}

void Arrow::LateUpdate(_float fTimeDelta)
{
}

HRESULT Arrow::Render()
{
	return S_OK;
}

HRESULT Arrow::ReadyComponents()
{
	return S_OK;
}

HRESULT Arrow::BindShaderResources()
{
	return S_OK;
}

Arrow* Arrow::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	Arrow* pInstance = new Arrow(pDevice, pContext);

	if (FAILED(pInstance->InitializePrototype()))
	{
		SHOW_ERROR_MESSAGE("Failed to Created : CArrow");
		SafeRelease(pInstance);
	}

	return pInstance;
}

GameObject* Arrow::Clone(void* pArg)
{
	Arrow* pInstance = new Arrow(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		SHOW_ERROR_MESSAGE("Failed to Cloned : CArrow");
		SafeRelease(pInstance);
	}

	return pInstance;
}

void Arrow::Free()
{
	__super::Free();
}
