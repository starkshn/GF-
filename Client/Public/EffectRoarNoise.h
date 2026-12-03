#pragma once
#include "ClientDefines.h"
#include "Effect.h"

namespace Client
{

class EffectRoarNoise final : public Effect
{
private:
	EffectRoarNoise(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	EffectRoarNoise(const EffectRoarNoise& Prototype);
	virtual ~EffectRoarNoise() = default;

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
	static EffectRoarNoise*	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual GameObject*		Clone(void* pArg);
	virtual void				Free() override;
};

}