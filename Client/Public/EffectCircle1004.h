#pragma once
#include "ClientDefines.h"
#include "Effect.h"

namespace Client
{

	class EffectCircle1004 final : public Effect
	{
	public:
		EffectCircle1004(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		EffectCircle1004(const EffectCircle1004& Prototype);

	public:
		virtual HRESULT						InitializePrototype() override;
		virtual HRESULT						Initialize(void* pArg) override;
		virtual void						PriorityUpdate(_float fTimeDelta) override;
		virtual void						Update(_float fTimeDelta) override;
		virtual void						LateUpdate(_float fTimeDelta) override;
		virtual HRESULT						Render() override;


	private:
		Texture*							noiseTex = nullptr;
		Texture*							colorTex = nullptr;

	private:
		virtual HRESULT						ReadyComponents() override;
		virtual HRESULT						BindShaderResources() override;

	public:
		static shared_ptr<EffectCircle1004>	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		virtual shared_ptr<GameObject>		Clone(void* pArg);
		~EffectCircle1004() override;
	};

}