#pragma once
#include "ClientDefines.h"
#include "UIElement.h"

namespace Client
{

class UIHPVertical final : public UIElement
{
private:
	UIHPVertical(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	UIHPVertical(const UIHPVertical& Prototype);
	virtual ~UIHPVertical() override = default;

public:
	virtual HRESULT			InitializePrototype() override;
	virtual HRESULT			Initialize(void* pArg) override;
	virtual void			PriorityUpdate(_float fTimeDelta) override;
	virtual void			Update(_float fTimeDelta) override;
	virtual void			LateUpdate(_float fTimeDelta) override;
	virtual HRESULT			Render() override;


private:
	const _float			scalingTimeMax = 0.2f;
	_float					acc = 0.f;
	_bool					once = 1;
	_float					accReal = 0;

private:
	HRESULT					BindShaderResources();
	HRESULT					ReadyComponents(void* pArg);

public:
	static UIHPVertical*	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual UIHPVertical*	Clone(void* pArg);
	virtual void			Free() override;
};

}