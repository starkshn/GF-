#pragma once
#include "Base.h"


namespace Engine
{

class RenderTarget;
class Shader;
class VIBufferRect;

class RenderTargetManager final : public Base
{
private:
	RenderTargetManager(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual ~RenderTargetManager() = default;

public:
	HRESULT										Initialize();
	HRESULT										CreateTexture(const _wstring& strTargetTag, _uint iWidth, _uint iHeight, DXGI_FORMAT ePixelFormat, const _float4& vClearColor);
	HRESULT										AddRenderTargetToGroup(const _wstring& strMRTTag, const _wstring& strTargetTag);
	HRESULT										BeginRenderTargetGroup(const _wstring& strMRTTag, ID3D11DepthStencilView* pDSV = nullptr, _bool bIsClear = true);
	HRESULT										EndRenderTargetGroup();
	HRESULT										BindTextureToShader(Shader* pShader, const _char* pConstantName, const _wstring& strRenderTargetTag);
	HRESULT										CopyRTResource(const _wstring& strTargetTag, ID3D11Texture2D* pDst);

#ifdef _DEBUG

public:
	HRESULT										ReadyRTVDebug(const _wstring& strTargetTags, _float fScreenX, _float fScreenY, _float fSizeX, _float fSizeY);
	HRESULT										RenderRTVDebug(const _wstring& strMRTTag, Shader* pShader, VIBufferRect* pVIBufferRect);

#endif 

private:
	ID3D11Device*								device = nullptr;
	ID3D11DeviceContext*						deviceContext = nullptr;
	ID3D11RenderTargetView*						previousRenderTargetView = nullptr; // 백버퍼는 하나로 유지하는게 좋다.
	ID3D11DepthStencilView*						previousDepthStencilView = nullptr;
	map<const _wstring, RenderTarget*>			renderTargets;
	map<const _wstring, list<RenderTarget*>>	renderTargetGroups;
	

public:
	RenderTarget*								FindRenderTarget(const _wstring& strTargetTag);
	list<RenderTarget*>*						FindRenderTargetGroup(const _wstring& strMRTTag);

public:
	static RenderTargetManager*				Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual void								Free() override;
};

}