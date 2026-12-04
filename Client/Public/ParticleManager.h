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

private:
	ParticleManager();
	virtual ~ParticleManager() = default;

public:
	HRESULT				Initialize();

public:
	void				Update(_float fTimeDelta);
	void				ActiveParticle(PARTICLE_TYPE eType, HIT_RESULT HitResult);
	void				UpdateParticlePos(PARTICLE_TYPE eType, _fvector vPos);

public:
	void				DeActivateParticle(PARTICLE_TYPE eType);

public:
	Particle* particleProjectileHits[50] = { nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr };

	Particle* particleWallHits[30] =  { nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr };
	Particle* particleMonsterHits[30] = { nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr };

	Particle* particleMonsterSpawns[20] = { nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr };

	Particle* particleFollowLightingDust[20] = { nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr };

	Particle* particleBossRockCol[11] = { nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr };
	Particle* particleBossRockColDust[11] = { nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr };
	Particle* particleBossRockColDustLighting[11] = { nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr };

	Particle* particleMonsterDeads[10] = { nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr };

	Particle* particleBossRock = nullptr;
	Particle* particleBossRockDust = nullptr;
	Particle* particleBossSmash = nullptr;
	Particle* particleBossSmashDust[3] = { nullptr , nullptr, nullptr};
	Particle* particleBossWalk = nullptr;

	Particle* particleMonsterChase[30] = {};


private:
	GameInstance*		gameInstance = nullptr;

public:
	virtual void		Free() override;
};

}