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

	public:
		EffectManager();

	public:
		HRESULT				Initialize(ID3D11Device* device);
		ID3D11ShaderResourceView* GetSwordTrailTexture() const { return swordTrailTexture.Get(); }
		ID3D11ShaderResourceView* GetSpearTrailTexture() const { return spearTrailTexture.Get(); }

	public:
		void				Update(_float fTimeDelta);

		void				CheckOwner();
		void				ActiveEffect(EFFECT_TYPE eType, HIT_RESULT HitResult, GameObject* pOwner = nullptr);
		void				DeActiveEffect(EFFECT_TYPE eType);
		void				SetSwordTrailActive(GameObject* owner, bool active);
		void				SetSpearTrailActive(GameObject* owner, bool active);

	private:
		// HitResult로 부터 Right, Up, Look을 계산하는 함수
		void				CalNormal(Transform* pCom, HIT_RESULT Hit);
		void				CalNormalWallHitFront(Transform* pCom, HIT_RESULT Hit);

	public:
		// void				StopEffect();

	private:
		shared_ptr<Effect>	effectBullets[50] = { nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr };
		shared_ptr<Effect>	effectBulletTrails[50] = { nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr };
		shared_ptr<Effect>	effectProjectileWallHitSpots[50] = { nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr };


		shared_ptr<Effect>	effectProjectileWallHits[30] = { nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr };
		shared_ptr<Effect>	effectProjectileWallHitFronts[30] = { nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr };


		shared_ptr<Effect>	effectFollowLightings[20] = { nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr };

		shared_ptr<Effect>	effectCircle1004[20] = { nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr };

		shared_ptr<Effect>	effectHit1004[20] = { nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr };

		shared_ptr<Effect>	effectProjectileMonsterHits[20] = { nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr };

		shared_ptr<Effect>	effectSphere1004[10] = {};


		shared_ptr<Effect>	effectBossRockAlert[3] = { nullptr , nullptr, nullptr };
		shared_ptr<Effect>	effectBossRockAlertFinal[3] = { nullptr, nullptr , nullptr };

		shared_ptr<Effect>	effectTestTrail = nullptr;

		// Trails
		ComPtr<ID3D11ShaderResourceView> swordTrailTexture;
		ComPtr<ID3D11ShaderResourceView> spearTrailTexture;
		shared_ptr<Effect>	effectSwordTrails[10];
		shared_ptr<Effect>	effectPiercingTrails[10];
		shared_ptr<Effect>	effectPiercingSwingTrails[10];
		shared_ptr<Effect>	effectChaseTrails[10];

		// Monster fire Effect
		shared_ptr<Effect>	effectMonster03Fire[5] = {};
		shared_ptr<Effect>	effectMonster04Fire[5] = {};

		// Player Trail
		shared_ptr<Effect>	effectPlayer01Trail[30] = {};
		shared_ptr<Effect>	effectPlayer02Trail[30] = {};
		shared_ptr<Effect>	effectPlayer03Trail[30] = {};
		shared_ptr<Effect>	effectPlayer04Trail[30] = {};

		// Monster Trail
		shared_ptr<Effect>	effectMonster03Trail[20] = {};
		shared_ptr<Effect>	effectMonster04Trail[20] = {};

		// Muzzle
		shared_ptr<Effect>	effectPlayer01Muzzle[5] = {};
		shared_ptr<Effect>	effectPlayer02Muzzle[5] = {};
		shared_ptr<Effect>	effectPlayer03Muzzle[5] = {};
		shared_ptr<Effect>	effectPlayer04Muzzle[5] = {};

		shared_ptr<Effect>	effectBulletHit03[5] = {};
		shared_ptr<Effect>	effectBulletHit04[10] = {};



		shared_ptr<Effect>	effectBossEye[2] = {};

		shared_ptr<Effect>	effectDoor = {};
		shared_ptr<Effect>	effectRoarNoise = { nullptr };



	private:
		GameInstance*		gameInstance = nullptr;

	public:
		~EffectManager() override;
	};

}