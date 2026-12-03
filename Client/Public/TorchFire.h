#pragma once
#include "ClientDefines.h"	
#include "Effect.h"

namespace Client
{

class TorchFire final : public Effect
{
public:
	typedef struct torch_fire_desc : Effect::EFFECT_DESC
	{
		_float fNoiseMax;
		
	} TORCH_FIRE_DESC;


private:
	TorchFire(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	TorchFire(const TorchFire& Prototype);
	virtual ~TorchFire() = default;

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


private:
	_float						noiseMax = 0.f;
	_float						noiseCur = 0.f;
	_bool						reverse = false;

private:
	Texture*					textureNoise = nullptr;

public:
	static TorchFire*			Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual GameObject*		Clone(void* pArg);
	virtual void				Free() override;
};

}