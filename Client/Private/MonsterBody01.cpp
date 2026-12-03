#include "pch.h"
#include "MonsterBody01.h"
#include "GameInstance.h"
#include "Model.h"
#include "Monster01.h"


MonsterBody01::MonsterBody01(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:
	MonsterBodyBase(pDevice, pContext)
{
}

MonsterBody01::MonsterBody01(const MonsterBody01& Prototype)
	:
	MonsterBodyBase(Prototype)
{
}

HRESULT MonsterBody01::InitializePrototype()
{
	return S_OK;
}

HRESULT MonsterBody01::Initialize(void* pArg)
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

void MonsterBody01::PriorityUpdate(_float fTimeDelta)
{


	// static _float fAcc = 0.f;
	// fAcc += fTimeDelta;
	// m_pTransformCom->Scaling(1.f + fAcc, 1.f + fAcc, 1.f + fAcc);
}

void MonsterBody01::Update(_float fTimeDelta)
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

		if (MonsterBase::MONSTER_STATE::MS_ROLL_LEFT & *state)
		{
			FindAlertPoint(MonsterBase::MONSTER_STATE::MS_ROLL_LEFT, *state, "ROLLLEFT", "ROLLLEFT_START");
			FindAlertPoint(MonsterBase::MONSTER_STATE::MS_ROLL_LEFT, *state, "ROLLLEFT", "ROLLLEFT");

		}

		if (MonsterBase::MONSTER_STATE::MS_ROLL_RIGHT & *state)
		{
			FindAlertPoint(MonsterBase::MONSTER_STATE::MS_ROLL_RIGHT, *state, "ROLLRIGHT", "ROLLRIGHT_START");
			FindAlertPoint(MonsterBase::MONSTER_STATE::MS_ROLL_RIGHT, *state, "ROLLRIGHT", "ROLLRIGHT");
		}

		if (MonsterBase::MONSTER_STATE::MS_ACTIVE & *state)
			FindAlertPoint(MonsterBase::MONSTER_STATE::MS_ACTIVE, *state, "ACTIVE", "ACTIVE");

		if (MonsterBase::MONSTER_STATE::MS_ATTACK & *state)
		{
			FindAlertPoint(MonsterBase::MONSTER_STATE::MS_ATTACK, *state, "ATTACK01", "Attack01Start");
			FindAlertPoint(MonsterBase::MONSTER_STATE::MS_ATTACK, *state, "ATTACK02", "Attack02Start");
		}

		if (false == isAnimationPlaying)
			AnimationEnd();
	}

	CheckAlertPointSoundName();
}

void MonsterBody01::LateUpdate(_float fTimeDelta)
{
	gameInstance->AddRenderObject(Renderer::RG_NONBLEND, this);
	gameInstance->AddRenderObject(Renderer::RG_SHADOW, this);

}

HRESULT MonsterBody01::Render()
{
	if (FAILED(BindShaderResources()))
		return E_FAIL;

	if (!once)
	{
		_uint   iNumMeshes = modelComs[GetCurrentModelIndex()]->GetNumMeshes();

		for (_uint i = 0; i < iNumMeshes; ++i)
		{
			
			if (FAILED(modelComs[GetCurrentModelIndex()]->BindMaterial(shaderCom, "g_DiffuseTexture", i, aiTextureType_DIFFUSE)))
				return E_FAIL;

			if (FAILED(modelComs[GetCurrentModelIndex()]->BindBoneMatrices(shaderCom, "g_BoneMatrices", i)))
				return E_FAIL;

			shaderCom->ApplyPass(SkinnedMeshPass::SolidRedMask);
			modelComs[GetCurrentModelIndex()]->Render(i);
		}
	}
	else
	{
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
	}

	return S_OK;
}

HRESULT MonsterBody01::RenderShadow()
{
	if (FAILED(shaderCom->BindMatrix("g_WorldMatrix", &worldMatrix)))
		return E_FAIL;

	if (FAILED(shaderCom->BindMatrix("g_ViewMatrix", gameInstance->GetShadowTransform(Shadow::D3DTS_VIEW))))
		return E_FAIL;

	if (FAILED(shaderCom->BindMatrix("g_ProjMatrix", gameInstance->GetShadowTransform(Shadow::D3DTS_PROJ))))
		return E_FAIL;

	_uint		iNumMeshes = modelComs[0]->GetNumMeshes();

	for (_uint i = 0; i < iNumMeshes; i++)
	{
		if (FAILED(modelComs[GetCurrentModelIndex()]->BindMaterial(shaderCom, "g_DiffuseTexture", i, aiTextureType_DIFFUSE, 0)))
			return E_FAIL;
		if (FAILED(modelComs[GetCurrentModelIndex()]->BindBoneMatrices(shaderCom, "g_BoneMatrices", i)))
			return E_FAIL;

		shaderCom->ApplyPass(SkinnedMeshPass::ShadowDepth);
		modelComs[GetCurrentModelIndex()]->Render(i);
	}

	return S_OK;
}

