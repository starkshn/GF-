#pragma once
#include "ClientDefines.h"
#include "EffectTrail.h"

namespace Client
{

	class PiercingSwingTrail final : public EffectTrail
	{
	public:
		static constexpr float				SoldierStart = 0.070f;
		static constexpr float				SoldierEnd = 2.320f;
		PiercingSwingTrail(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		PiercingSwingTrail(const PiercingSwingTrail& Prototype);

	public:
		virtual HRESULT							InitializePrototype() override;
		virtual HRESULT							Initialize(void* pArg) override;
		virtual void							PriorityUpdate(_float fTimeDelta) override;
		virtual void							Update(_float fTimeDelta) override;
		virtual void							LateUpdate(_float fTimeDelta) override;
		virtual HRESULT							Render() override;

	private:
		virtual HRESULT							ReadyComponents() override;
		virtual HRESULT							BindShaderResources() override;

	public:
		static shared_ptr<PiercingSwingTrail>	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		virtual shared_ptr<GameObject>			Clone(void* pArg);
		~PiercingSwingTrail() override;
	};

}