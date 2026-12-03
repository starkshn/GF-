#include "pch.h"
#include "MonsterBody05.h"
#include "GameInstance.h"
#include "Model.h"
#include "Monster05.h"


MonsterBody05::MonsterBody05(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:
	MonsterBodyBase(pDevice, pContext)
{
}

MonsterBody05::MonsterBody05(const MonsterBody05& Prototype)
	:
	MonsterBodyBase(Prototype)
{
}

HRESULT MonsterBody05::InitializePrototype()
{
	return S_OK;
}

HRESULT MonsterBody05::Initialize(void* pArg)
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

	iIndex = GetAnimationIndexByAnimationName("DEACTIVE");
	modelComs[0]->SetupAnimation(iIndex, Animation::LOOP);
	modelComs[0]->SetCurrentAnimationIndex(iIndex);

	prevTickState = MonsterBase::MONSTER_STATE::MS_DEACTIVE;
	
	return S_OK;
}

void MonsterBody05::PriorityUpdate(_float fTimeDelta)
{

}

void MonsterBody05::Update(_float fTimeDelta)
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
	else
	{
		isAnimationPlaying = modelComs[GetCurrentModelIndex()]->UpdateAnimation(fTimeDelta);
		XMStoreFloat4x4(&worldMatrix, transformCom->GetWorldMatrix() * XMLoadFloat4x4(parentMatrix));

		if (MonsterBase::MONSTER_STATE::MS_ACTIVE & *state)
			FindAlertPoint(MonsterBase::MONSTER_STATE::MS_ACTIVE, *state, "ACTIVE", "ACTIVE");
		else if (MonsterBase::MONSTER_STATE::MS_ATTACK & *state)
		{
			FindAlertPoint(MonsterBase::MONSTER_STATE::MS_ATTACK, *state, "ATTACK01", "ATTACK01");
			FindAlertPoint(MonsterBase::MONSTER_STATE::MS_ATTACK, *state, "ATTACK01", "ATTACK01START");
			FindAlertPoint(MonsterBase::MONSTER_STATE::MS_ATTACK, *state, "ATTACK02", "ATTACK02START");


		}

		if (false == isAnimationPlaying)
			AnimationEnd();
	}
}

void MonsterBody05::LateUpdate(_float fTimeDelta)
{
	gameInstance->AddRenderObject(Renderer::RG_NONBLEND, this);
}

HRESULT MonsterBody05::Render()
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

void MonsterBody05::InitializeAnimNameAndIndex()
{
	modelComs[0]->SetAnimationName(0, "IDLE");
	modelComs[0]->SetAnimationName(2, "CHASE");
	modelComs[0]->SetAnimationName(4, "MOVEFRONT");
	modelComs[0]->SetAnimationName(5, "MOVERIGHT");
	modelComs[0]->SetAnimationName(6, "MOVEFBACK");
	modelComs[0]->SetAnimationName(7, "MOVELEFT");

	modelComs[0]->SetAnimationName(12, "ACTIVE");
	Animation* pActiveAnim = modelComs[0]->GetAnimation(12);
	pActiveAnim->InsertAlertPoint("ACTIVE", 0.5f);

	modelComs[0]->SetAnimationName(8, "DEACTIVE");

	modelComs[0]->SetAnimationName(13, "JUMPSTART");
	modelComs[0]->SetAnimationName(14, "JUMPEND");

	modelComs[0]->SetAnimationName(15, "GETHIT");

	modelComs[0]->SetAnimationName(16, "ATTACK01");	// 원거리 공격 (뭐 날리는 공격)
	Animation* pAttack01Anim = modelComs[0]->GetAnimation(16);
	pAttack01Anim->InsertAlertPoint("ATTACK01", 0.5f);
	pAttack01Anim->InsertAlertPoint("ATTACK01START", 0.25f);

	modelComs[0]->SetAnimationName(17, "ATTACK02");	// 칼로 내려찍기
	{
		Animation* pAnim = modelComs[0]->GetAnimation(17);
		pAnim->InsertAlertPoint("ATTACK02START", 0.25);
	}


	modelComs[0]->SetAnimationName(18, "ATTACK03");	// 방패로 밀치기

	modelsAnimationNames[0].insert({ "IDLE", 0 });
	modelsAnimationNames[0].insert({ "CHASE", 2 });
	modelsAnimationNames[0].insert({ "MOVEFRONT", 4 });
	modelsAnimationNames[0].insert({ "MOVERIGHT", 5 });
	modelsAnimationNames[0].insert({ "MOVEFBACK", 6 });
	modelsAnimationNames[0].insert({ "MOVELEFT", 7 });

	modelsAnimationNames[0].insert({ "ACTIVE", 12 });
	modelsAnimationNames[0].insert({ "DEACTIVE", 8 });

	modelsAnimationNames[0].insert({ "JUMPSTART", 13 });
	modelsAnimationNames[0].insert({ "JUMPEND", 14 });

	modelsAnimationNames[0].insert({ "ATTACK01", 16 });
	modelsAnimationNames[0].insert({ "ATTACK02", 17 });
	modelsAnimationNames[0].insert({ "ATTACK03", 18 });
}

