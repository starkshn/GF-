#include "RenderTarget.h"
#include "Shader.h"
#include "VIBufferRect.h"

RenderTarget::RenderTarget(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:
	device(pDevice),
	deviceContext(pContext)
{
	SafeAddRef(device);
	SafeAddRef(deviceContext);
}

HRESULT RenderTarget::Initialize(_uint iWidth, _uint iHeight, DXGI_FORMAT ePixelFormat, const _float4& vClearColor)
{
	clearColor = vClearColor;

	if (FAILED(CreateTexture(iWidth, iHeight, ePixelFormat)))
		return E_FAIL;

	if (FAILED(CreateRenderTargetView()))
		return E_FAIL;

	if (FAILED(CreateShaderResourceView()))
		return E_FAIL;

	return S_OK;
}

HRESULT RenderTarget::CreateTexture(_uint iWidth, _uint iHeight, DXGI_FORMAT ePixelFormat)
{
	D3D11_TEXTURE2D_DESC TexDesc = {};
	
	TexDesc.Width = iWidth;
	TexDesc.Height = iHeight;
	TexDesc.MipLevels = 1;
	TexDesc.ArraySize = 1;
	TexDesc.Format = ePixelFormat;

	TexDesc.SampleDesc.Quality = 0;
	TexDesc.SampleDesc.Count = 1;
	TexDesc.Usage = D3D11_USAGE_DEFAULT;

	// RTV용도로도 쓸 것이고 ShaderResource용도로도 쓸 것이다.
	TexDesc.BindFlags = D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE;
	TexDesc.CPUAccessFlags = 0;
	TexDesc.MiscFlags = 0;

	if (FAILED(device->CreateTexture2D(&TexDesc, nullptr, &texture)))
		return E_FAIL;

	return S_OK;
}

HRESULT RenderTarget::CreateRenderTargetView()
{
	return device->CreateRenderTargetView(texture, nullptr, &renderTargetView);
}

HRESULT RenderTarget::CreateShaderResourceView()
{
	return device->CreateShaderResourceView(texture, nullptr, &shaderResourceView);
}

HRESULT RenderTarget::Clear()
{
	deviceContext->ClearRenderTargetView(renderTargetView, (_float*)&clearColor);

	return S_OK;
}

#ifdef _DEBUG

HRESULT RenderTarget::ReadyRTVDebug(_float fScreenX, _float fScreenY, _float fSizeX, _float fSizeY)
{
	_uint iNumViewPorts = 1;
	D3D11_VIEWPORT ViewPortDesc = {};

	deviceContext->RSGetViewports(&iNumViewPorts, &ViewPortDesc);

	XMStoreFloat4x4(&worldMatrix, XMMatrixIdentity());

	worldMatrix._11 = fSizeX;
	worldMatrix._22 = fSizeY;

	worldMatrix._41 = fScreenX - ViewPortDesc.Width * 0.5f;
	worldMatrix._42 = -fScreenY + ViewPortDesc.Height * 0.5f;

	return S_OK;
}

HRESULT RenderTarget::RenderRTVDebug(Shader* pShader, VIBufferRect* pVIBuffer)
{
	if (FAILED(pShader->BindMatrix("g_WorldMatrix", &worldMatrix)))
		return E_FAIL;

	if (FAILED(pShader->BindSRV("g_Texture", shaderResourceView)))
		return E_FAIL;

	pShader->ApplyPass(DeferredRenderingPass::DebugTexture);

	pVIBuffer->Render();

	return S_OK;
}

#endif 


HRESULT RenderTarget::BindTextureToShader(Shader* pShader, const _char* pConstantName)
{
	return pShader->BindSRV(pConstantName, shaderResourceView);
}

HRESULT RenderTarget::CopyResource(ID3D11Texture2D* pDst)
{
	if (nullptr == texture)
		return E_FAIL;
	
	deviceContext->CopyResource(pDst, texture);
}

RenderTarget* RenderTarget::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, _uint iWidth, _uint iHeight, DXGI_FORMAT ePixelFormat, const _float4& vClearColor)
{
	RenderTarget* pInstance = new RenderTarget(pDevice, pContext);

	if (FAILED(pInstance->Initialize(iWidth, iHeight, ePixelFormat, vClearColor)))
	{
		SHOW_ERROR_MESSAGE("Failed to Created : CRenderTarget");
		SafeRelease(pInstance);
	}

	return pInstance;
}

void RenderTarget::Free()
{
	__super::Free();

	SafeRelease(texture);
	SafeRelease(renderTargetView);
	SafeRelease(shaderResourceView);

	SafeRelease(device);
	SafeRelease(deviceContext);
}
