#include "pch.h"
#include "GameControls.h"
#include "BossBody.h"
#include "GameInstance.h"
#include "Model.h"
#include "Boss.h"
#include "Texture.h"
#include "UITex.h"
#include "GameInstance.h"

BossBody::BossBody(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:
	MonsterBodyBase(pDevice, pContext)
{
}

BossBody::BossBody(const BossBody& Prototype)
	:
	MonsterBodyBase(Prototype)
{
}

HRESULT BossBody::InitializePrototype()
{
	return S_OK;
}

HRESULT BossBody::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	if (FAILED(ReadyComponents()))
		return E_FAIL;

	InitializeAnimNameAndIndex();

	modelComs[0]->SetTransformationMatriciesFirstTime(GetAnimationIndexByAnimationName("IDLE"));

	_int iIndex = GetAnimationIndexByAnimationName("CHASE");
	modelComs[0]->SetupAnimation(iIndex, Animation::LOOP);

	iIndex = GetAnimationIndexByAnimationName("IDLE");
	modelComs[0]->SetupAnimation(iIndex, Animation::LOOP);
	modelComs[0]->SetCurAnimationIndex(iIndex);

	iIndex = GetAnimationIndexByAnimationName("ACTIVE");
	modelComs[0]->SetupAnimation(iIndex, Animation::ONCE);

	prevTickState = MonsterBase::MONSTER_STATE::MS_DEACTIVE;

	// 
	// m_pGameInst->PlaySoundEffect(TEXT("BossCutSceneJump.mp3"), 1.f);

	
	return S_OK;
}

void BossBody::PriorityUpdate(_float fTimeDelta)
{
	
}