void MonsterBody05::AnimationEnd(_uint iCurrentModelIndex)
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
		}
	}

	if (isInterpolationing)
		isInterpolationing = false;

	ResetAlertCnt(iCurrentEndAnimIndex);
}

string MonsterBody05::GetAnimationNameByState(_uint iState)
{
	if (MonsterBase::MONSTER_STATE::MS_IDLE & iState)
		return "IDLE";
	else if (MonsterBase::MONSTER_STATE::MS_CHASE & iState)
		return "CHASE";
	else if (MonsterBase::MONSTER_STATE::MS_ATTACK & iState)
	{
		_int iCurrentAttackAnimIndex = ownerMonster->GetAttackAnimIndex();
		if (Monster05::ATTACK_SHIELD == iCurrentAttackAnimIndex)
			return "ATTACK03";
		else if (Monster05::ATTACK_SWORD_DOWN == iCurrentAttackAnimIndex)
			return "ATTACK02";
		else if (Monster05::ATTACK_SWORD_SWING == iCurrentAttackAnimIndex)
			return "ATTACK01";
	}
	else if (MonsterBase::MONSTER_STATE::MS_DEACTIVE & iState)
		return "SPAWN";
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
	else if (MonsterBase::MONSTER_STATE::MS_MOVE_FRONT & iState)
		return "MOVEFRONT";
	else if (MonsterBase::MONSTER_STATE::MS_MOVE_LEFT & iState)
		return "MOVELEFT";
	else if (MonsterBase::MONSTER_STATE::MS_MOVE_RIGHT & iState)
		return "MOVERIGHT";
	else if (MonsterBase::MONSTER_STATE::MS_MOVE_BACK & iState)
		return "MOVEBACK";

	return "NONE";
}

void MonsterBody05::CheckAlertPointSoundName()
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
				gameInstance->PlaySoundEffect(TEXT("MonterRoll2.mp3"), 1.f);
		}
	}


	{
		if (str == "ROLLLEFT")
		{
			if (strCurName == "ROLLRIGHT")
				gameInstance->PlaySoundEffect(TEXT("MonterRoll2.mp3"), 1.f);
		}
	}


	prevAlertName = strCurName;
}

HRESULT MonsterBody05::ReadyComponents()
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
		if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Model_Monster05"), TEXT("Com_Model"), reinterpret_cast<Component**>(&modelComs[0]))))
			return E_FAIL;
	}

	return S_OK;
}

HRESULT MonsterBody05::BindShaderResources()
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

MonsterBody05* MonsterBody05::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	MonsterBody05* pInstance = new MonsterBody05(pDevice, pContext);

	if (FAILED(pInstance->InitializePrototype()))
	{
		SHOW_ERROR_MESSAGE("Failed to Created : CMonsterBody05");
		SafeRelease(pInstance);
	}

	return pInstance;
}

GameObject* MonsterBody05::Clone(void* pArg)
{
	MonsterBody05* pInstance = new MonsterBody05(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		SHOW_ERROR_MESSAGE("Failed to Cloned : CMonsterBody05");
		SafeRelease(pInstance);
	}

	return pInstance;
}

void MonsterBody05::Free()
{
	__super::Free();

	SafeRelease(shaderCom);

	for (auto& pModel : modelComs)
		if (nullptr != pModel)
			SafeRelease(pModel);

	modelComs.clear();
}
