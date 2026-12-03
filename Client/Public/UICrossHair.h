#pragma once
#include "ClientDefines.h"
#include "UIElement.h"

namespace Client
{

class UICrossHair final : public UIElement
{
private:
	UICrossHair(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	UICrossHair(const UICrossHair& Prototype);
	virtual ~UICrossHair() override = default;

public:
	virtual HRESULT			InitializePrototype() override;
	virtual HRESULT			Initialize(void* pArg) override;
	virtual void			PriorityUpdate(_float fTimeDelta) override;
	virtual void			Update(_float fTimeDelta) override;
	virtual void			LateUpdate(_float fTimeDelta) override;
	virtual HRESULT			Render() override;

public:
	void					StartScaling() { start = true; }

private:
	_bool					start = false;

private:
	HRESULT					BindShaderResources();
	HRESULT					ReadyComponents(void* pArg);

public:
	static UICrossHair*	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual UICrossHair*	Clone(void* pArg);
	virtual void			Free() override;
};

}