void BossBody::Update(_float fTimeDelta)
{
#ifdef _DEBUG
	if (chargeTest.active)
	{
		auto& model = modelComs[0];
		if (chargeTest.stop)
		{
			model->SetupAnimation(GetAnimationIndexByAnimationName("ACTIVE"), Animation::ONCE);
			model->ResetCurAnimation();
			return;
		}
		if (chargeTest.restart || chargeTest.nextCycle)
		{
			model->ResetInterpolation();
			model->SetupAnimation(GetAnimationIndexByAnimationName("ATTACK02"), Animation::ONCE);
			model->ResetCurAnimation();
		}
		const bool playing = model->UpdateAnimation(fTimeDelta);
		XMStoreFloat4x4(&worldMatrix, transformCom->GetWorldMatrix() * XMLoadFloat4x4(parentMatrix));
		chargeTest.nextCycle = !playing || model->GetAnimation(model->GetCurAnimationIndex())->GetAlertPointName() == "ATTACK02";
		return;
	}
#endif
	// 0.3초마다 갱신한다.
	if (ownerMonster->GetUpdateState())
	{
		// CMonster01의 이전 틱 상태와 현재 상태가 다르다면 상태가 변경된 것이라 간주한다.
		if (prevTickState != *state)
		{
			if (MonsterBase::MONSTER_STATE::MS_DEACTIVE & prevTickState)
			{
				prevPlayAnimIndex = GetAnimationIndexByState(*state);
				ChangeAnimationByAnimIndex(prevPlayAnimIndex, GetAnimationIndexByState(MonsterBase::MONSTER_STATE::MS_ACTIVE));
				prevTickState = *state;
			}
			else
			{
				prevPlayAnimIndex = GetAnimationIndexByState(*state);
				ChangeAnimation(*state);
				prevTickState = *state;
			}
		}
		// 상태는 같은데 애니매이션 인덱스가 변경된 경우가 있는지 살펴본다.
		// 같은 상태에서 애니매이션이 변경되어야 한다. ATTACK01 <-> ATTACK02
		else
		{
			if (MonsterBase::MONSTER_STATE::MS_ATTACK & *state)
			{
				// 상태는 같은데 공격 애니매이션 인덱스가 다른 경우
				_int iCurrentAttackIndex = GetAnimationIndexByAnimationName(GetAnimationNameByState(*state));
				if (prevPlayAnimIndex != iCurrentAttackIndex)
				{
					prevPlayAnimIndex = iCurrentAttackIndex;
					ChangeAnimation(prevPlayAnimIndex, iCurrentAttackIndex, 0);
				}
			}
		}
	}

	isAnimationPlaying = modelComs[GetCurrentModelIndex()]->UpdateAnimation(fTimeDelta);
	XMStoreFloat4x4(&worldMatrix, transformCom->GetWorldMatrix() * XMLoadFloat4x4(parentMatrix));


	if (MonsterBase::MONSTER_STATE::MS_ATTACK & *state)
	{
		if (0 == ownerMonster->GetAttackAnimIndex())
		{
			FindAlertPoint(MonsterBase::MONSTER_STATE::MS_ATTACK, *state, "ATTACK01", "ATTACK01");
			FindAlertPoint(MonsterBase::MONSTER_STATE::MS_ATTACK, *state, "ATTACK01", "SMASH");
		}
		else if (1 == ownerMonster->GetAttackAnimIndex())
			FindAlertPoint(MonsterBase::MONSTER_STATE::MS_ATTACK, *state, "ATTACK02", "ATTACK02");
		else if (2 == ownerMonster->GetAttackAnimIndex())
			FindAlertPoint(MonsterBase::MONSTER_STATE::MS_ATTACK, *state, "ATTACK03", "ATTACK03");
		else if (3 == ownerMonster->GetAttackAnimIndex())
			FindAlertPoint(MonsterBase::MONSTER_STATE::MS_ATTACK, *state, "ATTACK04", "ATTACK04");
	}
	else if (MonsterBase::MONSTER_STATE::MS_ACTIVE & *state)
	{
		FindAlertPoint(MonsterBase::MONSTER_STATE::MS_ACTIVE, *state, "ACTIVE", "ACTIVE");
	}


	if (MonsterBase::MONSTER_STATE::MS_ACTIVE & *state)
	{
		FindAlertPointSounds(MonsterBase::MONSTER_STATE::MS_ACTIVE, *state, "ACTIVE", "ACTIVE_JUMP");

		FindAlertPointSounds(MonsterBase::MONSTER_STATE::MS_ACTIVE, *state, "ACTIVE", "ACTIVE_WEAPON1");
		FindAlertPointSounds(MonsterBase::MONSTER_STATE::MS_ACTIVE, *state, "ACTIVE", "ACTIVE_WEAPON2");
		FindAlertPointSounds(MonsterBase::MONSTER_STATE::MS_ACTIVE, *state, "ACTIVE", "ACTIVE_WEAPON3");
		// FindAlertPoint(CMonsterBase::MONSTER_STATE::MS_ACTIVE, *m_pState, "ACTIVE", "ACTIVE");
	}

	const bool clipFinished = !isAnimationPlaying && !isInterpolationing;
	if (false == isAnimationPlaying)
		AnimationEnd();

	if (ownerMonster->IsDead() && !deathEffectStarted)
	{
		deadAccTime += fTimeDelta;
		const bool fallFinished = (*state & MonsterBase::MONSTER_STATE::MS_BOSS_DEAD) &&
			(clipFinished || modelComs[GetCurrentModelIndex()]->GetAlertPointSoundName() == "DEAD_END");
		if (deadAccTime >= deadMaxTime || (!Client::dissolveBoss && fallFinished))
		{
			deathEffectStarted = true;
			if (Client::dissolveBoss)
				StartNoise();
			else
				EndNoise();
			gameInstance->PlaySoundEffect(TEXT("BossDeadFinal.mp3"), 1.f);
		}
	}

	if (noiseStart)
	{
		noiseAccTime += fTimeDelta;
		if (noiseAccTime >= noiseMaxTime)
		{
			noiseAccTime = 0.f;
			EndNoise();
		}
	}

	CheckAlertPointSoundName();
}

