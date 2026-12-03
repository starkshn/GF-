#pragma once
#include "ClientDefines.h"
#include "MonsterWeaponBase.h"


namespace Client
{

class MonsterWeapon05 final : public MonsterWeaponBase
{
private:
	MonsterWeapon05(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	MonsterWeapon05(const MonsterWeapon05& Prototype);
	virtual ~MonsterWeapon05() = default;

public:
	virtual HRESULT					InitializePrototype() override;
	virtual HRESULT					Initialize(void* pArg) override;
	virtual void					PriorityUpdate(_float fTimeDelta) override;
	virtual void					Update(_float fTimeDelta) override;
	virtual void					LateUpdate(_float fTimeDelta) override;
	virtual HRESULT					Render() override;

private:
	virtual		HRESULT				ReadyComponents() override;
	virtual		HRESULT				BindShaderResources() override;

public:
	static MonsterWeapon05*		Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual GameObject*			Clone(void* pArg);
	virtual void					Free() override;
};

}