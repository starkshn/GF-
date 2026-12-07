#pragma once
#include "ClientDefines.h"
#include "Effect.h"

namespace Client
{

	class BulletHit final : public Effect
	{
	public:
		typedef struct bullet_hit : public EFFECT_DESC {

			BULLET_HIT_TYPE	eHitType;
		} BULLET_HIT_DESC;


	public:
		BulletHit(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		BulletHit(const BulletHit& Prototype);

	public:
		virtual HRESULT					InitializePrototype() override;
		virtual HRESULT					Initialize(void* pArg) override;
		virtual void					PriorityUpdate(_float fTimeDelta) override;
		virtual void					Update(_float fTimeDelta) override;
		virtual void					LateUpdate(_float fTimeDelta) override;
		virtual HRESULT					Render() override;

	private:
		BULLET_HIT_TYPE					hitType;

	private:
		virtual HRESULT					ReadyComponents() override;
		virtual HRESULT					BindShaderResources() override;


	public:
		static shared_ptr<BulletHit>	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		virtual shared_ptr<GameObject>	Clone(void* pArg);
		~BulletHit() override;
	};

}