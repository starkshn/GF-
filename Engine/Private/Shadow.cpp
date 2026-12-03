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

Shadow* Shadow::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	Shadow* pInstance = new Shadow(pDevice, pContext);

	if (FAILED(pInstance->Initialize()))
	{
		SHOW_ERROR_MESSAGE("Failed to Created : CShadow");
		SafeRelease(pInstance);
	}

	return pInstance;
}

void Shadow::Free()
{
	__super::Free();

	SafeRelease(device);
	SafeRelease(deviceContext);
}