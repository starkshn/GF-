#pragma once
#include "ClientDefines.h"
#include "UIElement.h"

namespace Client
{

class UIPlayerTex final : public UIElement
{
private:
	UIPlayerTex(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	UIPlayerTex(const UIPlayerTex& Prototype);
	virtual ~UIPlayerTex() override = default;

public:
	virtual HRESULT			InitializePrototype() override;
	virtual HRESULT			Initialize(void* pArg) override;
	virtual void			PriorityUpdate(_float fTimeDelta) override;
	virtual void			Update(_float fTimeDelta) override;
	virtual void			LateUpdate(_float fTimeDelta) override;
	virtual HRESULT			Render() override;

private:
	HRESULT					BindShaderResources();
	HRESULT					ReadyComponents(void* pArg);


public:
	static UIPlayerTex*	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual UIPlayerTex*	Clone(void* pArg);
	virtual void			Free() override;
};

}