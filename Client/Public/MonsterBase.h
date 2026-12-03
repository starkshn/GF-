#pragma once
#include "ClientDefines.h"
#include "StateObjectContainer.h"
#include "GlobalFuncs.h"
#include "EffectManager.h"
#include "ParticleManager.h"

namespace Engine
{

class Collider;
class GameInstance;

}
namespace Client
{

class Player;
class Boss;
class Projectile;

class MonsterBase : public StateObjectContainer
{
public:
	typedef struct monster_desc : public CONTAINER_OBJECT_DESC
	{
		_float*		pAttackRanges;
		_int		iNumAttackRanges;
		_float*		pAttackCoolTimes;
		_int		iNavMeshIdx;
		_int		iHP;

	} MONSTER_DESC;

	enum MONSTER_STATE
	{
		MS_RESET = 0x00000000,
		MS_IDLE = 0x00000001,
		MS_CHASE = MS_IDLE << 1,
		MS_ATTACK = MS_IDLE << 2,
		MS_GETHIT = MS_IDLE << 3,
		MS_ROLL_RIGHT = MS_IDLE << 4,
		MS_ROLL_LEFT = MS_IDLE << 5,
		MS_DETACH = MS_IDLE << 6,
		MS_DEACTIVE = MS_IDLE << 7,
		MS_ACTIVE = MS_IDLE << 8,

		// 03, 04 가 쓴다.
		MS_MOVE_LEFT = MS_IDLE << 9,
		MS_MOVE_RIGHT = MS_IDLE << 10,
		MS_MOVE_FRONT = MS_IDLE << 11,
		MS_MOVE_BACK = MS_IDLE << 12,

		// 04가 쓴다.
		MS_ROLL_BACK = MS_IDLE << 13,

		MS_CHARGE_HP = MS_IDLE << 14,	// 보스 전용

