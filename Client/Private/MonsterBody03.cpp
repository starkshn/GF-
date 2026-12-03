#include "pch.h"
#include "MonsterBody03.h"
#include "GameInstance.h"
#include "Model.h"
#include "Monster01.h"


MonsterBody03::MonsterBody03(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:
	MonsterBodyBase(pDevice, pContext)
{
}

MonsterBody03::MonsterBody03(const MonsterBody03& Prototype)
	:
	MonsterBodyBase(Prototype)
{
}

HRESULT MonsterBody03::InitializePrototype()
{
	return S_OK;
}

HRESULT MonsterBody03::Initialize(void* pArg)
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
	modelComs[0]->SetCurrentAnimationIndex(iIndex);

	iIndex = GetAnimationIndexByAnimationName("ACTIVE");
	modelComs[0]->SetupAnimation(iIndex, Animation::ONCE);

	iIndex = GetAnimationIndexByAnimationName("MOVEFRONT");
	modelComs[0]->SetupAnimation(iIndex, Animation::LOOP);

	iIndex = GetAnimationIndexByAnimationName("MOVELEFT");
	modelComs[0]->SetupAnimation(iIndex, Animation::LOOP);

	iIndex = GetAnimationIndexByAnimationName("MOVERIGHT");
	modelComs[0]->SetupAnimation(iIndex, Animation::LOOP);

	iIndex = GetAnimationIndexByAnimationName("MOVEBACK");
	modelComs[0]->SetupAnimation(iIndex, Animation::LOOP);

	iIndex = GetAnimationIndexByAnimationName("DEACTIVE");
	modelComs[0]->SetupAnimation(iIndex, Animation::LOOP);
	modelComs[0]->SetCurrentAnimationIndex(iIndex);

	prevTickState = MonsterBase::MONSTER_STATE::MS_DEACTIVE;
	
	return S_OK;
}

void MonsterBody03::PriorityUpdate(_float fTimeDelta)
{

}

void MonsterBody03::Update(_float fTimeDelta)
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

	if (MonsterBase::MONSTER_STATE::MS_ROLL_LEFT & *state)
		FindAlertPoint(MonsterBase::MONSTER_STATE::MS_ROLL_LEFT, *state, "ROLLLEFT", "ROLLLEFT");
	else if (MonsterBase::MONSTER_STATE::MS_ROLL_RIGHT & *state)
		FindAlertPoint(MonsterBase::MONSTER_STATE::MS_ROLL_RIGHT, *state, "ROLLRIGHT", "ROLLRIGHT");
	else if (MonsterBase::MONSTER_STATE::MS_ACTIVE & *state)
		FindAlertPoint(MonsterBase::MONSTER_STATE::MS_ACTIVE, *state, "ACTIVE", "ACTIVE");
	else if (MonsterBase::MONSTER_STATE::MS_ATTACK & *state)
		FindAlertPoint(MonsterBase::MONSTER_STATE::MS_ATTACK, *state, "ATTACK01", "ATTACK01_START");

	if (false == isAnimationPlaying)
		AnimationEnd();

	CheckAlertPointSoundName();
}

void MonsterBody03::LateUpdate(_float fTimeDelta)
{
	gameInstance->AddRenderObject(Renderer::RG_NONBLEND, this);
}

HRESULT MonsterBody03::Render()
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

