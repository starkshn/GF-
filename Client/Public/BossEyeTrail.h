#pragma once
#include "ClientDefines.h"
#include "EffectTrail.h"

namespace Client
{

class BossEyeTrail final : public EffectTrail
{
private:
	BossEyeTrail(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	BossEyeTrail(const BossEyeTrail& Prototype);
	virtual ~BossEyeTrail() = default;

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
	static BossEyeTrail* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual GameObject* Clone(void* pArg);
	virtual void				Free() override;
};

}