#pragma once
#include "ClientDefines.h"
#include "BaseObject.h"
#include "Effect.h"


namespace Engine
{

class Transform;

}
namespace Client
{

class EffectManager : public BaseObject
{
	DECLARE_SINGLETON_ACCESS(EffectManager)

public:
	enum EFFECT_TYPE 
	{
		PROJECTILE_WALL_HIT, 
		PROJECTILE_WALL_HIT_FRONT, 
		PROJECTILE_WALL_HIT_SPOT, 
		PROJECTILE_MONSTER_HIT, 
		BULLET, 
		BULLET_TRAIL, 
		BOSS_ROCK_ALERT, 
		BOSS_ROCK_ALERT_FINAL, 
		FOLLOW_LIGHTING, 
		
		CIRCLE_1004,
		HIT_1004,
		SPHERE_1004,
		
		TEST_TRAIL,

		SWORD_TRAIL,
		PIERCING_TRAIL,
		PIERCING_SWING_TRAIL,
		CHASE_TRAIL,

		MONSTER03_FIRE,
		MONSTER04_FIRE,

		PLAYER01_TRAIL,
		PLAYER02_TRAIL,
		PLAYER03_TRAIL,
		PLAYER04_TRAIL,
		
		MONSTER03_TRAIL,
		MONSTER04_TRAIL,

		PLAYER01_MUZZLE,
		PLAYER02_MUZZLE,
		PLAYER03_MUZZLE,
		PLAYER04_MUZZLE,

		BULLET_HIT03,
		BULLET_HIT04,

		BOSS_EYE,

		EFFECT_DOOR,

		ROAR_NOISE,

		TYPE_END, 
	};

private:
	EffectManager();
	virtual ~EffectManager() = default;

public:
	HRESULT				Initialize();

public:
	void				Update(_float fTimeDelta);

	void				CheckOwner();
	void				ActiveEffect(EFFECT_TYPE eType, HIT_RESULT HitResult, GameObject* pOwner = nullptr);
	void				DeActiveEffect(EFFECT_TYPE eType);

private:
	// HitResult로 부터 Right, Up, Look을 계산하는 함수
	void				CalNormal(Transform* pCom, HIT_RESULT Hit);
	void				CalNormalWallHitFront(Transform* pCom, HIT_RESULT Hit);

public:
	// void				StopEffect();

private:
	Effect* effectBullets[50] = { nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr };
	Effect* effectBulletTrails[50] = { nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr };
	Effect* effectProjectileWallHitSpots[50] = { nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr };


	Effect* effectProjectileWallHits[30] = { nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr };
	Effect* effectProjectileWallHitFronts[30] = { nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr };


	Effect* effectFollowLightings[20] = { nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr };

	Effect* effectCircle1004[20] = { nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr };

	Effect* effectHit1004[20] = { nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr };

	Effect* effectProjectileMonsterHits[20] = { nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr };

	Effect* effectSphere1004[10] = {};


	Effect* effectBossRockAlert[3] = { nullptr , nullptr, nullptr };
	Effect* effectBossRockAlertFinal[3] = { nullptr, nullptr , nullptr };

	Effect* effectTestTrail = nullptr;

	// Trails
	Effect* effectSwordTrails[10];
	Effect* effectPiercingTrails[10];
	Effect* effectPiercingSwingTrails[10];
	Effect* effectChaseTrails[10];

	// Monster fire Effect
	Effect* effectMonster03Fire[5] = {};
	Effect* effectMonster04Fire[5] = {};

	// Player Trail
	Effect* effectPlayer01Trail[30] = {};
	Effect* effectPlayer02Trail[30] = {};
	Effect* effectPlayer03Trail[30] = {};
	Effect* effectPlayer04Trail[30] = {};

	// Monster Trail
	Effect* effectMonster03Trail[20] = {};
	Effect* effectMonster04Trail[20] = {};

	// Muzzle
	Effect* effectPlayer01Muzzle[5] = {};
	Effect* effectPlayer02Muzzle[5] = {};
	Effect* effectPlayer03Muzzle[5] = {};
	Effect* effectPlayer04Muzzle[5] = {};

	Effect* effectBulletHit03[5] = {};
	Effect* effectBulletHit04[10] = {};



	Effect* effectBossEye[2] = {};

	Effect* effectDoor = {};
	Effect* effectRoarNoise = { nullptr };



private:
	GameInstance*		gameInstance = nullptr;

public:
	virtual void		Free() override;
};

}