void MonsterBody03::InitializeAnimNameAndIndex()
{
	modelComs[0]->SetAnimationName(3, "IDLE");
	modelComs[0]->SetAnimationName(2, "CHASE");

	modelComs[0]->SetAnimationName(20, "ATTACK01");	// 서서 쏘는 기본 공격
	{
		Animation* pAnim = modelComs[0]->GetAnimation(20);
		pAnim->InsertAlertPoint("ATTACK01_START", 0.2f);
		pAnim->InsertAlertPointSound("ATTACK01", 0.2f);
	}
	// m_pModelComs[0]->SetAnimationName(14, "ATTACK02");

	modelComs[0]->SetAnimationName(12, "ROLLRIGHT");
	Animation* pRollRight = modelComs[0]->GetAnimation(12);
	pRollRight->InsertAlertPoint("ROLLRIGHT", 0.3f);
	pRollRight->InsertAlertPointSound("ROLL_RIGHT", 0.25f);

	modelComs[0]->SetAnimationName(13, "ROLLLEFT");
	Animation* pRollLeft = modelComs[0]->GetAnimation(13);
	pRollLeft->InsertAlertPoint("ROLLLEFT", 0.3f);
	pRollLeft->InsertAlertPointSound("ROLL_LEFT", 0.25f);

	modelComs[0]->SetAnimationName(10, "ACTIVE");
	{
		Animation* pActiveAnim = modelComs[0]->GetAnimation(10);
		pActiveAnim->InsertAlertPoint("ACTIVE", 0.5f);
	}

	modelComs[0]->SetAnimationName(18, "DEACTIVE");
	{

	}

	modelComs[0]->SetAnimationName(10, "GETHIT");
	
	modelComs[0]->SetAnimationName(14, "MOVEFRONT");
	modelComs[0]->SetAnimationName(15, "MOVERIGHT");
	modelComs[0]->SetAnimationName(16, "MOVEBACK");
	modelComs[0]->SetAnimationName(17, "MOVELEFT");


	modelsAnimationNames[0].insert({ "IDLE", 3 });
	modelsAnimationNames[0].insert({ "CHASE", 2 });

	modelsAnimationNames[0].insert({ "ATTACK01", 20 });
	{
		Animation* pAnim = modelComs[0]->GetAnimation(20);
		pAnim->InsertAlertPoint("ATTACK01START", 0.15f);
	}



	// m_ModelsAnimationNames[0].insert({ "ATTACK02", 14 });
	modelsAnimationNames[0].insert({ "ROLLRIGHT", 12 });
	modelsAnimationNames[0].insert({ "ROLLLEFT", 13 });
	modelsAnimationNames[0].insert({ "ACTIVE", 10 });
	modelsAnimationNames[0].insert({ "DEACTIVE", 18 });
	// m_ModelsAnimationNames[0].insert({ "GETHIT", 6 });

	modelsAnimationNames[0].insert({ "MOVEFRONT", 14 });
	modelsAnimationNames[0].insert({ "MOVERIGHT", 15 });
	modelsAnimationNames[0].insert({ "MOVEBACK", 16 });
	modelsAnimationNames[0].insert({ "MOVELEFT", 17 });

}

void MonsterBody03::AnimationEnd(_uint iCurrentModelIndex)
{
	_int iCurrentEndAnimIndex = GetAnimationIndexByState(*state);

	if (false == isInterpolationing)
	{
		if (MonsterBase::MONSTER_STATE::MS_ATTACK & *state)
		{
			modelComs[0]->ResetCurrentAnimation();
			ownerMonster->SubState(MonsterBase::MONSTER_STATE::MS_ATTACK);
			ownerMonster->AddState(MonsterBase::MONSTER_STATE::MS_IDLE);
			prevPlayAnimIndex = GetAnimationIndexByState(MonsterBase::MONSTER_STATE::MS_IDLE);
			
			// ChangeAnimation(GetModelAnimationIndexByAnimationName(strAttackAnimName), GetModelAnimationIndexByState(CMonsterBase::MONSTER_STATE::MS_IDLE), 0);
		}
		else if (MonsterBase::MONSTER_STATE::MS_ROLL_LEFT & *state || MonsterBase::MONSTER_STATE::MS_ROLL_RIGHT & *state)
		{
			modelComs[0]->ResetCurrentAnimation();
			ownerMonster->SubState(*state);
			ownerMonster->AddState(MonsterBase::MONSTER_STATE::MS_IDLE);
			prevPlayAnimIndex = GetAnimationIndexByState(MonsterBase::MONSTER_STATE::MS_IDLE);
			SetPlayAnimation(MonsterBase::MONSTER_STATE::MS_IDLE);

			// ChangeAnimation(GetModelAnimationIndexByState(*m_pState), GetModelAnimationIndexByState(CMonsterBase::MONSTER_STATE::MS_IDLE), 0);
		}
	}

	if (isInterpolationing)
	{
		// m_pModelComs[0]->ResetCurrentAnimation(); // 이거 주석해제 하면 모든 애니매이션이 두번 재생된다.
		isInterpolationing = false;
	}

	ResetAlertCnt(iCurrentEndAnimIndex);
}