void BossBody::LateUpdate(_float fTimeDelta)
{
	//if (m_bRender)
	//{
	//	_vector vWorldPos = m_pTransformCom->GetTransformState(CTransform::STATE_POS);
	//	if (m_pGameInst->IsInFrustumWorldSpace(vWorldPos))
	//	{
	//		m_pGameInst->AddRenderObject(CRenderer::RG_NONBLEND, this);
	//	}
	//}
	if (render)
		gameInstance->AddRenderObject(Renderer::RG_NONBLEND, this);
}

HRESULT BossBody::Render()
{
	if (FAILED(BindShaderResources()))
		return E_FAIL;

	// 현재 사용하고 있는 모델의 메쉬 개수를 가져온다.
	_uint   iNumMeshes = modelComs[GetCurrentModelIndex()]->GetNumMeshes();

	for (_uint i = 0; i < iNumMeshes; ++i)
	{
		if (noiseStart)
		{
			if (FAILED(modelComs[GetCurrentModelIndex()]->BindMaterial(shaderCom, "g_DiffuseTexture", i, aiTextureType_DIFFUSE)))
				return E_FAIL;

			if (FAILED(modelComs[GetCurrentModelIndex()]->BindBoneMatrices(shaderCom, "g_BoneMatrices", i)))
				return E_FAIL;

			shaderCom->ApplyPass(SkinnedMeshPass::Dissolve);

			modelComs[GetCurrentModelIndex()]->Render(i);
		}
		else
		{
			if (FAILED(modelComs[GetCurrentModelIndex()]->BindMaterial(shaderCom, "g_DiffuseTexture", i, aiTextureType_DIFFUSE)))
				return E_FAIL;

			if (FAILED(modelComs[GetCurrentModelIndex()]->BindBoneMatrices(shaderCom, "g_BoneMatrices", i)))
				return E_FAIL;

			shaderCom->ApplyPass(SkinnedMeshPass::GBufferWithOutlineMask);
			modelComs[GetCurrentModelIndex()]->Render(i);
		}
	}

	return S_OK;
}

