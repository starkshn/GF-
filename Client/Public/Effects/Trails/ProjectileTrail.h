#pragma once
#include "ClientDefines.h"
#include "EffectTrail.h"


namespace Client
{

	class ProjectileTrail : public EffectTrail
	{
	public:
		typedef struct proj_desc : public EFFECT_DESC
		{

			PROJECTILE_TRAIL_TYPE	eTrailType;
		

		} PROJECTILE_TRAIL_DESC;
	
	public:
		ProjectileTrail(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		ProjectileTrail(const ProjectileTrail& Prototype);

	public:
		virtual HRESULT						InitializePrototype() override;
		virtual HRESULT						Initialize(void* pArg) override;
		virtual void						PriorityUpdate(_float fTimeDelta) override;
		virtual void						Update(_float fTimeDelta) override;
		virtual void						LateUpdate(_float fTimeDelta) override;
		virtual HRESULT						Render() override;

	private:
		virtual HRESULT						ReadyComponents() override;
		virtual HRESULT						BindShaderResources() override;

	private:
		PROJECTILE_TRAIL_TYPE				trailType = PROJECTILE_TRAIL_TYPE::TYPE_END;

	public:
		static shared_ptr<ProjectileTrail>	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		virtual shared_ptr<GameObject>		Clone(void* pArg);
		~ProjectileTrail() override;
	};

}