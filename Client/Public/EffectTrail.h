#pragma once
#include "ClientDefines.h"
#include "Effect.h"
#include "VIBufferTrail.h"

namespace Engine
{

class VIBufferTrail;

}
namespace Client
{

class EffectTrail : public Effect
{
protected:
	EffectTrail(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	EffectTrail(const EffectTrail& Prototype);
	virtual ~EffectTrail() = default;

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

protected:
	VIBufferTrail*				viBufferTrailCom = nullptr;

public:
	static EffectTrail*		Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual GameObject*		Clone(void* pArg);
	virtual void				Free() override;
	
};

}