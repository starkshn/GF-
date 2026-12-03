#pragma once
#include "ClientDefines.h"
#include "EffectTrail.h"

namespace Client
{

class PiercingSwingTrail final : public EffectTrail
{
private:
	PiercingSwingTrail(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	PiercingSwingTrail(const PiercingSwingTrail& Prototype);
	virtual ~PiercingSwingTrail() = default;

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
	static PiercingSwingTrail* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual GameObject* Clone(void* pArg);
	virtual void				Free() override;
};

}