#pragma once
#include "BaseObject.h"

namespace Engine
{

class Shader;
class VIBufferRect;

class RenderTarget final : public BaseObject
{
public:
	RenderTarget(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual ~RenderTarget() override = default;

private:
	HRESULT CreateTexture(_uint iWidth, _uint iHeight, DXGI_FORMAT ePixelFormat);
	HRESULT CreateRenderTargetView();
	HRESULT CreateShaderResourceView();

public:
	HRESULT						Initialize(_uint iWidth, _uint iHeight, DXGI_FORMAT ePixelFormat, const _float4& vClearColor);
	HRESULT						Clear();

public:
	ID3D11ShaderResourceView* GetShaderResourceView() const { return shaderResourceView.Get(); }
	ID3D11RenderTargetView*		GetRTV() const { return renderTargetView.Get(); }
	HRESULT						BindTextureToShader(Shader* pShader, const _char* pConstantName);
	HRESULT						CopyResource(ID3D11Texture2D* pDst);

#ifdef _DEBUG
	
public:
	HRESULT						ReadyRTVDebug(_float fScreenX, _float fScreenY, _float fSizeX, _float fSizeY);
	HRESULT						RenderRTVDebug(Shader* pShader, VIBufferRect* pVIBuffer);

public:

#endif

private:
	ComPtr<ID3D11Device>				device;
	ComPtr<ID3D11DeviceContext>		deviceContext;
	ComPtr<ID3D11Texture2D>			texture;
	ComPtr<ID3D11RenderTargetView>		renderTargetView;
	ComPtr<ID3D11ShaderResourceView>	shaderResourceView;
	_float4						clearColor = {};

#ifdef _DEBUG

	_float4x4					worldMatrix = {};
	
#endif


public:
	static shared_ptr<RenderTarget>		Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, _uint iWidth, _uint iHeight, DXGI_FORMAT ePixelFormat, const _float4& vClearColor);
	// Lifetime is managed only by shared_ptr.
private:
	using BaseObject::AddRef;
	using BaseObject::Release;
	using BaseObject::Free;
	
};

}