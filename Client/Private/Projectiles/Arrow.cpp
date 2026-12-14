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

shared_ptr<Arrow> Arrow::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	auto pInstance = make_shared<Arrow>(pDevice, pContext);

	if (FAILED(pInstance->InitializePrototype()))
	{
		SHOW_ERROR_MESSAGE("Failed to Created : CArrow");
		return nullptr;
	}

	return pInstance;
}

shared_ptr<GameObject> Arrow::Clone(void* pArg)
{
	auto pInstance = make_shared<Arrow>(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		SHOW_ERROR_MESSAGE("Failed to Cloned : CArrow");
		return nullptr;
	}

	return pInstance;
}

Arrow::~Arrow() = default;