void BossBody::InitializeAnimNameAndIndex()
{
	modelComs[0]->SetAnimationName(0, "IDLE");

	modelComs[0]->SetAnimationName(1, "WALKFRONT");
	modelComs[0]->SetAnimationName(2, "WALKRIGHT");
	modelComs[0]->SetAnimationName(3, "WALKBACK");
	modelComs[0]->SetAnimationName(4, "WALKLEFT");
	modelComs[0]->SetAnimationName(5, "CHASE");

	// 등장 애니매이션
	modelComs[0]->SetAnimationName(6, "ACTIVE");
	{
		Animation* pActiveAnim = modelComs[0]->GetAnimation(6);

		pActiveAnim->InsertAlertPointSound("ACTIVE_JUMP", 1.0f);
		pActiveAnim->InsertAlertPointSound("ACTIVE_WEAPON1", 2.5f);
		pActiveAnim->InsertAlertPointSound("ACTIVE_WEAPON2", 2.6f);
		pActiveAnim->InsertAlertPointSound("ACTIVE_WEAPON3", 2.8f);
		pActiveAnim->InsertAlertPointSound("ACTIVE_ROAR", 4.5f);

		pActiveAnim->InsertAlertPoint("ACTIVE", 6.f);
	}

	modelComs[0]->SetAnimationName(7, "DEAD");
	{
		Animation* pAnimDead = modelComs[0]->GetAnimation(7);
		pAnimDead->InsertAlertPointSound("DEAD_START", 0.2f);
		pAnimDead->InsertAlertPointSound("DEAD_END", 3.8f);
		// pAnimDead->InsertAlertPointSound("DEAD_FINAL", 9.f);

	}

	modelComs[0]->SetAnimationName(8, "JUMPSTART");
	modelComs[0]->SetAnimationName(9, "JUMPEND");
	modelComs[0]->SetAnimationName(10, "GETHITRIGHT");
	modelComs[0]->SetAnimationName(11, "GETHITLEFT");
	// m_pModelComs[0]->SetAnimationName(12, "CHARGEHP");			// <- HP 채우는 스킬
	modelComs[0]->SetAnimationName(12, "ATTACK04");				// <- HP 채우는 스킬
	Animation* pAttack04 = modelComs[0]->GetAnimation(12);
	pAttack04->InsertAlertPoint("ATTACK04", 1.25f);

	{
		pAttack04->InsertAlertPointSound("SPAWN_STATR", 0.5f);
		pAttack04->InsertAlertPointSound("SPAWN_END",  1.5f);
	}



	modelComs[0]->SetAnimationName(13, "ATTACK01");			//	즉사 판정, 점프 양손 내려찍기 공격, 범위 공격
	Animation* pAttack01 = modelComs[0]->GetAnimation(13);
	pAttack01->InsertAlertPoint("ATTACK01", 0.7f);
	pAttack01->InsertAlertPoint("SMASH", 1.8f);
	{
		pAttack01->InsertAlertPointSound("ATTACK01_START_ROAR", 0.3f);
		pAttack01->InsertAlertPointSound("ATTACK01_SMASH", 1.3f);


		pAttack01->InsertAlertPointSound("ATTACK01_SMASH_END", 1.5f);

	}


	modelComs[0]->SetAnimationName(14, "ATTACK02");			//	돌덩이 던지기 공격, 원기옥 모으듯이 공격함, 원거리 공격
	Animation* pAttack02 = modelComs[0]->GetAnimation(14);
	pAttack02->InsertAlertPoint("ATTACK02", 1.7f);
	{
		pAttack02->InsertAlertPointSound("BOSS_ROCK_S_ROAR", 0.2f);
		pAttack02->InsertAlertPointSound("BOSS_ROCK_GATHER", 0.8f);
		pAttack02->InsertAlertPointSound("BOSS_ROCK_E_ROAR", 1.5f);
	}

	modelComs[0]->SetAnimationName(15, "ATTACK03");			//	한손으로 바닥 내려찍기 공격, 근거리
	Animation* pAttack03 = modelComs[0]->GetAnimation(15);
	pAttack03->InsertAlertPoint("ATTACK03", 1.f);
	{
		pAttack03->InsertAlertPointSound("ATTACK03_ROAR", 0.2f);
		pAttack03->InsertAlertPointSound("ATTACK03_SMASH", 0.8f);
	}


	//m_pModelComs[0]->SetAnimationName(16, "ATTACK04READY");		//	원거리 공격 준비자세, 미사일 발사, 원거리 공격
	//CAnimation* pAttack04Ready = m_pModelComs[0]->GetAnimation(16);
	//pAttack04Ready->InsertAlertPoint("ATTACK04READY", 1.f);


	//m_pModelComs[0]->SetAnimationName(17, "ATTACK04FIRE");		//	원거리 공격 준비자세, 미사일 발사, 원거리 공격
	//CAnimation* pAttack04Fire = m_pModelComs[0]->GetAnimation(17);
	//pAttack04Fire->InsertAlertPoint("ATTACK04FIRE", 0.5f);


	//m_pModelComs[0]->SetAnimationName(18, "ATTACK04END");		//	원거리 공격 End
	//CAnimation* pAttack04End = m_pModelComs[0]->GetAnimation(18);
	//pAttack04End->InsertAlertPoint("ATTACK04END", 1.f);

	
	modelsAnimationNames[0].insert({ "IDLE", 0 });
	modelsAnimationNames[0].insert({ "WALKFRONT", 1 });
	modelsAnimationNames[0].insert({ "WALKRIGHT", 2 });
	modelsAnimationNames[0].insert({ "WALKBACK", 3 });
	modelsAnimationNames[0].insert({ "WALKLEFT", 4 });
	modelsAnimationNames[0].insert({ "CHASE", 5 });
	modelsAnimationNames[0].insert({ "ACTIVE", 6 });
	modelsAnimationNames[0].insert({ "DEAD", 7 });
	modelsAnimationNames[0].insert({ "JUMPSTART", 8 });
	modelsAnimationNames[0].insert({ "JUMPEND", 9 });
	modelsAnimationNames[0].insert({ "GETHITRIGHT", 10 });
	modelsAnimationNames[0].insert({ "GETHITLEFT", 11 });
	// m_ModelsAnimationNames[0].insert({ "CHARGEHP", 12 });
	modelsAnimationNames[0].insert({ "ATTACK04", 12 });
	modelsAnimationNames[0].insert({ "ATTACK01", 13 });
	modelsAnimationNames[0].insert({ "ATTACK02", 14 });
	modelsAnimationNames[0].insert({ "ATTACK03", 15 });
	//m_ModelsAnimationNames[0].insert({ "ATTACK04READY", 16 });
	//m_ModelsAnimationNames[0].insert({ "ATTACK04FIRE", 17 });
	//m_ModelsAnimationNames[0].insert({ "ATTACK04END", 18 });


	attackAlertChecks.insert({ "ACTIVE", false });
	attackAlertChecks.insert({ "DEAD", false });

	attackAlertChecks.insert({ "ATTACK01", false });
	attackAlertChecks.insert({ "SMASH", false });
	attackAlertChecks.insert({ "ATTACK02", false });
	attackAlertChecks.insert({ "ATTACK03", false });
	attackAlertChecks.insert({ "ATTACK04", false });
}

