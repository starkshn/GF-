#pragma once
#include "ClientDefines.h"
#include "Effect.h"

namespace Client
{

class EffectMuzzle final : public Effect
{
public:
	typedef struct muzzle_effect_desc : public EFFECT_DESC
	{

		MUZZLE_EFFECT_TYPE eMuzzleType;


	} MUZZLE_EFFECT_DESC;
private:
	EffectMuzzle(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	EffectMuzzle(const EffectMuzzle& Prototype);
	virtual ~EffectMuzzle() = default;

public:
	virtual HRESULT				InitializePrototype() override;
	virtual HRESULT				Initialize(void* pArg) override;
	virtual void				PriorityUpdate(_float fTimeDelta) override;
	virtual void				Update(_float fTimeDelta) override;
	virtual void				LateUpdate(_float fTimeDelta) override;
	virtual HRESULT				Render() override;


private:
	MUZZLE_EFFECT_TYPE			muzzleType = MUZZLE_EFFECT_TYPE::TYPE_END;


private:
	virtual HRESULT				ReadyComponents() override;
	virtual HRESULT				BindShaderResources() override;

public:
	static EffectMuzzle* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual GameObject* Clone(void* pArg);
	virtual void				Free() override;
};

}