void MonsterBody01::InitializeAnimNameAndIndex()
{
	modelComs[0]->SetAnimationName(0, "IDLE");
	modelComs[0]->SetAnimationName(2, "CHASE");

	modelComs[0]->SetAnimationName(13, "ATTACK01");	// 휘두르기
	{
		Animation* pAttack01 = modelComs[0]->GetAnimation(13);
		pAttack01->InsertAlertPoint("Attack01Start", 0.25f);

		pAttack01->InsertAlertPointSound("ATTACK01", 0.25f);
	}

	modelComs[0]->SetAnimationName(14, "ATTACK02");	// 찌르기
	{
		Animation* pAttack02 = modelComs[0]->GetAnimation(14);
		pAttack02->InsertAlertPoint("Attack02Start", 0.25f);

		pAttack02->InsertAlertPointSound("ATTACK02", 0.25f);
	}

	modelComs[0]->SetAnimationName(11, "ROLLRIGHT");
	Animation* pRollRight = modelComs[0]->GetAnimation(11);
	pRollRight->InsertAlertPoint("ROLLRIGHT_START", 0.15f);
	pRollRight->InsertAlertPoint("ROLLRIGHT", 0.3f);
	pRollRight->InsertAlertPointSound("ROLL_RIGHT", 0.25f);

	modelComs[0]->SetAnimationName(12, "ROLLLEFT");
	Animation* pRollLeft = modelComs[0]->GetAnimation(12);
	pRollLeft->InsertAlertPoint("ROLLLEFT_START", 0.15f);
	pRollLeft->InsertAlertPoint("ROLLLEFT", 0.3f);
	pRollLeft->InsertAlertPointSound("ROLL_LEFT", 0.25f);

	modelComs[0]->SetAnimationName(5, "ACTIVE");
	{
		Animation* pActiveAnim = modelComs[0]->GetAnimation(5);
		pActiveAnim->InsertAlertPoint("ACTIVE", 1.5f);
	}

	modelComs[0]->SetAnimationName(6, "DEACTIVE");
	{

	}

	modelComs[0]->SetAnimationName(10, "GETHIT");
	
	modelsAnimationNames[0].insert({ "IDLE", 0 });
	modelsAnimationNames[0].insert({ "CHASE", 2 });
	modelsAnimationNames[0].insert({ "ATTACK01", 13 });
	modelsAnimationNames[0].insert({ "ATTACK02", 14 });
	modelsAnimationNames[0].insert({ "ROLLRIGHT", 11 });
	modelsAnimationNames[0].insert({ "ROLLLEFT", 12 });
	modelsAnimationNames[0].insert({ "ACTIVE", 5 });
	modelsAnimationNames[0].insert({ "DEACTIVE", 6 });
	modelsAnimationNames[0].insert({ "GETHIT", 10 });
}

void MonsterBody01::AnimationEnd(_uint iCurrentModelIndex)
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

string MonsterBody01::GetAnimationNameByState(_uint iState)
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
		else if (Monster01::ATTACK_INDEX::ATTACK_STAB == iCurrentAttackAnimIndex)
			return "ATTACK02";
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

	return "NONE";
}

void MonsterBody01::CheckAlertPointSoundName()
{
	string strCurName = modelComs[GetCurrentModelIndex()]->GetAlertPointSoundName();

	if (prevAlertName == strCurName)
		return;

	_int iCurAttackAnimIndex = GetAnimationIndexByState(*state);
	string str = GetAnimationNameByAnimationIndex(iCurAttackAnimIndex, GetCurrentModelIndex());


	// 몬스터 스폰 공격
	{
		if (str == "ATTACK01")
		{
			if (strCurName == "ATTACK01")
				gameInstance->PlaySoundEffect(TEXT("MonsterSwordSwing2.mp3"), 1.f);
		}
	}

	{
		if (str == "ATTACK02")
		{
			if (strCurName == "ATTACK02")
				gameInstance->PlaySoundEffect(TEXT("MonsterSphere.mp3"), 1.f);
		}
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

HRESULT MonsterBody01::ReadyComponents()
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
		if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Model_Monster01"), TEXT("Com_Model"), reinterpret_cast<Component**>(&modelComs[0]))))
			return E_FAIL;
	}

	return S_OK;
}

HRESULT MonsterBody01::BindShaderResources()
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

MonsterBody01* MonsterBody01::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	MonsterBody01* pInstance = new MonsterBody01(pDevice, pContext);

	if (FAILED(pInstance->InitializePrototype()))
	{
		SHOW_ERROR_MESSAGE("Failed to Created : CMonsterBody01");
		SafeRelease(pInstance);
	}

	return pInstance;
}

GameObject* MonsterBody01::Clone(void* pArg)
{
	MonsterBody01* pInstance = new MonsterBody01(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		SHOW_ERROR_MESSAGE("Failed to Cloned : CMonsterBody01");
		SafeRelease(pInstance);
	}

	return pInstance;
}

void MonsterBody01::Free()
{
	__super::Free();

	SafeRelease(shaderCom);

	for (auto& pModel : modelComs)
		if (nullptr != pModel)
			SafeRelease(pModel);

	modelComs.clear();
}
