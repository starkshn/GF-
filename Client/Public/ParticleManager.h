#pragma once
#include "ClientDefines.h"
#include "BaseObject.h"
#include "Particle.h"

namespace Engine
{

	class GameInstance;

}
namespace Client
{

	class ParticleManager : public BaseObject
	{
		DECLARE_SINGLETON_ACCESS(ParticleManager)

	public:
		enum PARTICLE_TYPE
		{
			WALL_HIT, MONSTER_HIT, MONSTER_SPAWN, PROJETILE_HIT, BOSS_ROCK, BOSS_ROCK_DUST, BOSS_SMASH, BOSS_SMASH_DUST, BOSS_WALK,
			MONSTER_DEAD, BOSS_ROCK_COL, BOSS_ROCK_COL_DUST, BOSS_ROCK_COL_DUST_LIGHTING, FOLLOW_LIGHTING_DUST, MONSTER_CHASE, TYPE_END,
		};

	public:
		ParticleManager();

	public:
		HRESULT					Initialize();

	public:
		void					Update(_float fTimeDelta);
		void					ActiveParticle(PARTICLE_TYPE eType, HIT_RESULT HitResult);
		void					UpdateParticlePos(PARTICLE_TYPE eType, _fvector vPos);

	public:
		void					DeActivateParticle(PARTICLE_TYPE eType);

	public:
		shared_ptr<Particle>	particleProjectileHits[50] = { nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr };

		shared_ptr<Particle>	particleWallHits[30] =  { nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr };
		shared_ptr<Particle>	particleMonsterHits[30] = { nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr };

		shared_ptr<Particle>	particleMonsterSpawns[20] = { nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr };

		shared_ptr<Particle>	particleFollowLightingDust[20] = { nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr };

		shared_ptr<Particle>	particleBossRockCol[11] = { nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr };
		shared_ptr<Particle>	particleBossRockColDust[11] = { nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr };
		shared_ptr<Particle>	particleBossRockColDustLighting[11] = { nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr };

		shared_ptr<Particle>	particleMonsterDeads[10] = { nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr };

		shared_ptr<Particle>	particleBossRock = nullptr;
		shared_ptr<Particle>	particleBossRockDust = nullptr;
		shared_ptr<Particle>	particleBossSmash = nullptr;
		shared_ptr<Particle>	particleBossSmashDust[3] = { nullptr , nullptr, nullptr};
		shared_ptr<Particle>	particleBossWalk = nullptr;

		shared_ptr<Particle>	particleMonsterChase[30] = {};


	private:
		GameInstance*			gameInstance = nullptr;

	public:
		~ParticleManager() override;
	};

}