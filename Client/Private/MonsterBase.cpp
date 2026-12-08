#include "pch.h"
#include "BoundingAABB.h"
#include "MonsterBase.h"
#include "GameInstance.h"
#include "Player.h"
#include "EffectManager.h"
#include "ParticleManager.h"
#include "MonsterWeaponBase.h"
#include "UIManager.h"
#include "UIHPBar.h"

MonsterBase::MonsterBase(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:
	StateObjectContainer(pDevice, pContext)
{
}

MonsterBase::MonsterBase(const MonsterBase& Prototype)
	:
	StateObjectContainer(Prototype)
{
}

HRESULT MonsterBase::InitializePrototype()
{
	return S_OK;
}

HRESULT MonsterBase::Initialize(void* pArg)
{
	if (nullptr != pArg)
	{
		MONSTER_DESC* pDesc = static_cast<MONSTER_DESC*>(pArg);
		
		numAttackRanges = pDesc->iNumAttackRanges;
		maxHP = pDesc->iHP;
		SetHP(pDesc->iHP);
		for (_int i = 0; i < numAttackRanges; ++i)
		{
			attackRanges.push_back(static_cast<_float>(*(pDesc->pAttackRanges + i)));
			attackCoolTimes.push_back(static_cast<_float>(*(pDesc->pAttackCoolTimes + i)));
			attackCoolTimeList.push_back(false);
			currentAccAttackCoolTimes.push_back(0.f);
		}

		navMeshIdx = pDesc->iNavMeshIdx;
	}

	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	return S_OK;
}

void MonsterBase::PriorityUpdate(_float fTimeDelta)
{
	__super::PriorityUpdate(fTimeDelta);
}

void MonsterBase::Update(_float fTimeDelta)
{
	__super::Update(fTimeDelta);
	CheckTrailAlertPoint();
	UpdateChaseParticle(fTimeDelta);


	if (!damageSoundOnce)
	{
		dAcc += fTimeDelta;
		if (dAcc > 0.3f)
		{
			dAcc = 0.f;
			damageSoundOnce = 1;
		}
	}
}

void MonsterBase::LateUpdate(_float fTimeDelta)
{
	__super::LateUpdate(fTimeDelta);
}

HRESULT MonsterBase::Render()
{
	return S_OK;
}

_bool MonsterBase::CheckActive()
{
	if (false == IsActive())
		return false;
	else
	{
		if (MONSTER_STATE::MS_DEACTIVE & state)
		{
			SetForcePrevState(MONSTER_STATE::MS_DEACTIVE);
			SetForceState(MONSTER_STATE::MS_ACTIVE);
			return true;
		}
		return false;
	}
}

_bool MonsterBase::CheckUpdateStateTime(_float fTimeDelta)
{
	accCycleTime += fTimeDelta;

	UpdateAttackCoolTimes(fTimeDelta);

	if (cycleTime <= accCycleTime)
	{
		accCycleTime = 0.f;
		return true;
	}
	return false;
}

void MonsterBase::UpdateAttackCoolTimes(_float fTimeDelta)
{
	for (_int i = 0; i < numAttackRanges; ++i)
	{
		// 쿨타임이 0초가 아니고 뭔가 공격을 한번해서 i번째 공격이 불가능 한 상태라면, 즉 쿨타임 상태라면 fTimeDelta를 i번째 공격에 누적한다.
		if (attackCoolTimes[i] != 0.f && attackCoolTimeList[i])
		{
			currentAccAttackCoolTimes[i] += fTimeDelta;
			if (currentAccAttackCoolTimes[i] >= attackCoolTimes[i])
			{
				currentAccAttackCoolTimes[i] = 0.f;

				// 사용할 수 있으므로 false로 만들어준다.
				attackCoolTimeList[i] = false;
			}
		}
	}
}

void MonsterBase::UpdateChaseParticle(_float fTimeDelta)
{
	if ((MS_CHASE & state) || (MS_MOVE_BACK & state) || (MS_MOVE_FRONT & state) || (MS_MOVE_RIGHT & state) || (MS_MOVE_LEFT & state) || (MS_MOVE_BACK & state))
	{
		chaseParticleAccTime += fTimeDelta;
		if (chaseParticleAccTime >= chaseParticleMaxTime)
		{
			chaseParticleAccTime = 0.f;
			_vector vPos = transformCom->GetTransformState(Transform::STATE_POS);
			HIT_RESULT Hit = {};
			XMStoreFloat3(&Hit.vHitPos, vPos);
			ParticleManager::GetInstance()->ActiveParticle(ParticleManager::MONSTER_CHASE, Hit);
		}
	}
}


_bool MonsterBase::UpdateStateCloseRangeAttackMonster(_float fTimeDelta)
{
	if (CheckActive())
		return true;

	// ActiveAnimation이 끝나지 않았다면 애니매이션을 변경 못하도록 막는다.
	if (false == endActiveAnim)
		return false;

	if (CheckUpdateStateTime(fTimeDelta))
	{
		if (false == findPlayer)
			findPlayer = SearchPlayer();

		// 최초에 한번 실행되는 분기문
		if (findPlayer)
		{
			if (MONSTER_STATE::MS_IDLE & state)
			{
				SetForceState(MONSTER_STATE::MS_CHASE);
				return true;
			}

			if (MONSTER_STATE::MS_CHASE & state)
			{
				// CHASE상태인데, 구르는 범위안에 있고 구르는 상태가 아니라면 구르는 상태로 상태를 변경한다.
				if (IsTargetInRollRange() && IsNotRollState())
				{
					RememberPrevState();
					SubState(state);
					_int iRand = rand() % 2;
					MONSTER_STATE eRollState = iRand == 0 ? MONSTER_STATE::MS_ROLL_LEFT : MONSTER_STATE::MS_ROLL_RIGHT;
					SetForceState(eRollState);
					return true;
				}

				// CHASE 상태인데, 공격 범위 안에 타겟이 있고, 시야각 안에 타겟이 있고, 공격 상태가 아니라면 공격 상태로 변경한다.
				if (IsTargetInAttackRange() && IsTargetInLookRange() && (MONSTER_STATE::MS_ATTACK ^ state))
				{
					RememberPrevState();
					SubState(state);
					SetForceState(MONSTER_STATE::MS_ATTACK);
					return true;
				}
				// CHASE상태인데, 공격 범위에 있지 않다면
				else
				{
					return false;
				}
			}
		}
		else
		{
			// 플레이어 못찾았다면 IDLE로 되돌린다.
			findPlayer = false;
			SetForceState(MONSTER_STATE::MS_IDLE);
			return true;
		}
	}

	return false;
}

_bool MonsterBase::UpdateStateFarRangeAttackMonster(_float fTimeDelta)
{
	if (CheckActive())
		return true;

	// ActiveAnimation이 끝나지 않았다면 애니매이션을 변경 못하도록 막는다.
	if (false == endActiveAnim)
		return false;

	if (CheckUpdateStateTime(fTimeDelta))
	{
		if (false == findPlayer)
			findPlayer = SearchPlayer();

		if (findPlayer)
		{
			// CHASE상태 일때
			if (MONSTER_STATE::MS_CHASE & state)
			{
				if (IsTargetInRollRange())
				{
					if (canRollBack && ((MONSTER_STATE::MS_ROLL_RIGHT ^ state) && (MONSTER_STATE::MS_ROLL_LEFT ^ state) && (MONSTER_STATE::MS_ROLL_BACK ^ state)))
					{
						SetForceState(MONSTER_STATE::MS_ROLL_BACK);
					}
					else
					{
						if ((MONSTER_STATE::MS_ROLL_RIGHT ^ state) && (MONSTER_STATE::MS_ROLL_LEFT ^ state))
						{
							_int iRand = rand() % 2;
							MONSTER_STATE eRollState = iRand == 0 ? MONSTER_STATE::MS_ROLL_LEFT : MONSTER_STATE::MS_ROLL_RIGHT;
							SetForceState(eRollState);
						}
					}

					return true;
				}
				else if (IsTargetInMinDistance() && (MONSTER_STATE::MS_MOVE_BACK ^ state))
				{
					SetForceState(MONSTER_STATE::MS_MOVE_BACK);
					return true;
				}
				// 타겟까지의 거리가 공격 범위보다는 크고 AmingRange 보다는 작을 때
				else if (IsTargetInAimingRange() && (MONSTER_STATE::MS_MOVE_FRONT ^ state) && (MONSTER_STATE::MS_MOVE_LEFT ^ state) && (MONSTER_STATE::MS_MOVE_RIGHT ^ state))
				{
					_int iRand = rand() % 3;

					if (0 == iRand)
						SetForceState(MONSTER_STATE::MS_MOVE_FRONT);
					else if (1 == iRand)
						SetForceState(MONSTER_STATE::MS_MOVE_LEFT);
					else if (2 == iRand)
						SetForceState(MONSTER_STATE::MS_MOVE_RIGHT);

					// SetForceState(MONSTER_STATE::MS_MOVE_FRONT);
					return true;
				}
				// 타겟까지의 거리가 MinDistance보다는 크고 AttackRange중 쿨타임 중이 아닌 공격 범위 안에 있을 때
				else if (IsTargetInAttackRange() && (MONSTER_STATE::MS_ATTACK ^ state))
				{
					SetForceState(MONSTER_STATE::MS_ATTACK);
					return true;
				}
			}
			// 앞으로 걷는 중일 때 Aiming 범위 안에 들어와서 걷는다.
			else if (MONSTER_STATE::MS_MOVE_FRONT & state)
			{
				if (IsTargetInAttackRange() && (MONSTER_STATE::MS_ATTACK ^ state))
				{
					SetForceState(MONSTER_STATE::MS_ATTACK);
					return true;
				}
				
			}
			// 앞으로 걷는 중일 때 Aiming 범위 안에 들어와서 걷는다.
			else if (MONSTER_STATE::MS_MOVE_LEFT & state)
			{
				if (IsTargetInAttackRange() && (MONSTER_STATE::MS_ATTACK ^ state))
				{
					SetForceState(MONSTER_STATE::MS_ATTACK);
					return true;
				}

			}
			// 앞으로 걷는 중일 때 Aiming 범위 안에 들어와서 걷는다.
			else if (MONSTER_STATE::MS_MOVE_RIGHT & state)
			{
				if (IsTargetInAttackRange() && (MONSTER_STATE::MS_ATTACK ^ state))
				{
					SetForceState(MONSTER_STATE::MS_ATTACK);
					return true;
				}

			}
			else if (MONSTER_STATE::MS_MOVE_BACK & state)
			{
				
			}

			if (MONSTER_STATE::MS_IDLE & state)
			{
				SetForceState(MONSTER_STATE::MS_CHASE);
				return true;
			}
			else if (GetDistanceFromMonsterToTarget(targetPlayer) >= aimingRange && (MONSTER_STATE::MS_CHASE ^ state))
			{
				SetForceState(MONSTER_STATE::MS_CHASE);
				return true;
			}
		}
		else
		{
			// 플레이어 못찾았다면 IDLE로 되돌린다.
			findPlayer = false;
			SetForceState(MONSTER_STATE::MS_IDLE);
		}
	}

	return false;
}

// 내적의 결과에 따라서 true, false반환한다. 0~1사이라면 true반환 하여 찾았다고 해준다.
_bool MonsterBase::SearchPlayer()
{
	targetPlayer = dynamic_cast<Player*>(gameInstance->FindLastObjectInLayer(LEVEL_GAMEPLAY, levelIndex, TEXT("A")));
	if (nullptr == targetPlayer)
		return false;

	_vector vTargetDir = GetDirectionToTarget(targetPlayer);
	
	_vector vMonsterLook;
	vMonsterLook = XMVector4Normalize(transformCom->GetTransformState(Transform::STATE_LOOK));

	_vector vDotResult = XMVector4Dot(vMonsterLook, vTargetDir);
	_float vDotRet = XMVectorGetX(vDotResult);

	if (0.f <= vDotRet && vDotRet <= 1.f)
		return true;

	return false;
}

void MonsterBase::RotateMonsterToPlayer(_float fTimeDelta)
{
	// TODO
	_vector vTargetDir, vMonsterLook;
	vTargetDir = GetDirectionToTarget(targetPlayer);
	vTargetDir = XMVector3Normalize(XMVectorSet(XMVectorGetX(vTargetDir), 0.0f, XMVectorGetZ(vTargetDir), 0.0f));

	vMonsterLook = XMVector3Normalize(transformCom->GetTransformState(Transform::STATE_LOOK));
	vMonsterLook = XMVector3Normalize(XMVectorSet(XMVectorGetX(vMonsterLook), 0.0f, XMVectorGetZ(vMonsterLook), 0.0f));
	
	_float fDot = XMVectorGetX(XMVector3Dot(vTargetDir, vMonsterLook));

	// 플레이어와 몬스터의 각도 차이가 거의 없다면, 약 8도 이내라면 그냥 return한다
	// - 이거 때문에 시간 다 잡아 먹음 씨발!! -> 이거 예외 안넣으면 덜덜덜 떨린다.
	if (fabs(fDot) >= 0.99f)
		return;

	_float fMinus = 1.f;

	// 두 축에 직교하는 벡터가 나온다. 이 직교하는 벡터의 Y성분이 음수라면 몬스터 기준으로 플레이어가 왼쪽에 있는 것이고 그게 아니라면 오른쪽에 있는 것이다.
	_vector vCross = XMVector3Cross(vMonsterLook, vTargetDir);
	if (XMVectorGetY(vCross) < 0.f)
	{
		fMinus = fMinus * -1.f;
	}
	
	transformCom->Turn(transformCom->GetTransformState(Transform::STATE_UP), fTimeDelta * fMinus);
}

_vector MonsterBase::GetTargetPos(GameObject* pTarget)
{
	_vector vTargetPos = static_cast<Transform*>(pTarget->GetComponent(TEXT("Com_Transform")))->GetTransformState(Transform::STATE_POS);
	return vTargetPos;
}

_float MonsterBase::GetDistanceFromMonsterToTarget(GameObject* pTarget)
{
	_vector vTargetPos = GetTargetPos(pTarget);
	vTargetPos.m128_f32[1] = 0.f;
	_vector vPos = transformCom->GetTransformState(Transform::STATE_POS);
	return XMVectorGetX(XMVector3Length(vTargetPos - vPos));
}

_vector MonsterBase::GetDirectionToTarget(GameObject* pTarget)
{
	_vector vTargetPos = GetTargetPos(pTarget);
	_vector vPos = transformCom->GetTransformState(Transform::STATE_POS);
	return XMVector3Normalize(vTargetPos - vPos);
}

_vector MonsterBase::GetPlayerPos()
{
	if (targetPlayer)
		return static_cast<Transform*>(targetPlayer->GetComponent(TEXT("Com_Transform")))->GetTransformState(Transform::STATE_POS);

	return _vector{};
}

_float MonsterBase::GetDistanceFromMonsterToPlayer()
{
	if (targetPlayer)
	{
		_vector vTargetPos = GetTargetPos(targetPlayer);
		_vector vPos = transformCom->GetTransformState(Transform::STATE_POS);
		return XMVectorGetX(XMVector3Length(vTargetPos - vPos));
	}
		
	return _float{0.f};
}

_vector MonsterBase::GetDirectionToPlayer()
{
	if (targetPlayer)
	{
		_vector vTargetPos = GetPlayerPos();
		_vector vPos = transformCom->GetTransformState(Transform::STATE_POS);
		return XMVector3Normalize(vTargetPos - vPos);
	}
	return _vector{};
}


_bool MonsterBase::IsTargetInAttackRange()
{
	_float fDistance = GetDistanceFromMonsterToTarget(targetPlayer);

	// 구를 수 있는데 RollRange보다 Dist가 작다면 false
	if (canRoll && fDistance <= rollRange)
		return false;

	// 0.f != m_fMinDistanceFromTarget : FarRangeAttack 몬스터이다.
	// - fDistance가 m_fMinDistanceFromTarget 보다 더 작다면 공격을 못하는 범위안에 있다. 즉, 너무 가깝다 -> 내가 그냥 공격 못하도록 막는다.
	if (0.f != minDistanceFromTarget && fDistance < minDistanceFromTarget)
		return false;
	
	for (_int i = 0; i < numAttackRanges; ++i)
	{
		if (fDistance <= attackRanges[i])
		{
			if (false == IsAttackAnimIndexInCoolTime(i))
			{
				attackAnimIndex = i;
				return true;
			}
			// true라면 현재 쿨탐임 중이기 때문에 continue로 다른 공격 인덱스를 찾는다.
			else
				continue;
		}
	}

	// 전부다 쿨 타임중이라면 false를 반환하여 공격 상태가 못 되도록 해준다.
	return false;
}

_bool MonsterBase::IsTargetInLookRange()
{
	_vector vLook = transformCom->GetTransformState(Transform::STATE_LOOK);
	_vector vTargetDir = GetDirectionToTarget(targetPlayer);

	_float fDot = XMVectorGetX(XMVector3Dot(vLook, vTargetDir));

	_float fCos20 = cosf(XMConvertToRadians(30.0f));
	if (fDot >= fCos20)
		return true;

	return false;
}

_bool MonsterBase::IsTargetInRollRange()
{
	if (!canRoll)
		return false;

	_float vDistance = GetDistanceFromMonsterToTarget(targetPlayer);

	// 가장 짧은 공격 범위보다 Distance가 더 작다면 '구른다'
	if (vDistance <= rollRange)
		return true;
	return false;
}

_bool MonsterBase::IsTargetInAimingRange()
{
	_float fDistFromTarget = GetDistanceFromMonsterToTarget(targetPlayer);

	if (minDistanceFromTarget > fDistFromTarget)
		return false;

	if (0 != aimingRange && fDistFromTarget > aimingRange)
		return false;

	// 공격 범위 안에 있는 어떤 공격 범위보다 더 작은게 있다면 false를 반환한다.
	for (_int i = 0; i < numAttackRanges; ++i)
		if (fDistFromTarget < attackRanges[i])
			return false;
	
	return true;
}

_bool MonsterBase::IsTargetInMinDistance()
{
	_float fDist = GetDistanceFromMonsterToTarget(targetPlayer);

	if (rollRange > fDist)
		return false;

	if (0.f != minDistanceFromTarget && fDist <= minDistanceFromTarget)
		return true;
	return false;
}

void MonsterBase::CheckHP()
{
	auto pObj = gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, levelIndex, TEXT("A"));
	if (pObj)
	{
		_uint iModel = static_cast<Player*>(pObj)->GetCurrentModelIndex();
		if (iModel == 2)
			hp -= 100;
		else
			hp -= 25;
	}

	hpVerticalRatio = (_float)(hp / maxHP);


	if (hp <= 0)
	{
		hp = 0;
		dead = true;

		if (deadOnce)
		{
			deadOnce = false;
			gameInstance->PlaySoundEffect(TEXT("MonsterDead.mp3"), 1.f);
		}
	}
	else
	{
		if (damageSoundOnce)
		{
			damageSoundOnce = false;
			gameInstance->PlaySoundEffect(TEXT("MonsterHit.mp3"), 1.f);
		}
	}

	UpdateHPBar();
}