void BossBody::AnimationEnd(_uint iCurrentModelIndex)
{
	_int iCurrentEndAnimIndex = GetAnimationIndexByState(*state);

	if (false == isInterpolationing)
	{
		if (MonsterBase::MONSTER_STATE::MS_ATTACK & *state)
		{
			string strName = GetAnimationNameByAnimationIndex(iCurrentEndAnimIndex);
			if (strName == "ATTACK01")
			{
				ResetAttackAlert("ATTACK01");
				ResetAttackAlert("SMASH");
			}
			else
				ResetAttackAlert(strName);

			modelComs[0]->ResetCurAnimation();
			ownerMonster->SubState(MonsterBase::MONSTER_STATE::MS_ATTACK);
			ownerMonster->AddState(MonsterBase::MONSTER_STATE::MS_IDLE);
			prevPlayAnimIndex = GetAnimationIndexByState(MonsterBase::MONSTER_STATE::MS_IDLE);
		}
	}

	if (isInterpolationing)
	{
		// m_pModelComs[0]->ResetCurrentAnimation(); // 이거 주석해제 하면 모든 애니매이션이 두번 재생된다.
		isInterpolationing = false;
	}
}

string BossBody::GetAnimationNameByState(_uint iState)
{
	if (MonsterBase::MONSTER_STATE::MS_IDLE & iState)
		return "IDLE";
	else if (MonsterBase::MONSTER_STATE::MS_CHASE & iState)
		return "CHASE";
	else if (MonsterBase::MONSTER_STATE::MS_ATTACK & iState)
	{
		_int iCurrentAttackAnimIndex = ownerMonster->GetAttackAnimIndex();
		if (Boss::ATTACK_INDEX::ATTACK01 == iCurrentAttackAnimIndex)
			return "ATTACK01";
		else if (Boss::ATTACK_INDEX::ATTACK02 == iCurrentAttackAnimIndex)
			return "ATTACK02";
		else if (Boss::ATTACK_INDEX::ATTACK03 == iCurrentAttackAnimIndex)
			return "ATTACK03";
		else if (Boss::ATTACK_INDEX::ATTACK04 == iCurrentAttackAnimIndex)
			return "ATTACK04";
	}
	else if (MonsterBase::MONSTER_STATE::MS_DEACTIVE & iState)
		return "SPAWN";
	else if (MonsterBase::MONSTER_STATE::MS_GETHIT & iState)
		return "GETHIT";
	else if (MonsterBase::MONSTER_STATE::MS_ACTIVE & iState)
		return "ACTIVE";
	else if (MonsterBase::MONSTER_STATE::MS_DEACTIVE & iState)
		return "DEACTIVE";
	else if (MonsterBase::MONSTER_STATE::MS_BOSS_DEAD & iState)
		return "DEAD";

	return "NONE";
}

