#include "pch.h"
#include "MonsterBody02.h"
#include "GameInstance.h"
#include "Model.h"
#include "Monster02.h"
#include "Animation.h"

MonsterBody02::MonsterBody02(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    MonsterBodyBase(pDevice, pContext)
{
}

MonsterBody02::MonsterBody02(const MonsterBody02& Prototype)
    :
    MonsterBodyBase(Prototype)
{
}

HRESULT MonsterBody02::InitializePrototype()
{
    return S_OK;
}

HRESULT MonsterBody02::Initialize(void* pArg)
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

	iIndex = GetAnimationIndexByAnimationName("ACTIVE");
	modelComs[0]->SetupAnimation(iIndex, Animation::ONCE);

	iIndex = GetAnimationIndexByAnimationName("DEACTIVE");
	modelComs[0]->SetupAnimation(iIndex, Animation::LOOP);
	modelComs[0]->SetCurrentAnimationIndex(iIndex);

	prevTickState = MonsterBase::MONSTER_STATE::MS_DEACTIVE;
	// m_iPrevPlayAnimIndex = 2;

	return S_OK;
}

void MonsterBody02::PriorityUpdate(_float fTimeDelta)
{
}

void MonsterBody02::Update(_float fTimeDelta)
{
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
				ChangeAnimation(*state);
				prevPlayAnimIndex = GetAnimationIndexByState(*state);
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


	// 현재 공격 상태인 경우 애니매이션 인덱스를 가져와서 ATTACK02와 일치하는지 비교하고 일치한다면 AlertPoint의 Name을 가져온다.
	if (MonsterBase::MONSTER_STATE::MS_ATTACK & *state)
	{
		FindAlertPoint(MonsterBase::MONSTER_STATE::MS_ATTACK, *state, "ATTACK02", "RUSH_START");
		FindAlertPoint(MonsterBase::MONSTER_STATE::MS_ATTACK, *state, "ATTACK02", "RUSH");

		FindAlertPoint(MonsterBase::MONSTER_STATE::MS_ATTACK, *state, "ATTACK01", "ATTACK01_START");

	}
	else if (MonsterBase::MONSTER_STATE::MS_ROLL_LEFT & *state)
		FindAlertPoint(MonsterBase::MONSTER_STATE::MS_ROLL_LEFT, *state, "ROLLLEFT", "ROLLLEFT");
	else if (MonsterBase::MONSTER_STATE::MS_ROLL_RIGHT & *state)
		FindAlertPoint(MonsterBase::MONSTER_STATE::MS_ROLL_RIGHT, *state, "ROLLRIGHT", "ROLLRIGHT");
	else if (MonsterBase::MONSTER_STATE::MS_ACTIVE & *state)
		FindAlertPoint(MonsterBase::MONSTER_STATE::MS_ACTIVE, *state, "ACTIVE", "ACTIVE");

	if (false == isAnimationPlaying)
		AnimationEnd();

	XMStoreFloat4x4(&worldMatrix, transformCom->GetWorldMatrix() * XMLoadFloat4x4(parentMatrix));


	CheckAlertPointSoundName();
}

void MonsterBody02::LateUpdate(_float fTimeDelta)
{
	gameInstance->AddRenderObject(Renderer::RG_NONBLEND, this);
}

HRESULT MonsterBody02::Render()
{
	if (FAILED(BindShaderResources()))
		return E_FAIL;

	// 현재 사용하고 있는 모델의 메쉬 개수를 가져온다.
	_uint   iNumMeshes = modelComs[GetCurrentModelIndex()]->GetNumMeshes();

	for (_uint i = 0; i < iNumMeshes; ++i)
	{
		if (FAILED(modelComs[GetCurrentModelIndex()]->BindMaterial(shaderCom, "g_DiffuseTexture", i, aiTextureType_DIFFUSE)))
			return E_FAIL;

		if (FAILED(modelComs[GetCurrentModelIndex()]->BindBoneMatrices(shaderCom, "g_BoneMatrices", i)))
			return E_FAIL;

		shaderCom->ApplyPass(SkinnedMeshPass::GBufferWithOutlineMask);
		modelComs[GetCurrentModelIndex()]->Render(i);
	}

	return S_OK;
}