void MonsterBase::CheckColPlayerBullet()
{
	// if (m_pGameInst->CheckIntersectInLayer(m_iLevelIndex, TEXT("Layer_PlayerBullet"), m_pColliderCom, m_HitResult))
	// {
	// 	StartMonsterHitEffect();
	// 	StartMonsterHitParticle();
	// 	CheckHP();
	// }
}

void MonsterBase::StartMonsterHitEffect(PROJECTILE_TYPE eType)
{
	Transform* pCom = static_cast<Transform*>(gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, levelIndex, TEXT("A"))->GetComponent(TEXT("Com_Transform")));
	_vector vPlayerPos = pCom->GetTransformState(Transform::STATE_POS); // Dst
	_vector vNotAccuartePos = XMLoadFloat3(&hitRet.vHitPos);
	_vector vDir = vNotAccuartePos - vNotAccuartePos;
	vDir = XMVector3Normalize(vDir);
	CalNotAccuarteHitPosAndNormal(vPlayerPos, vNotAccuartePos, vDir, hitRet.vHitPos, hitRet.vNormal);



	switch (eType)
	{
	case Client::PROJECTILE_TYPE::PJ_DEFAULT:
	{
		EffectManager::GetInstance()->ActiveEffect(EffectManager::PROJECTILE_WALL_HIT, hitRet);
		EffectManager::GetInstance()->ActiveEffect(EffectManager::PROJECTILE_MONSTER_HIT, hitRet);
	}
		break;
	case Client::PROJECTILE_TYPE::PJ_1004:
	{
		EffectManager::GetInstance()->ActiveEffect(EffectManager::CIRCLE_1004, hitRet);
		EffectManager::GetInstance()->ActiveEffect(EffectManager::SPHERE_1004, hitRet);
	}
		break;
	case Client::PROJECTILE_TYPE::PJ_1503_DEFAULT:
	{
		EffectManager::GetInstance()->ActiveEffect(EffectManager::BULLET_HIT03, hitRet);
	}
		break;
	case Client::PROJECTILE_TYPE::PJ_1508_DEFAULT:
	{
		EffectManager::GetInstance()->ActiveEffect(EffectManager::BULLET_HIT04, hitRet);
	}
		break;
	case Client::PROJECTILE_TYPE::PJ_END:
		break;
	default:
		break;
	}


}

