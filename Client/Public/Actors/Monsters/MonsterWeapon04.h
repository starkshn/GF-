#pragma once
#include "ClientDefines.h"
#include "MonsterWeaponBase.h"


namespace Client
{

	class MonsterWeapon04 final : public MonsterWeaponBase
	{
	public:
		MonsterWeapon04(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		MonsterWeapon04(const MonsterWeapon04& Prototype);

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

	public:
		static shared_ptr<MonsterWeapon04>	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		virtual shared_ptr<GameObject>		Clone(void* pArg);
		~MonsterWeapon04() override;
	};

}