void MonsterBody02::InitializeAnimNameAndIndex()
{
	modelComs[0]->SetAnimationName(2, "IDLE");
	modelComs[0]->SetAnimationName(5, "CHASE");
	modelComs[0]->SetAnimationName(14, "ATTACK01");	// 찌르기 공격
	{
		Animation* pAnim = modelComs[0]->GetAnimation(14);
		pAnim->InsertAlertPoint("ATTACK01_START", 0.25f);

		pAnim->InsertAlertPointSound("ATTACK01", 0.25f);
	}

	modelComs[0]->SetAnimationName(15, "ATTACK02");	// 돌진 공격
	Animation* pAttack02Anim = modelComs[0]->GetAnimation(15);
	pAttack02Anim->InsertAlertPoint("RUSH_START", 0.25f);
	pAttack02Anim->InsertAlertPoint("RUSH", 1.4f);
	{
		pAttack02Anim->InsertAlertPointSound("RUSH_START", 0.25f);
		pAttack02Anim->InsertAlertPointSound("RUSH_ATTACK", 1.5f);
	}

	modelComs[0]->SetAnimationName(12, "ROLLRIGHT");
	Animation* pRollRight = modelComs[0]->GetAnimation(12);
	pRollRight->InsertAlertPoint("ROLLRIGHT", 0.3f);
	pRollRight->InsertAlertPointSound("ROLL_RIGHT", 0.25f);

	modelComs[0]->SetAnimationName(13, "ROLLLEFT");
	Animation* pRollLeft = modelComs[0]->GetAnimation(13);
	pRollLeft->InsertAlertPoint("ROLLLEFT", 0.3f);
	pRollLeft->InsertAlertPointSound("ROLL_LEFT", 0.25f);

	modelComs[0]->SetAnimationName(7, "DEACTIVE");
	{
		
	}

	modelComs[0]->SetAnimationName(8, "ACTIVE");
	Animation* pActiveAnim = modelComs[0]->GetAnimation(8);
	pActiveAnim->InsertAlertPoint("ACTIVE", 4.5f);

	modelComs[0]->SetAnimationName(4, "GETHIT");

	modelsAnimationNames[0].insert({ "IDLE", 2 });
	modelsAnimationNames[0].insert({ "CHASE", 5 });
	modelsAnimationNames[0].insert({ "ATTACK01", 14 });
	modelsAnimationNames[0].insert({ "ATTACK02", 15 });
	modelsAnimationNames[0].insert({ "ROLLRIGHT", 12 });
	modelsAnimationNames[0].insert({ "ROLLLEFT", 13 });
	modelsAnimationNames[0].insert({ "GETHIT", 4 });
	modelsAnimationNames[0].insert({ "DEACTIVE", 7 });
	modelsAnimationNames[0].insert({ "ACTIVE", 8 });

}

void MonsterBody02::AnimationEnd(_uint iCurrentModelIndex)
{
	_int iCurrentEndAnimIndex = GetAnimationIndexByState(*state);

	if (false == isInterpolationing)
	{
		if (MonsterBase::MONSTER_STATE::MS_ATTACK & *state)
		{
			modelComs[0]->ResetCurrentAnimation();
			ownerMonster->SubState(MonsterBase::MONSTER_STATE::MS_ATTACK);
			ownerMonster->AddState(MonsterBase::MONSTER_STATE::MS_IDLE);
			prevPlayAnimIndex = MonsterBase::MONSTER_STATE::MS_IDLE;

			// ChangeAnimation(GetModelAnimationIndexByState(CMonsterBase::MONSTER_STATE::MS_ATTACK), GetModelAnimationIndexByState(CMonsterBase::MONSTER_STATE::MS_IDLE), 0);
		}
		else if (MonsterBase::MONSTER_STATE::MS_ROLL_LEFT & *state || MonsterBase::MONSTER_STATE::MS_ROLL_RIGHT & *state)
		{
			modelComs[0]->ResetCurrentAnimation();
			ownerMonster->SubState(*state);
			ownerMonster->AddState(MonsterBase::MONSTER_STATE::MS_IDLE);
			prevPlayAnimIndex = MonsterBase::MONSTER_STATE::MS_IDLE;
			ChangeAnimation(GetAnimationIndexByState(*state), GetAnimationIndexByState(MonsterBase::MONSTER_STATE::MS_IDLE), 0);
		}
	}
	
	if (isInterpolationing)
		isInterpolationing = false;

	ResetAlertCnt(iCurrentEndAnimIndex);
}

string MonsterBody02::GetAnimationNameByState(_uint iState)
{
	if (MonsterBase::MONSTER_STATE::MS_IDLE & iState)
		return "IDLE";
	else if (MonsterBase::MONSTER_STATE::MS_CHASE & iState)
		return "CHASE";
	else if (MonsterBase::MONSTER_STATE::MS_ATTACK & iState)
	{
		_int iCurrentAttackAnimIndex = ownerMonster->GetAttackAnimIndex();
		if (Monster02::ATTACK_INDEX::ATTACK_DEFAULT == iCurrentAttackAnimIndex)
			return "ATTACK01";
		else if (Monster02::ATTACK_INDEX::ATTACK_RUSH == iCurrentAttackAnimIndex)
			return "ATTACK02";
	}
	else if (MonsterBase::MONSTER_STATE::MS_DEACTIVE & iState)
		return "SPAWN";
	else if (MonsterBase::MONSTER_STATE::MS_GETHIT & iState)
		return "GETHIT";
	else if (MonsterBase::MONSTER_STATE::MS_ROLL_LEFT & iState)
		return "ROLLLEFT";
	else if (MonsterBase::MONSTER_STATE::MS_ROLL_RIGHT & iState)
		return "ROLLRIGHT";
	else if (MonsterBase::MONSTER_STATE::MS_ACTIVE & iState)
		return "ACTIVE";
	else if (MonsterBase::MONSTER_STATE::MS_DEACTIVE & iState)
		return "DEACTIVE";

	return "NONE";
}