_bool BossBody::IsUsedAttackAlert(string strAlertName)
{
	_bool bRet = false;
	auto it = find_if(attackAlertChecks.begin(), attackAlertChecks.end(), [&](auto& pair)
		{
			if (strAlertName == pair.first) // std::string의 == 연산자 사용
			{
				if (pair.second)
					bRet = true;
				return true; // 조건이 충족되면 true를 반환해 반복을 중단
			}
			return false;
		});

	if (it == attackAlertChecks.end())
		return true;
	return bRet;
}

void BossBody::ResetAttackAlert(string strAlertName)
{
	auto it = find_if(attackAlertChecks.begin(), attackAlertChecks.end(), [&strAlertName](auto& pair)
		{
			if (strAlertName == pair.first) // std::string의 == 연산자 사용
			{
				pair.second = false;
				return true; // 조건이 충족되면 true를 반환해 반복을 중단
			}
			return false;
		});
}

void BossBody::UseAttackAlert(string strAlertName)
{
	auto it = find_if(attackAlertChecks.begin(), attackAlertChecks.end(), [&strAlertName](auto& pair)
		{
			if (strAlertName == pair.first) // std::string의 == 연산자 사용
			{
				pair.second = true;
				return true; // 조건이 충족되면 true를 반환해 반복을 중단
			}
			return false;
		});
}

void BossBody::FindAlertPoint(_uint iMonsterState, _uint iState, string strCompAnimName, string AlertPointName)
{
	if (iMonsterState & iState)
	{
		_int iCurAttackAnimIndex = GetAnimationIndexByState(iState);
		if (false == strcmp(strCompAnimName.c_str(), GetAnimationNameByAnimationIndex(iCurAttackAnimIndex).c_str()))
		{
			string strCurrentAlertName = modelComs[GetCurrentModelIndex()]->GetAnimation(iCurAttackAnimIndex)->GetAlertPointName();
			if (false == strcmp(AlertPointName.c_str(), strCurrentAlertName.c_str()) && false == IsUsedAttackAlert(AlertPointName))
			{
				ownerMonster->SetAlertPointName(AlertPointName);
				UseAttackAlert(AlertPointName);
			}
		}
	}
}

void BossBody::FindAlertPointSounds(_uint iMonsterState, _uint iState, string strCompAnimName, string AlertPointName)
{
	if (iMonsterState & iState)
	{
		_int iCurAttackAnimIndex = GetAnimationIndexByState(iState);
		if (false == strcmp(strCompAnimName.c_str(), GetAnimationNameByAnimationIndex(iCurAttackAnimIndex).c_str()))
		{
			string strCurrentAlertName = modelComs[GetCurrentModelIndex()]->GetAnimation(iCurAttackAnimIndex)->GetAlertPointName();
			if (false == strcmp(AlertPointName.c_str(), strCurrentAlertName.c_str()))
			{
				// m_pOwnerMonster->SetAlertPointName(AlertPointName);
				// UseAttackAlert(AlertPointName);

				// Active
				{
					/*if (AlertPointName == "ACTIVE_JUMP")
					{
						m_pGameInst->PlaySoundEffect(TEXT("BossCutSceneJump.mp3"), 1.f);
					}

					if (AlertPointName == "ACTIVE_WEAPON1" || AlertPointName == "ACTIVE_WEAPON2" || AlertPointName == "ACTIVE_WEAPON3")
					{
						m_pGameInst->PlaySoundEffect(TEXT("BossCutSceneWeapon.mp3"), 1.f);
					}

					if (AlertPointName == "ACTIVE_ROAR")
					{
						m_pGameInst->PlaySoundEffect(TEXT("BossCutSceneRoar.mp3"), 1.f);
					}*/
				}
				

				// ACTIVE_ROAR
			}
		}
	}
}

