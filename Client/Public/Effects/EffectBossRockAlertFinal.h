#pragma once
#include "ClientDefines.h"
#include "Effect.h"

namespace Client
{

	class EffectBossRockAlertFinal final : public Effect
	{
	public:
		EffectBossRockAlertFinal(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		EffectBossRockAlertFinal(const EffectBossRockAlertFinal& Prototype);

	public:
		virtual HRESULT								InitializePrototype() override;
		virtual HRESULT								Initialize(void* pArg) override;
		virtual void								PriorityUpdate(_float fTimeDelta) override;
		virtual void								Update(_float fTimeDelta) override;
		virtual void								LateUpdate(_float fTimeDelta) override;
		virtual HRESULT								Render() override;

	private:
		virtual HRESULT								ReadyComponents() override;
		virtual HRESULT								BindShaderResources() override;

	private:
		_float										maxScale = 12.f;
		_float										accScale = 0.f;
		_float										sp = 10.f;

	public:
		static shared_ptr<EffectBossRockAlertFinal>	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		virtual shared_ptr<GameObject>				Clone(void* pArg);
		~EffectBossRockAlertFinal() override;
	};

}