HRESULT MonsterBody02::ReadyComponents()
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
		if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Model_Monster02"), TEXT("Com_Model"), reinterpret_cast<Component**>(&modelComs[0]))))
			return E_FAIL;
	}

	return S_OK;
}

HRESULT MonsterBody02::BindShaderResources()
{
	if (FAILED(shaderCom->BindMatrix("g_WorldMatrix", &worldMatrix)))
		return E_FAIL;

	_float4x4 viewMatrix = gameInstance->GetTransformMatrixFloat4x4(CameraMatrices::DTS::D3DTS_VIEW);
	_float4x4 projMatrix = gameInstance->GetTransformMatrixFloat4x4(CameraMatrices::DTS::D3DTS_PROJ);

	if (FAILED(shaderCom->BindMatrix("g_ViewMatrix", &viewMatrix)))
		return E_FAIL;

	if (FAILED(shaderCom->BindMatrix("g_ProjMatrix", &projMatrix)))
		return E_FAIL;

	return S_OK;
}

void MonsterBody02::FindAlertPoint(_uint iMonsterState, _uint iState, string strCompAnimName, string AlertPointName)
{
	if (iMonsterState & iState)
	{
		_int iCurAttackAnimIndex = GetAnimationIndexByState(iState);
		if (false == strcmp(strCompAnimName.c_str(), GetAnimationNameByAnimationIndex(iCurAttackAnimIndex).c_str()))
		{
			string strCurrentAlertName = modelComs[GetCurrentModelIndex()]->GetAnimation(iCurAttackAnimIndex)->GetAlertPointName();
			if (false == strcmp(AlertPointName.c_str(), strCurrentAlertName.c_str()))
			{
				if (0 == alertCnt[iCurAttackAnimIndex])
				{
					alertCnt[iCurAttackAnimIndex]++;
					ownerMonster->SetAlertPointName(AlertPointName);
				}
				else
				{
					if (false == strcmp("RUSH", AlertPointName.c_str()))
					{
						alertCnt[iCurAttackAnimIndex] = 1;
						ownerMonster->SetAlertPointName(AlertPointName);
					}	
				}
			}
		}
	}
}

void MonsterBody02::FindAlertPointSounds(_uint iMonsterState, _uint iState, string strCompAnimName, string AlertPointName)
{
	
}

void MonsterBody02::CheckAlertPointSoundName()
{
	string strCurName = modelComs[GetCurrentModelIndex()]->GetAlertPointSoundName();

	if (prevAlertName == strCurName)
		return;


	_int iCurAttackAnimIndex = GetAnimationIndexByState(*state);
	string str = GetAnimationNameByAnimationIndex(iCurAttackAnimIndex, GetCurrentModelIndex());

	// Active
	{

	}

	// 몬스터 스폰 공격
	{
		if (str == "ATTACK02")
		{
			if (strCurName == "RUSH_START")
				gameInstance->PlaySoundEffect(TEXT("Monster02RushStart.mp3"), 1.f);

			if (strCurName == "RUSH_ATTACK")
				gameInstance->PlaySoundEffect(TEXT("Monster02RushAttack.mp3"), 1.f);
		}
	}

	{
		if (str == "ATTACK01")
		{
			if (strCurName == "ATTACK01")
				gameInstance->PlaySoundEffect(TEXT("MonsterSphere.mp3"), 1.f);
		}
	}

	{
		if (str == "ROLLRIGHT")
		{
			if (strCurName == "ROLL_RIGHT")
				gameInstance->PlaySoundEffect(TEXT("MonsterRoll1.mp3"), 1.f);
		}
	}


	{
		if (str == "ROLLLEFT")
		{
			if (strCurName == "ROLLRIGHT")
				gameInstance->PlaySoundEffect(TEXT("MonsterRoll1.mp3"), 1.f);
		}
	}


	prevAlertName = strCurName;

}

MonsterBody02* MonsterBody02::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	MonsterBody02* pInstance = new MonsterBody02(pDevice, pContext);

	if (FAILED(pInstance->InitializePrototype()))
	{
		SHOW_ERROR_MESSAGE("Failed to Created : CMonsterBody02");
		SafeRelease(pInstance);
	}

	return pInstance;
}

GameObject* MonsterBody02::Clone(void* pArg)
{
	MonsterBody02* pInstance = new MonsterBody02(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		SHOW_ERROR_MESSAGE("Failed to Cloned : CMonsterBody02");
		SafeRelease(pInstance);
	}

	return pInstance;
}

void MonsterBody02::Free()
{
	__super::Free();

	SafeRelease(shaderCom);

	for (auto& pModel : modelComs)
		if (nullptr != pModel)
			SafeRelease(pModel);

	modelComs.clear();
}
