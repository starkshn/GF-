#pragma once
#include "ClientDefines.h"
#include "StateObjectWeapon.h"
#include "ParticlePlayerGunFire.h"
#include "Projectile.h"
#include "PlayerBullet.h"

namespace Engine
{

	class Collider;

}
namespace Client
{

	class Player;
	class PlayerBody;
	class Projectile;

	class PlayerWeapon final : public StateObjectWeapon
	{
	public:
		typedef struct player_weapon_desc : StateObjectWeapon::STATE_OBJECT_WEAPON_DESC
		{
			_uint						iNumModels;
			vector<const _float4x4*>*	pSocketMatrices;

		}	PLAYER_WEAPON_DESC;

	public:
		PlayerWeapon(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		PlayerWeapon(const PlayerWeapon& Prototype);

	public:
		virtual HRESULT					InitializePrototype() override;
		virtual HRESULT					Initialize(void* pArg) override;
		virtual void					PriorityUpdate(_float fTimeDelta) override;
		virtual void					Update(_float fTimeDelta) override;
		virtual void					LateUpdate(_float fTimeDelta) override;
		virtual HRESULT					Render() override;

	public:
		void							ActivateGunMuzzleEffect(_uint iGunFireCount);
		void							Fire();

	private:
		_vector							CalWorldEndPos();
		_vector							CalWorldEndPos(_float fSX, _float fSY);
		void							ActiveEffectAndParticle(_uint iModelIdx);
		void							CreateBullet(_uint iModelIdx);
		void							SpawnBullet(Projectile::PROJECTILE_DESC Desc);

	private:
		PLAYER_WEAPON_PROJECTILE_TYPE	projectileType = PLAYER_WEAPON_PROJECTILE_TYPE::NONE;
		vector<const _float4x4*>		socketMatrices;

	private:
		Player*							player = nullptr;
		Collider*						colliderCom = nullptr;

	private:
		_bool							activate = false;
		ParticlePlayerGunFire*			particlePlayerGunFire = nullptr;

	private:
		vector<HIT_RESULT>				bulletEffectInfos;
		vector<HIT_RESULT>				bulletTrailEffectInfos;
		vector<Projectile*>				projectiles;

	private:
		HRESULT							ReadyComponents();
		HRESULT							BindShaderResources();

	public:
		static shared_ptr<PlayerWeapon>	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		virtual shared_ptr<GameObject>	Clone(void* pArg);
		~PlayerWeapon() override;


	};

}