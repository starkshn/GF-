#pragma once
#include "ClientDefines.h"
#include "UIPanel.h"

namespace Client
{

class UIPlayerInfoBG final : public UIPanel
{
private:
	UIPlayerInfoBG(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	UIPlayerInfoBG(const UIPlayerInfoBG& Prototype);
	virtual ~UIPlayerInfoBG() override = default;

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
	static UIPlayerInfoBG* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual UIPlayerInfoBG* Clone(void* pArg);
	virtual void			Free() override;
};

}