void MonsterBase::StartMonsterHitParticle(PROJECTILE_TYPE eType)
{
	Transform* pCom = static_cast<Transform*>(gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, levelIndex, TEXT("A"))->GetComponent(TEXT("Com_Transform")));
	_vector vPlayerPos = pCom->GetTransformState(Transform::STATE_POS); // Dst
	_vector vNotAccuartePos = XMLoadFloat3(&hitRet.vHitPos);
	_vector vDir = vNotAccuartePos - vNotAccuartePos;
	vDir = XMVector3Normalize(vDir);
	CalNotAccuarteHitPosAndNormal(vPlayerPos, vNotAccuartePos, vDir, hitRet.vHitPos, hitRet.vNormal);

	switch (eType)
	{
	case Client::PROJECTILE_TYPE::PJ_DEFAULT:
	{
		ParticleManager::GetInstance()->ActiveParticle(ParticleManager::PARTICLE_TYPE::MONSTER_HIT, hitRet);

	}
	break;
	case Client::PROJECTILE_TYPE::PJ_1004:
	{
	
	}
	break;
	case Client::PROJECTILE_TYPE::PJ_1503_DEFAULT:
		break;
	case Client::PROJECTILE_TYPE::PJ_1508_DEFAULT:
		break;
	case Client::PROJECTILE_TYPE::PJ_END:
		break;
	default:
		break;
	}

}

