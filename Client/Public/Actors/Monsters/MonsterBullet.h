#pragma once
#include "ClientDefines.h"
#include "Bullet.h"

namespace Client
{

	class MonsterBullet final : public Bullet
	{
	public:
		MonsterBullet(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		MonsterBullet(const MonsterBullet& Prototype);

	public:
		virtual HRESULT						InitializePrototype() override;
		virtual HRESULT						Initialize(void* pArg) override;
		virtual void						PriorityUpdate(_float fTimeDelta) override;
		virtual void						Update(_float fTimeDelta) override;
		virtual void						LateUpdate(_float fTimeDelta) override;
		virtual HRESULT						Render() override;

	private:
		// void					CheckCol(_float fTimeDelta);

	private:
		virtual HRESULT						ReadyComponents() override;
		virtual HRESULT						BindShaderResources() override;

	public:
		static shared_ptr<MonsterBullet>	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		virtual shared_ptr<GameObject>		Clone(void* pArg) override;
		~MonsterBullet() override;
	};

}