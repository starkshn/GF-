#pragma once
#include "ClientDefines.h"
#include "EffectTrail.h"


namespace Client
{

	class SwordTrail final : public EffectTrail
	{
	public:
		static constexpr float				SoldierStart = 0.330f;
		static constexpr float				SoldierEnd = 0.800f;
		SwordTrail(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		SwordTrail(const SwordTrail& Prototype);

	public:
		virtual HRESULT					InitializePrototype() override;
		static void						SetSoldierDefaults(VIBufferTrail& buffer);
		virtual HRESULT					Initialize(void* pArg) override;
		virtual void					PriorityUpdate(_float fTimeDelta) override;
		virtual void					Update(_float fTimeDelta) override;
		virtual void					LateUpdate(_float fTimeDelta) override;
		virtual HRESULT					Render() override;

	private:
		virtual HRESULT					ReadyComponents() override;
		virtual HRESULT					BindShaderResources() override;

	public:
		static shared_ptr<SwordTrail>	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		virtual shared_ptr<GameObject>	Clone(void* pArg);
		~SwordTrail() override;
	};

}