void MonsterBase::CalHitPosAndNormal(_fvector vPlayerPos, _fvector vPlayerToBulletDir, PROJECTILE_TYPE eType)
{
	BoundingAABB* pAABB = static_cast<BoundingAABB*>(colliderCom->GetBoundingRaw());
	if (nullptr == pAABB)
		return;

	_float fDist = 0.f;
	_vector vHitPos = {};
	if (pAABB->GetBounding()->Intersects(vPlayerPos, vPlayerToBulletDir, fDist))
		vHitPos = vPlayerPos + vPlayerToBulletDir * fDist;

	_float3 vCenter = const_cast<BoundingAABB*>(pAABB)->GetBounding()->Center;
	_float3 vExtents = const_cast<BoundingAABB*>(pAABB)->GetBounding()->Extents;
	_float3 vMin = const_cast<BoundingAABB*>(pAABB)->GetMin();
	_float3 vMax = const_cast<BoundingAABB*>(pAABB)->GetMax();

	// 충돌 지점과 AABB 중심의 상대 위치 계산
	_float3 vTempHitPos;
	XMStoreFloat3(&vTempHitPos, vHitPos);
	_float3 vRelativePos = { vTempHitPos.x - vCenter.x, vTempHitPos.y - vCenter.y, vTempHitPos.z - vCenter.z };

	// 노말 벡터 초기화
	_float3 vNormal = { 0.0f, 0.0f, 0.0f };

	// 충돌 방향을 기준으로 가장 가까운 축 계산
	if (abs(vRelativePos.x) / vExtents.x > abs(vRelativePos.y) / vExtents.y && abs(vRelativePos.x) / vExtents.x > abs(vRelativePos.z) / vExtents.z)
	{
		// X축 방향
		vNormal = (vRelativePos.x > 0) ? _float3(1, 0, 0) : _float3(-1, 0, 0);
	}
	else if (abs(vRelativePos.y) / vExtents.y > abs(vRelativePos.z) / vExtents.z)
	{
		// Y축 방향
		vNormal = (vRelativePos.y > 0) ? _float3(0, 1, 0) : _float3(0, -1, 0);
	}
	else
	{
		// Z축 방향
		vNormal = (vRelativePos.z > 0) ? _float3(0, 0, 1) : _float3(0, 0, -1);
	}

	XMStoreFloat3(&hitRet.vHitPos, vHitPos);
	hitRet.vNormal = vNormal;


	StartMonsterHitEffect(eType);
	StartMonsterHitParticle(eType);

	CheckHP();


	// 스크린 좌표
	{
		_vector vScreenPos = CalScreenPosFromWorldPos(vHitPos);

		_int iColor = _int(gameInstance->ComputeRandom(0.f, 1.999f));
		_int iRand = _int(gameInstance->ComputeRandom(100.f, 99999.f));
		
		// cout << "SetDamageFont : " << iColor << endl;
		gameInstance->SetDamageFont(iRand, iColor, XMVectorGetX(vScreenPos), XMVectorGetY(vScreenPos));

		// cout << "맞은 부분 SX : " << XMVectorGetX(vScreenPos) << " SY : " << XMVectorGetY(vScreenPos) << endl;
	}


}

