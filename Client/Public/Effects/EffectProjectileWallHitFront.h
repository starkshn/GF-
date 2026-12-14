#pragma once
#include "ClientDefines.h"
#include "Effect.h"

namespace Client
{

	class EffectProjectileWallHitFront final : public Effect
	{
	public:
		EffectProjectileWallHitFront(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		EffectProjectileWallHitFront(const EffectProjectileWallHitFront& Prototype);

	public:
		virtual HRESULT									InitializePrototype() override;
		virtual HRESULT									Initialize(void* pArg) override;
		virtual void									PriorityUpdate(_float fTimeDelta) override;
		virtual void									Update(_float fTimeDelta) override;
		virtual void									LateUpdate(_float fTimeDelta) override;
		virtual HRESULT									Render() override;

	private:
		virtual HRESULT									ReadyComponents() override;
		virtual HRESULT									BindShaderResources() override;

	public:
		static shared_ptr<EffectProjectileWallHitFront>	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		virtual shared_ptr<GameObject>					Clone(void* pArg);
		~EffectProjectileWallHitFront() override;
	};

}