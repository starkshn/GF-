#pragma once
#include "ClientDefines.h"
#include "Effect.h"


namespace Client
{

class EffectHit1004 final : public Effect
{
private:
	EffectHit1004(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	EffectHit1004(const EffectHit1004& Prototype);

public:
	virtual HRESULT				InitializePrototype() override;
	virtual HRESULT				Initialize(void* pArg) override;
	virtual void				PriorityUpdate(_float fTimeDelta) override;
	virtual void				Update(_float fTimeDelta) override;
	virtual void				LateUpdate(_float fTimeDelta) override;
	virtual HRESULT				Render() override;

	

private:
	virtual HRESULT				ReadyComponents() override;
	virtual HRESULT				BindShaderResources() override;

public:
	static EffectHit1004* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual GameObject* Clone(void* pArg);
	~EffectHit1004() override;
};

}