_vector MonsterBase::GetSocketWorldPos()
{
	if (partObjects[PART_WEAPON])
	{
		_matrix SocketWorldMatrix = static_cast<MonsterWeaponBase*>(partObjects[PART_WEAPON].get())->GetSocketWorldMatrix();
		return SocketWorldMatrix.r[3];
	}
	return _vector{};
}

void MonsterBase::UpdateHPBar()
{
	if (hpBarNames.size() != 3)
		return;

	_int iMaxHP = maxHP;
	_int iHalf = iMaxHP / 2;
	_int iCurHP = hp;

	// 절반 보다 큰 경우
	if (iCurHP > iHalf)
	{
		UIHPBar* pUIHPUp = static_cast<UIHPBar*>(gameInstance->GetEleUIFromPanel(hpBarNames[0], hpBarNames[1]));
		UIHPBar* pUIHPDown = static_cast<UIHPBar*>(gameInstance->GetEleUIFromPanel(hpBarNames[0], hpBarNames[2]));

		if (GetObjectTag() == "Boss")
		{
			pUIHPUp->SetHPValPlayer(iCurHP % iHalf);
			pUIHPDown->SetHPValPlayer(iHalf);
			return;
		}



		pUIHPUp->SetHPVal(iCurHP % iHalf);
		pUIHPDown->SetHPVal(iHalf);
	}
	// 절반과 같거나 작은 경우
	else
	{
		UIHPBar* pUIHPUp = static_cast<UIHPBar*>(gameInstance->GetEleUIFromPanel(hpBarNames[0], hpBarNames[1]));
		UIHPBar* pUIHPDown = static_cast<UIHPBar*>(gameInstance->GetEleUIFromPanel(hpBarNames[0], hpBarNames[2]));

		if (GetObjectTag() == "Boss")
		{
			pUIHPUp->SetHPValPlayer(0);
			pUIHPDown->SetHPValPlayer(iCurHP);
			return;
		}
		

		pUIHPUp->SetHPVal(0);
		pUIHPDown->SetHPVal(iCurHP);
	}

}

