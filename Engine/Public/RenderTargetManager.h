#pragma once
#include "BaseObject.h"


namespace Engine
{

class RenderTarget;
class Shader;
class VIBufferRect;

class RenderTargetManager final : public BaseObject
{
public:
	RenderTargetManager(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual ~RenderTargetManager() override = default;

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
	ComPtr<ID3D11Device>								device;
	ComPtr<ID3D11DeviceContext>						deviceContext;
	ComPtr<ID3D11RenderTargetView>						previousRenderTargetView; // 백버퍼는 하나로 유지하는게 좋다.
	ComPtr<ID3D11DepthStencilView>						previousDepthStencilView;
	map<const _wstring, shared_ptr<RenderTarget>>			renderTargets;
	map<const _wstring, list<shared_ptr<RenderTarget>>>	renderTargetGroups;
	

public:
	RenderTarget*								FindRenderTarget(const _wstring& strTargetTag);
	list<shared_ptr<RenderTarget>>*						FindRenderTargetGroup(const _wstring& strMRTTag);

public:
	static unique_ptr<RenderTargetManager>				Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	// Lifetime is managed only by unique_ptr.
private:
	using BaseObject::AddRef;
	using BaseObject::Release;
	using BaseObject::Free;
};

}