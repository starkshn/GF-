#pragma once
#include "ClientDefines.h"
#include "Effect.h"

namespace Client
{

class EffectProjectileWallHitSpot final : public Effect
{
private:
	EffectProjectileWallHitSpot(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	EffectProjectileWallHitSpot(const EffectProjectileWallHitSpot& Prototype);
	virtual ~EffectProjectileWallHitSpot() = default;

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
	static EffectProjectileWallHitSpot* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual GameObject* Clone(void* pArg);
	virtual void				Free() override;
};

}