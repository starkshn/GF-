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
	public:
		EffectTrail(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		EffectTrail(const EffectTrail& Prototype);

	public:
		virtual HRESULT					InitializePrototype() override;
		virtual HRESULT					Initialize(void* pArg) override;
		virtual void					PriorityUpdate(_float fTimeDelta) override;
		virtual void					Update(_float fTimeDelta) override;
		virtual void					LateUpdate(_float fTimeDelta) override;
		virtual HRESULT					Render() override;

		void							SetTrailTexture(ID3D11ShaderResourceView* texture, bool alphaOnly) { trailTexture = texture; alphaOnlyTrail = alphaOnly; }

	private:
		virtual HRESULT					ReadyComponents() override;
		virtual HRESULT					BindShaderResources() override;

	protected:
		HRESULT							BindTrailTexture();
		bool							alphaOnlyTrail = false;
		ComPtr<ID3D11ShaderResourceView>trailTexture;
		VIBufferTrail*					viBufferTrailCom = nullptr;

	public:
		static shared_ptr<EffectTrail>	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		virtual shared_ptr<GameObject>	Clone(void* pArg);
		~EffectTrail() override;
	
	};

}