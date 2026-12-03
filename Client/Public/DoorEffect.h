#pragma once
#include "ClientDefines.h"
#include "Effect.h"

namespace Client
{

class DoorEffect final : public Effect
{
private:
	DoorEffect(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	DoorEffect(const DoorEffect& Prototype);
	virtual ~DoorEffect() = default;

public:
	virtual HRESULT				InitializePrototype() override;
	virtual HRESULT				Initialize(void* pArg) override;
	virtual void				PriorityUpdate(_float fTimeDelta) override;
	virtual void				Update(_float fTimeDelta) override;
	virtual void				LateUpdate(_float fTimeDelta) override;
	virtual HRESULT				Render() override;

private:
	void						UpdateScaling(_float fTimeDelat);
	void						UpdateLoop(_float fTimeDelta);

private:
	virtual HRESULT				ReadyComponents() override;
	virtual HRESULT				BindShaderResources() override;

public:
	static DoorEffect*			Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual GameObject*		Clone(void* pArg);
	virtual void				Free() override;
};

}