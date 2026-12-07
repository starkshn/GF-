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
			_float	fNoiseMax;
		
		} TORCH_FIRE_DESC;


	public:
		TorchFire(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		TorchFire(const TorchFire& Prototype);

	public:
		virtual HRESULT					InitializePrototype() override;
		virtual HRESULT					Initialize(void* pArg) override;
		virtual void					PriorityUpdate(_float fTimeDelta) override;
		virtual void					Update(_float fTimeDelta) override;
		virtual void					LateUpdate(_float fTimeDelta) override;
		virtual HRESULT					Render() override;

	private:
		virtual HRESULT					ReadyComponents() override;
		virtual HRESULT					BindShaderResources() override;


	private:
		_float							noiseMax = 0.f;
		_float							noiseCur = 0.f;
		_bool							reverse = false;

	private:
		Texture*						textureNoise = nullptr;

	public:
		static shared_ptr<TorchFire>	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		virtual shared_ptr<GameObject>	Clone(void* pArg);
		~TorchFire() override;
	};

}