void BossBody::CheckAlertPointSoundName()
{
	string strCurName = modelComs[GetCurrentModelIndex()]->GetAlertPointSoundName();

	if (prevAlertName == strCurName)
		return;


	_int iCurAttackAnimIndex = GetAnimationIndexByState(*state);
	string str = GetAnimationNameByAnimationIndex(iCurAttackAnimIndex, GetCurrentModelIndex());

	// Active
	{

		if (str == "ACTIVE")
		{
			if (strCurName == "ACTIVE_JUMP")
				gameInstance->PlaySoundEffect(TEXT("BossCutSceneJump.mp3"), 1.f);

			if (strCurName == "ACTIVE_WEAPON1")
				gameInstance->PlaySoundEffect(TEXT("BossCutSceneWeapon.mp3"), 1.f);

			if (strCurName == "ACTIVE_WEAPON2")
				gameInstance->PlaySoundEffect(TEXT("BossCutSceneWeapon.mp3"), 1.f);

			if (strCurName == "ACTIVE_WEAPON3")
				gameInstance->PlaySoundEffect(TEXT("BossCutSceneWeapon.mp3"), 1.f);

			if (strCurName == "ACTIVE_ROAR")
				gameInstance->PlaySoundEffect(TEXT("BossCutSceneRoar.mp3"), 1.f);
		}
	}
	
	// 몬스터 스폰 공격
	{
		if (str == "ATTACK04")
		{
			if (strCurName == "SPAWN_STATR")
				gameInstance->PlaySoundEffect(TEXT("BossMonsterSpawnStart.mp3"), 1.f);

			if (strCurName == "SPAWN_END")
				gameInstance->PlaySoundEffect(TEXT("BossMonsterSpawnEnd.mp3"), 1.f);

		}

		// return;
	}

	// 돌덩이 던지는 공격
	{
		
		if (str == "ATTACK02")
		{
			if (strCurName == "BOSS_ROCK_S_ROAR")
				gameInstance->PlaySoundEffect(TEXT("BossRockStartRoar.mp3"), 1.f);

			if (strCurName == "BOSS_ROCK_GATHER")
				gameInstance->PlaySoundEffect(TEXT("BossRockGather.mp3"), 1.f);

			if (strCurName == "BOSS_ROCK_E_ROAR")
				gameInstance->PlaySoundEffect(TEXT("BossRockEndRoar.mp3"), 1.f);
		}
	}


	// ATTACK01
	// 날아서 양손 찍기
	{
		if (str == "ATTACK01")
		{
			if (strCurName == "ATTACK01_START_ROAR")
				gameInstance->PlaySoundEffect(TEXT("BossRockStartRoar.mp3"), 1.f);

			if (strCurName == "ATTACK01_SMASH")
				gameInstance->PlaySoundEffect(TEXT("BossAttack01Smash.mp3"), 1.f);

			if (strCurName == "ATTACK01_SMASH_END")
				gameInstance->PlaySoundEffect(TEXT("BossTwoHand.mp3"), 1.f);
		}
		// 
	}

	// ATTACK03
	// 한손
	{
		if (str == "ATTACK03")
		{
			if (strCurName == "ATTACK03_ROAR")
				gameInstance->PlaySoundEffect(TEXT("BossOneHandRoar.mp3"), 1.f);

			if (strCurName == "ATTACK03_SMASH")
				gameInstance->PlaySoundEffect(TEXT("BossOneHandSmash.mp3"), 1.f);
		}
	}
	
	// DEAD
	// 한손
	{
		if (str == "DEAD")
		{
			if (strCurName == "DEAD_START")
			{
				gameInstance->PlaySoundEffect(TEXT("BossDead.mp3"), 1.f);
				gameInstance->StopBGM();
			}

			if (strCurName == "DEAD_END")
				gameInstance->PlaySoundEffect(TEXT("BossDeadEnd.mp3"), 1.f);


		}
	}

	prevAlertName = strCurName;

}

