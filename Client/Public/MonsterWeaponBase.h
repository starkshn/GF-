#pragma once
#include "ClientDefines.h"
#include "StateObjectWeapon.h"
#include "MonsterBase.h"
#include "MonsterBullet.h"
#include "Player.h"

namespace Engine
{

class Shader;
class Model;
class Collider;

}
namespace Client
{

class MonsterWeaponBase : public StateObjectWeapon
{
public:
	enum MONSTER_PROJECTILE_TYPE { MPT_01, MPT_02, MPT_END};

protected:
	MonsterWeaponBase(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	MonsterWeaponBase(const MonsterWeaponBase& Prototype);
	virtual ~MonsterWeaponBase() = default;

public:
	virtual HRESULT					InitializePrototype() override;
	virtual HRESULT					Initialize(void* pArg) override;

public:
	_uint							GetOwnerLevelID();

	HRESULT							FireProjectile(MONSTER_PROJECTILE_TYPE eType);
	HRESULT							CreateProjectile(MONSTER_PROJECTILE_TYPE eType, _fvector vBulletDir);
	HRESULT							ActiveProjectileEffect(MONSTER_PROJECTILE_TYPE eType, MonsterBullet* pBullet);

protected:
	Collider*						otherCol = nullptr;

public:
	virtual void					Free() override;
};

}