void MonsterBase::ForceDead()
{
	hp = 0;
	if (hp <= 0)
	{
		hp = 0;
		dead = true;
	}

	UpdateHPBar();
}

_vector MonsterBase::CalScreenPosFromWorldPos(_fvector vWorldPos)
{
	auto ViewDesc = gameInstance->GetViewPortDesc();
	_matrix View = gameInstance->GetTransformMatrix(CameraMatrices::D3DTS_VIEW);
	_matrix Proj = gameInstance->GetTransformMatrix(CameraMatrices::D3DTS_PROJ);

	_vector vViewPos = XMVector4Transform(vWorldPos, View);
	_vector vClipSpace = XMVector4Transform(vViewPos, Proj);

	// 뷰 스페이스 상의 Z값
	_float fW = XMVectorGetW(vClipSpace);

	// Z나누기 수행
	vClipSpace = XMVectorSetX(vClipSpace, XMVectorGetX(vClipSpace) / fW);
	vClipSpace = XMVectorSetY(vClipSpace, XMVectorGetY(vClipSpace) / fW);

	_vector vNDC = vClipSpace;

	return { (XMVectorGetX(vNDC) + 1.f) * ViewDesc.Width * 0.5f, -(XMVectorGetY(vNDC) - 1.f) * ViewDesc.Height * 0.5f };
}

void MonsterBase::PlayWalkSound(_float fTimeDelta)
{
	curDist = GetDistanceFromMonsterToPlayer();
	if (curDist <= maxDist)
	{
		ratio = 1.f - (curDist / maxDist);
		ratio = min(ratio, 0.65f);

		if ((state & MS_CHASE))
		{
			walkAcc += fTimeDelta;
			if (walkAcc >= 0.3f)
			{
				walkAcc = 0.f;
				if (walkIdx++ == 0)
				{
					gameInstance->PlaySoundEffect(TEXT("MonsterWalk1.mp3"), ratio);
				}

				if (walkIdx++ == 1)
				{
					gameInstance->PlaySoundEffect(TEXT("MonsterWalk2.mp3"), ratio);
				}

				if (walkIdx == 2)
				{
					gameInstance->PlaySoundEffect(TEXT("MonsterWalk3.mp3"), ratio);
					walkIdx = 0;
				}
			}
		}
		else
		{
			walkAcc = 0.f;
		}
	}
}


HRESULT MonsterBase::ReadyComponents()
{
	return S_OK;
}

HRESULT MonsterBase::ReadyPartObjects()
{
	return S_OK;
}

MonsterBase::~MonsterBase() = default;