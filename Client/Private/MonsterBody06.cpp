#include "pch.h"
#include "MonsterBody06.h"
#include "GameInstance.h"
#include "Model.h"
#include "Monster02.h"
#include "Animation.h"

MonsterBody06::MonsterBody06(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    MonsterBodyBase(pDevice, pContext)
{
}

MonsterBody06::MonsterBody06(const MonsterBody06& Prototype)
    :
    MonsterBodyBase(Prototype)
{
}

HRESULT MonsterBody06::InitializePrototype()
{
    return S_OK;
}

HRESULT MonsterBody06::Initialize(void* pArg)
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

void MonsterBody06::PriorityUpdate(_float fTimeDelta)
{
}

void MonsterBody06::Update(_float fTimeDelta)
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
		FindAlertPoint(MonsterBase::MONSTER_STATE::MS_ATTACK, *state, "ATTACK02", "RUSH");
		FindAlertPoint(MonsterBase::MONSTER_STATE::MS_ATTACK, *state, "ATTACK01", "ATTACK01START");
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

void MonsterBody06::LateUpdate(_float fTimeDelta)
{
	gameInstance->AddRenderObject(Renderer::RG_NONBLEND, this);
}

HRESULT MonsterBody06::Render()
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

void MonsterBody06::InitializeAnimNameAndIndex()
{
	modelComs[0]->SetAnimationName(2, "IDLE");
	modelComs[0]->SetAnimationName(5, "CHASE");
	modelComs[0]->SetAnimationName(14, "ATTACK01");	// 찌르기 공격
	{
		Animation* pAnim = modelComs[0]->GetAnimation(14);
		pAnim->InsertAlertPoint("ATTACK01START", 0.25f);

		pAnim->InsertAlertPointSound("ATTACK01", 0.25f);
	}

	modelComs[0]->SetAnimationName(15, "ATTACK02");	// 돌진 공격
	Animation* pAttack02Anim = modelComs[0]->GetAnimation(15);
	pAttack02Anim->InsertAlertPoint("RUSH", 1.4f);

	modelComs[0]->SetAnimationName(12, "ROLLRIGHT");
	Animation* pRollRight = modelComs[0]->GetAnimation(12);
	pRollRight->InsertAlertPoint("ROLLRIGHT", 0.3f);

	modelComs[0]->SetAnimationName(13, "ROLLLEFT");
	Animation* pRollLeft = modelComs[0]->GetAnimation(13);
	pRollLeft->InsertAlertPoint("ROLLLEFT", 0.3f);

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
	{
		Animation* pAnim = modelComs[0]->GetAnimation(14);
		pAnim->InsertAlertPoint("ATTACK01START", 0.25f);

	}


	modelsAnimationNames[0].insert({ "ATTACK02", 15 });
	modelsAnimationNames[0].insert({ "ROLLRIGHT", 12 });
	modelsAnimationNames[0].insert({ "ROLLLEFT", 13 });
	modelsAnimationNames[0].insert({ "GETHIT", 4 });
	modelsAnimationNames[0].insert({ "DEACTIVE", 7 });
	modelsAnimationNames[0].insert({ "ACTIVE", 8 });

}

void MonsterBody06::AnimationEnd(_uint iCurrentModelIndex)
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

string MonsterBody06::GetAnimationNameByState(_uint iState)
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

void MonsterBody06::CheckAlertPointSoundName()
{
	string strCurName = modelComs[GetCurrentModelIndex()]->GetAlertPointSoundName();

	if (prevAlertName == strCurName)
		return;

	_int iCurAttackAnimIndex = GetAnimationIndexByState(*state);
	string str = GetAnimationNameByAnimationIndex(iCurAttackAnimIndex, GetCurrentModelIndex());

	{
		if (str == "ATTACK01")
		{
			if (strCurName == "ATTACK01")
				gameInstance->PlaySoundEffect(TEXT("MonsterSphere.mp3"), 1.f);
		}
	}

	prevAlertName = strCurName;
}

HRESULT MonsterBody06::ReadyComponents()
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
		if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Model_Monster06"), TEXT("Com_Model"), reinterpret_cast<Component**>(&modelComs[0]))))
			return E_FAIL;
	}

	return S_OK;
}

HRESULT MonsterBody06::BindShaderResources()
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

MonsterBody06* MonsterBody06::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	MonsterBody06* pInstance = new MonsterBody06(pDevice, pContext);

	if (FAILED(pInstance->InitializePrototype()))
	{
		SHOW_ERROR_MESSAGE("Failed to Created : CMonsterBody06");
		SafeRelease(pInstance);
	}

	return pInstance;
}

GameObject* MonsterBody06::Clone(void* pArg)
{
	MonsterBody06* pInstance = new MonsterBody06(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		SHOW_ERROR_MESSAGE("Failed to Cloned : CMonsterBody06");
		SafeRelease(pInstance);
	}

	return pInstance;
}

void MonsterBody06::Free()
{
	__super::Free();

	SafeRelease(shaderCom);

	for (auto& pModel : modelComs)
		if (nullptr != pModel)
			SafeRelease(pModel);

	modelComs.clear();
}