void BossBody::EndNoise()
{
	noiseStart = false;
	render = false;

	UITex* pUI = static_cast<UITex*>(gameInstance->GetEleUI("UITexVictory"));
	if (pUI)
	{
		if (pUI->GetStartScaling())
			return;

		UITex::UI_TEX_SCALE_DESC Desc;
		Desc.fScalingMaxSizeX = 600.f;
		Desc.fScalingMaxSizeY = 400.f;
		Desc.fScalingMinSizeX = 0.f;
		Desc.fScalingMinSizeY = 0.f;

		Desc.bHold = true;
		Desc.fHoldTime = 2.f;

		pUI->SetScalingDesc(Desc);
		pUI->StartScaling();
	}

}

HRESULT BossBody::ReadyComponents()
{
	modelComs.assign(numModels, nullptr);
	modelsAnimationNames.resize(numModels);

	// Com_Shader
	{
		if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Shader_VtxAnimMesh"), TEXT("Com_Shader"), reinterpret_cast<Component**>(&shaderCom))))
			return E_FAIL;
	}

	// Com_Model
	{
		if (FAILED(AddComponent(LEVEL_BOSS, TEXT("Prototype_Component_Model_Boss"), TEXT("Com_Model"), reinterpret_cast<Component**>(&modelComs[0]))))
			return E_FAIL;
	}

	// Dead Noise Tex
	{
		/* Com_Texture */
		if (FAILED(AddComponent(LEVEL_BOSS, TEXT("Prototype_Component_Texture_BossDeadNoise"), TEXT("Com_Texture_Noise"), reinterpret_cast<Component**>(&textureNoiseCom))))
			return E_FAIL;
	}

	return S_OK;
}

HRESULT BossBody::BindShaderResources()
{
	if (FAILED(shaderCom->BindMatrix("g_WorldMatrix", &worldMatrix)))
		return E_FAIL;

	_float4x4 viewMatrix = gameInstance->GetTransformMatrixFloat4x4(CameraMatrices::DTS::D3DTS_VIEW);
	_float4x4 projMatrix = gameInstance->GetTransformMatrixFloat4x4(CameraMatrices::DTS::D3DTS_PROJ);

	if (FAILED(shaderCom->BindMatrix("g_ViewMatrix", &viewMatrix)))
		return E_FAIL;

	if (FAILED(shaderCom->BindMatrix("g_ProjMatrix", &projMatrix)))
		return E_FAIL;

	if (noiseStart)
	{
		_bool bStartNoise = noiseStart;
		if (FAILED(shaderCom->BindRawValue("g_NoiseStart", &bStartNoise, sizeof _bool)))
			return E_FAIL;

		if (FAILED(shaderCom->BindRawValue("g_NoiseMaxTime", &noiseMaxTime, sizeof _float)))
			return E_FAIL;

		if (FAILED(shaderCom->BindRawValue("g_NoiseCurTime", &noiseAccTime, sizeof _float)))
			return E_FAIL;

		if (FAILED(textureNoiseCom->BindShaderResource(shaderCom, "g_NoiseTexture")))
			return E_FAIL;
	}

	return S_OK;
}

shared_ptr<BossBody> BossBody::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	auto pInstance = make_shared<BossBody>(pDevice, pContext);

	if (FAILED(pInstance->InitializePrototype()))
	{
		SHOW_ERROR_MESSAGE("Failed to Created : CBossBody");
		return nullptr;
	}

	return pInstance;
}

shared_ptr<GameObject> BossBody::Clone(void* pArg)
{
	auto pInstance = make_shared<BossBody>(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		SHOW_ERROR_MESSAGE("Failed to Cloned : CBossBody");
		return nullptr;
	}

	return pInstance;
}

BossBody::~BossBody()
{

	shaderCom = nullptr;

	for (auto& pModel : modelComs)
		if (nullptr != pModel)
			pModel = nullptr;

	modelComs.clear();
}
