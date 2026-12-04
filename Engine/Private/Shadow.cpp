#include "Shadow.h"


Shadow::Shadow(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: device(pDevice)
	, deviceContext(pContext)
{

	SafeAddRef(device);
	SafeAddRef(deviceContext);
}

HRESULT Shadow::Initialize()
{
	return S_OK;
}

void Shadow::Update()
{
}

unique_ptr<Shadow> Shadow::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	auto pInstance = make_unique<Shadow>(pDevice, pContext);

	if (FAILED(pInstance->Initialize()))
	{
		SHOW_ERROR_MESSAGE("Failed to Created : CShadow");
		return nullptr;
	}

	return pInstance;
}

Shadow::~Shadow()
{

	SafeRelease(device);
	SafeRelease(deviceContext);
}