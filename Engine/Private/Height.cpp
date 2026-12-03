#include "Height.h"
#include "GameInstance.h"

Height::Height(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:
	device(pDevice),
	deviceContext(pContext),
	gameInstance(GameInstance::GetInstance())
{
	SafeAddRef(device);
	SafeAddRef(deviceContext);
	SafeAddRef(gameInstance);

}

HRESULT Height::Initialize()
{
	_uint					iNumViewports = { 1 };
	D3D11_VIEWPORT			ViewportDesc{};

	/*m_pContext->RSGetViewports(&iNumViewports, &ViewportDesc);*/
	D3D11_TEXTURE2D_DESC	TextureDesc{};

	TextureDesc.Width = width = /*ViewportDesc.Width*/g_iMaxWidth;
	TextureDesc.Height = height = /*ViewportDesc.Height*/g_iMaxHeight;
	TextureDesc.MipLevels = 1;
	TextureDesc.ArraySize = 1;
	TextureDesc.Format = DXGI_FORMAT_R32_FLOAT;

	TextureDesc.SampleDesc.Quality = 0;
	TextureDesc.SampleDesc.Count = 1;

	TextureDesc.Usage = D3D11_USAGE_STAGING;
	TextureDesc.BindFlags = 0;
	TextureDesc.CPUAccessFlags = D3D11_CPU_ACCESS_READ | D3D11_CPU_ACCESS_WRITE;
	TextureDesc.MiscFlags = 0;

	if (FAILED(device->CreateTexture2D(&TextureDesc, nullptr, &texture)))
		return E_FAIL;

	heights = new _float[g_iMaxWidth * g_iMaxHeight];
	ZeroMemory(heights, sizeof(_float) * g_iMaxWidth * g_iMaxHeight);

	return S_OK;
}

void Height::Update()
{
	if (FAILED(gameInstance->CopyRTResource(TEXT("TargetHeight"), texture)))
		return;

	D3D11_MAPPED_SUBRESOURCE SubRes{};

	deviceContext->Map(texture, 0, D3D11_MAP_READ_WRITE, 0, &SubRes);
	memcpy(heights, SubRes.pData, sizeof _float * (g_iMaxWidth * g_iMaxHeight));
	deviceContext->Unmap(texture, 0);
}

_float Height::ComputeHeight(_fvector vWorldPos)
{
	_vector vPos = XMVector3TransformCoord(vWorldPos, XMLoadFloat4x4(&transformMatrices[D3DTS_VIEW]));
	vPos = XMVector3TransformCoord(vPos, XMLoadFloat4x4(&transformMatrices[D3DTS_PROJ]));

	_float2 vViewportPos{};

	vViewportPos.x = XMVectorGetX(vPos) * (g_iMaxWidth * 0.5f) + g_iMaxWidth * 0.5f;
	vViewportPos.y = XMVectorGetY(vPos) * (g_iMaxHeight * -0.5f) + g_iMaxHeight * 0.5f;

	_uint			iPixelIndex = _uint(vViewportPos.y) * g_iMaxWidth + _uint(vViewportPos.x);

	_uint			iIndices[9] = {
		iPixelIndex - g_iMaxWidth - 1,
		iPixelIndex - g_iMaxWidth,
		iPixelIndex - g_iMaxWidth + 1,
		iPixelIndex - 1,
		iPixelIndex,
		iPixelIndex + 1,
		iPixelIndex + g_iMaxWidth - 1,
		iPixelIndex + g_iMaxWidth,
		iPixelIndex + g_iMaxWidth + 1,
	};

	_float		fHeight = {};

	for (size_t i = 0; i < 9; i++)
		fHeight += heights[iIndices[i]];

	return fHeight / 9.f;

	return _float();
}

Height* Height::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	Height* pInstance = new Height(pDevice, pContext);

	if (FAILED(pInstance->Initialize()))
	{
		SHOW_ERROR_MESSAGE("Failed to Created : CHeight");
		SafeRelease(pInstance);
	}

	return pInstance;
}

void Height::Free()
{
	__super::Free();

	SafeDeleteArray(heights);
	SafeRelease(gameInstance);
	SafeRelease(texture);
	SafeRelease(device);
	SafeRelease(deviceContext);
}
