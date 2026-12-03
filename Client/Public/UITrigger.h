#pragma once
#include "ClientDefines.h"
#include "Trigger.h"

namespace Client
{
class UITrigger final : public Trigger
{
private:
	UITrigger(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	UITrigger(const UITrigger& Prototype);
	virtual ~UITrigger() = default;

public:
	virtual HRESULT			InitializePrototype() override;
	virtual HRESULT			Initialize(void* pArg) override;
	virtual void			PriorityUpdate(_float fTimeDelta) override;
	virtual void			Update(_float fTimeDelta) override;
	virtual void			LateUpdate(_float fTimeDelta) override;
	virtual HRESULT			Render() override;

private:
	void					ActiveUIsAndEffects();
	void					DeActiveUIsAndEffects();

private:
	_bool					activeUI = false;

private:
	virtual HRESULT			ReadyComponents() override;
	virtual HRESULT			ReadyComponents(void* pArg) override;


public:
	static UITrigger*		Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual GameObject*	Clone(void* pArg);
	virtual void			Free() override;
};

}