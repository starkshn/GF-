#pragma once
#include "Base.h"

namespace Engine
{

class Shader;
class VIBufferRect;

class RenderTarget final : public Base
{
private:
	RenderTarget(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual ~RenderTarget() = default;

private:
	HRESULT CreateTexture(_uint iWidth, _uint iHeight, DXGI_FORMAT ePixelFormat);
	HRESULT CreateRenderTargetView();
	HRESULT CreateShaderResourceView();

public:
	HRESULT						Initialize(_uint iWidth, _uint iHeight, DXGI_FORMAT ePixelFormat, const _float4& vClearColor);
	HRESULT						Clear();

public:
	ID3D11ShaderResourceView* GetShaderResourceView() const { return shaderResourceView; }
	ID3D11RenderTargetView*		GetRTV() const { return renderTargetView; }
	HRESULT						BindTextureToShader(Shader* pShader, const _char* pConstantName);
	HRESULT						CopyResource(ID3D11Texture2D* pDst);

#ifdef _DEBUG
	
public:
	HRESULT						ReadyRTVDebug(_float fScreenX, _float fScreenY, _float fSizeX, _float fSizeY);
	HRESULT						RenderRTVDebug(Shader* pShader, VIBufferRect* pVIBuffer);

public:

#endif

private:
	ID3D11Device*				device = nullptr;
	ID3D11DeviceContext*		deviceContext = nullptr;
	ID3D11Texture2D*			texture = nullptr;
	ID3D11RenderTargetView*		renderTargetView = nullptr;
	ID3D11ShaderResourceView*	shaderResourceView = nullptr;
	_float4						clearColor = {};

#ifdef _DEBUG

	_float4x4					worldMatrix = {};
	
#endif


public:
	static RenderTarget*		Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, _uint iWidth, _uint iHeight, DXGI_FORMAT ePixelFormat, const _float4& vClearColor);
	virtual void				Free() override;
	
};

}