string MonsterBody03::GetAnimationNameByState(_uint iState)
{
	if (MonsterBase::MONSTER_STATE::MS_IDLE & iState)
		return "IDLE";
	else if (MonsterBase::MONSTER_STATE::MS_CHASE & iState)
		return "CHASE";
	else if (MonsterBase::MONSTER_STATE::MS_ATTACK & iState)
	{
		_int iCurrentAttackAnimIndex = ownerMonster->GetAttackAnimIndex();
		if (Monster01::ATTACK_INDEX::ATTACK_DEFAULT == iCurrentAttackAnimIndex)
			return "ATTACK01";
	}
	else if (MonsterBase::MONSTER_STATE::MS_GETHIT & iState)
		return "GETHIT";
	else if (MonsterBase::MONSTER_STATE::MS_ROLL_RIGHT & iState)
		return "ROLLRIGHT";
	else if (MonsterBase::MONSTER_STATE::MS_ROLL_LEFT & iState)
		return "ROLLLEFT";
	else if (MonsterBase::MONSTER_STATE::MS_ACTIVE & iState)
		return "ACTIVE";
	else if (MonsterBase::MONSTER_STATE::MS_DEACTIVE & iState)
		return "DEACTIVE";
	else if (MonsterBase::MONSTER_STATE::MS_MOVE_FRONT& iState)
		return "MOVEFRONT";
	else if (MonsterBase::MONSTER_STATE::MS_MOVE_LEFT & iState)
		return "MOVELEFT";
	else if (MonsterBase::MONSTER_STATE::MS_MOVE_RIGHT & iState)
		return "MOVERIGHT";
	else if (MonsterBase::MONSTER_STATE::MS_MOVE_BACK & iState)
		return "MOVEBACK";


	return "NONE";
}

void MonsterBody03::CheckAlertPointSoundName()
{
	string strCurName = modelComs[GetCurrentModelIndex()]->GetAlertPointSoundName();

	if (prevAlertName == strCurName)
		return;

	_int iCurAttackAnimIndex = GetAnimationIndexByState(*state);
	string str = GetAnimationNameByAnimationIndex(iCurAttackAnimIndex, GetCurrentModelIndex());

	if (str == "ATTACK01")
	{
		if (strCurName == "ATTACK01")
			gameInstance->PlaySoundEffect(TEXT("Monster03Attack.mp3"), 1.f);
	}

	if (str == "ROLLRIGHT")
	{
		if (strCurName == "ROLL_RIGHT")
			gameInstance->PlaySoundEffect(TEXT("MonsterRoll1.mp3"), 0.7f);
	}

	if (str == "ROLLLEFT")
	{
		if (strCurName == "ROLL_LEFT")
			gameInstance->PlaySoundEffect(TEXT("MonsterRoll1.mp3"), 0.7f);
	}


	prevAlertName = strCurName;

}

HRESULT MonsterBody03::ReadyComponents()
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
		if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Model_Monster03"), TEXT("Com_Model"), reinterpret_cast<Component**>(&modelComs[0]))))
			return E_FAIL;
	}

	return S_OK;
}

HRESULT MonsterBody03::BindShaderResources()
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

MonsterBody03* MonsterBody03::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	MonsterBody03* pInstance = new MonsterBody03(pDevice, pContext);

	if (FAILED(pInstance->InitializePrototype()))
	{
		SHOW_ERROR_MESSAGE("Failed to Created : CMonsterBody03");
		SafeRelease(pInstance);
	}

	return pInstance;
}

GameObject* MonsterBody03::Clone(void* pArg)
{
	MonsterBody03* pInstance = new MonsterBody03(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		SHOW_ERROR_MESSAGE("Failed to Cloned : CMonsterBody03");
		SafeRelease(pInstance);
	}

	return pInstance;
}

void MonsterBody03::Free()
{
	__super::Free();

	SafeRelease(shaderCom);

	for (auto& pModel : modelComs)
		if (nullptr != pModel)
			SafeRelease(pModel);

	modelComs.clear();
}