		MS_BOSS_DEAD = MS_IDLE << 15,
		
	};

protected:
	MonsterBase(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	MonsterBase(const MonsterBase& Prototype);
	virtual ~MonsterBase() = default;

public:
	virtual HRESULT			InitializePrototype() override;
	virtual HRESULT			Initialize(void* pArg) override;
	virtual void			PriorityUpdate(_float fTimeDelta) override;
	virtual void			Update(_float fTimeDelta) override;
	virtual void			LateUpdate(_float fTimeDelta) override;
	virtual HRESULT			Render() override;

private:
	_bool					CheckActive();
	friend class Boss;

	_bool					CheckUpdateStateTime(_float fTimeDelta);

private:
	void					UpdateAttackCoolTimes(_float fTimeDelta);

protected:
	void					UpdateChaseParticle(_float fTimeDelta);

protected:

protected:
	virtual _bool			UpdateStateCloseRangeAttackMonster(_float fTimeDelta); // 근거리 몬스터가 사용하는 패턴 함수
	virtual _bool			UpdateStateFarRangeAttackMonster(_float fTimeDelta);	// 원거리 몬스터가 사용하는 패턴 함수

protected:
	_bool					SearchPlayer();
	void					RotateMonsterToPlayer(_float fTimeDelta);
	
public:
	_vector					GetTargetPos(GameObject* pTarget);
	_float					GetDistanceFromMonsterToTarget(GameObject* pTarget);
	_vector					GetDirectionToTarget(GameObject* pTarget);
	_bool					GetUpdateState() { return updateState; }
	_int					GetAttackAnimIndex() { return attackAnimIndex; }
	_bool					GetEndActiveAnim() { return endActiveAnim; }
	_float					GetAminingRange() { return aimingRange; };

	_vector					GetPlayerPos();
	_float					GetDistanceFromMonsterToPlayer();
	_vector					GetDirectionToPlayer();


protected:
	void					EndActiveAnim() 
	{ 
		endActiveAnim = true; 
		// SetForcePrevState(MONSTER_STATE::MS_IDLE);
		// SetForceState(MONSTER_STATE::MS_IDLE);
	}

public:
	_bool					IsNotRollState() { return (MONSTER_STATE::MS_ROLL_LEFT ^ state) && (MONSTER_STATE::MS_ROLL_RIGHT ^ state); }

	virtual _bool			IsTargetInAttackRange();
	_bool					IsTargetInLookRange();
	_bool					IsTargetInRollRange();
	_bool					IsAttackAnimIndexInCoolTime(_int iIndex) 
	{ 
		return attackCoolTimeList[iIndex]; 
	}
	_bool					IsTargetInAimingRange();
	_bool					IsTargetInMinDistance();

public:
	void					SetAlertPointName(string strAlertPointName) { currentAlertPointName = strAlertPointName; }

protected:
	void					SetCurrentAttackAnimIndexInCoolTime() { attackCoolTimeList[attackAnimIndex] = true;  }

	void					CheckHP();
	_float					dAcc = 0.f;
	_bool					damageSoundOnce = true;

public:
	_bool					IsDead() { return dead; }

protected:
	void					CheckColPlayerBullet();
	void					StartMonsterHitEffect(PROJECTILE_TYPE eType);
	void					StartMonsterHitParticle(PROJECTILE_TYPE eType);

public:
	virtual void			CalHitPosAndNormal(_fvector vPlayerPos, _fvector vPlayerToBulletDir, PROJECTILE_TYPE eType) override;

public:
	_uint					GetCurrentLevelID() { return levelIndex; }

protected:
	virtual void			CheckTrailAlertPoint() {};
	virtual	void			EndTrailEffect() {};
	_vector					GetSocketWorldPos();

protected:
	virtual void			UpdateHPBar();

public:
	void					SetHPBarNames(vector<string> strNames)
	{
		for (auto iter = strNames.begin(); iter != strNames.end(); ++iter)
		{
			hpBarNames.push_back(*iter);
		}
	}
	
public:
	void					ForceDead();


public:
	_vector					CalScreenPosFromWorldPos(_fvector vWorldPos);
	
protected:
	void					PlayWalkSound(_float fTimeDelta);

public:
	_int					GetMaxHP() { return maxHP; }
	_int					GetCurHP() { return hp; }
	_float					GetHPVerticalRatio() { return hpVerticalRatio; }

private:
	const _float			cycleTime = 0.3f;
	_float					accCycleTime = 0;
	
protected:
	GameObject*			targetPlayer = nullptr;

private:

	_bool					findPlayer = false;
	_float					defaultAttackRange = 0.f;
	
protected:
	_bool					updateState = false;

protected:
	_bool					canRoll = false;

private:
	vector<_float>			attackRanges;
	_int					numAttackRanges = 0;
	_int					attackAnimIndex = 0;

private:
	vector<_float>			attackCoolTimes;
	vector<_float>			currentAccAttackCoolTimes;
	vector<_bool>			attackCoolTimeList;

private:
	_bool					endActiveAnim = false;
	friend class Boss;


protected:
	_float					rollRange = 0.f;
	const _float			rollTime = 0.2f;
	_float					rollAccTime = 0.f;
	_float					rollSpeed = 3.5f;
	_bool					canRollBack = false;

protected:
	_float					aimingRange = 0.f;				// AminingRange안에 들어왔다면 left, right, front중에 골라서 다가간다.
	_float					minDistanceFromTarget = 0.f;		// <- RollRange와 비슷, 해당 범위 안이라면 back으로 움직인다.

protected:
	_int					currentMoveIndex = 0;
	
protected:
	string					currentAlertPointName = "NONE";

protected:
	_bool					startTrailEffect = false;


protected:
	const _float			chaseParticleMaxTime = 0.3f;
	_float					chaseParticleAccTime = 0.f;

protected:
	_int					maxHP = {};
	vector<string>			hpBarNames;

protected:
	const _float			maxDist = 12.f;
	_float					curDist = 0.f;
	_float					ratio = 0.f;
	_float					walkAcc = 0.f;
	const _float			maxWalk = 0.32f;
	_int					walkIdx = 0;

private:
	_bool					deadOnce = true;

private:
	_float					hpVerticalRatio = 1.f;

private:
	virtual HRESULT			ReadyComponents() override;
	virtual HRESULT			ReadyPartObjects() override;

public:
	virtual void			Free() override;
};

}