#pragma once
#include "ClientDefines.h"
#include "Projectile.h"

namespace Engine
{

	class Model;

}
namespace Client
{

	class BossRock final : public Projectile
	{
	public:
		BossRock(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		BossRock(const BossRock& Prototype);

	public:
		virtual HRESULT					InitializePrototype() override;
		virtual HRESULT					Initialize(void* pArg) override;
		virtual void					PriorityUpdate(_float fTimeDelta) override;
		virtual void					Update(_float fTimeDelta) override;
		virtual void					LateUpdate(_float fTimeDelta) override;
		virtual HRESULT					Render() override;

	public:
		void							Active();
#ifdef _DEBUG
		void							StopPreview() { DeActvie(); }
#endif

	private:
		void							DeActvie();

		void							ActiveFollowLighting(_float fTimeDelta);

	public:
		virtual void					Fire() override;

	private:
		const _float					maxMoveTime = 5.f;
		_float							accTime = 0.f;
		_bool							active = false;

	private:
		const _float					activeCycle = 0.15f;

	private:
		Collider*						colliderRange = nullptr;

	private:
		virtual HRESULT					ReadyComponents() override;
		virtual HRESULT					BindShaderResources() override;

	public:
		static shared_ptr<BossRock>		Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		virtual shared_ptr<GameObject>	Clone(void* pArg) override;
		~BossRock() override;
	};

}