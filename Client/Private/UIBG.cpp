#include "pch.h"
#include "UIBG.h"
#include "GameInstance.h"
#include "VIBuffer.h"
#include "Shader.h"
#include "Texture.h"
#include "Transform.h"
#include "Player.h"

UIBG::UIBG(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:
	UIPanel(pDevice, pContext)
{
}

UIBG::UIBG(const UIBG& Prototype)
	:
	UIPanel(Prototype)
{
}

HRESULT UIBG::InitializePrototype()
{
	return S_OK;
}

HRESULT UIBG::Initialize(void* pArg)
{
	if (!pArg)
		return E_FAIL;

	UI_BG_DESC* pDesc = static_cast<UI_BG_DESC*>(pArg);
	bgType = pDesc->eBGType;

	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	if (FAILED(ReadyComponents(nullptr)))
		return E_FAIL;

	return S_OK;
}

void UIBG::PriorityUpdate(_float fTimeDelta)
{

}

void UIBG::Update(_float fTimeDelta)
{
	// 원근 투영타입인경우, 내적하여 값이 양수라면 렌더링 하고 그렇지 않으면 렌더링 하지 않는다.
	if (showType == UI_SHOW_TYPE::UI_PERSPECTIVE)
	{
		auto owner = GetUIOwner();
        if (!owner) { DeActiveRender(); return; }
        UpdatePerspectiveMatrix();

		_vector OwnerPos = static_cast<Transform*>(owner->GetComponent(TEXT("Com_Transform")))->GetTransformState(Transform::STATE_POS);

		_int iLevel = gameInstance->GetCurrentLevelIndex();
		auto pObj = gameInstance->FindLastObjectInLayer(LEVEL_GAMEPLAY, iLevel, TEXT("A"));
		Player* pPlayer = static_cast<Player*>(pObj);
		Transform* pCom = static_cast<Transform*>(pPlayer->GetComponent(TEXT("Com_Transform")));
		_vector vPlayerPos = pCom->GetTransformState(Transform::STATE_POS);
		_vector vPlayerLook = XMVector3Normalize(pCom->GetTransformState(Transform::STATE_LOOK));

		_vector vMonsterToPlayerDir = -XMVector3Normalize(vPlayerPos - OwnerPos);
		_float fDot = XMVectorGetX(XMVector3Dot(vPlayerLook, vMonsterToPlayerDir));

		if (fDot >= 0.f)
		{
			dotRender = true;

			auto ChildContainer = GetChildUIContainer();
			for (auto iter = ChildContainer.begin(); iter != ChildContainer.end(); ++iter)
			{
				iter->second->SetDoRender();
			}
		}
		else
		{
			dotRender = false;

			auto ChildContainer = GetChildUIContainer();
			for (auto iter = ChildContainer.begin(); iter != ChildContainer.end(); ++iter)
			{
				iter->second->SetDoNotRender();
			}
		}
	}
}

void UIBG::LateUpdate(_float fTimeDelta)
{
	if (showType == UI_SHOW_TYPE::UI_PERSPECTIVE)
	{
		if (dotRender)
			gameInstance->AddRenderObject(Renderer::RG_UI, this);
	}
	else
	{
		if (IsActiveRender())
			gameInstance->AddRenderObject(Renderer::RG_UI, this);
	}
}

HRESULT UIBG::Render()
{
	if (FAILED(BindShaderResources()))
		return E_FAIL;

	shaderCom->ApplyPass(UIPass::Background);
	viBufferCom->BindBufferDesc();
	viBufferCom->Render();

	return S_OK;
}

HRESULT UIBG::BindShaderResources()
{
	if (FAILED(transformCom->BindShaderResource(shaderCom, "g_WorldMatrix")))
		return E_FAIL;

	if (FAILED(shaderCom->BindMatrix("g_ViewMatrix", &viewMatrix)))
		return E_FAIL;

	if (FAILED(shaderCom->BindMatrix("g_ProjMatrix", &projMatrix)))
		return E_FAIL;

	if (FAILED(textureCom->BindShaderResource(shaderCom, "g_Texture", 0)))
		return E_FAIL;

	return S_OK;
}

HRESULT UIBG::ReadyComponents(void* pArg)
{
	if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Shader_VtxPosTex_UI"), TEXT("Com_Shader"), reinterpret_cast<Component**>(&shaderCom))))
		return E_FAIL;

	if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_VIBuffer_Rect"), TEXT("Com_VIBuffer"), reinterpret_cast<Component**>(&viBufferCom))))
		return E_FAIL;

	switch (bgType)
	{
	case Client::UIBG::PLAYER_GUN_INFO:
	{
		if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_BG_PlayerGunInfo"), TEXT("Com_Texture"), reinterpret_cast<Component**>(&textureCom))))
			return E_FAIL;
	}
		break;
	case Client::UIBG::PLAYER_SKILL:
	{
		if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_BG_PlayerSkill"), TEXT("Com_Texture"), reinterpret_cast<Component**>(&textureCom))))
			return E_FAIL;
	}
		break;
	case Client::UIBG::PLAYER_SKILL_MID:
	{
		if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_BG_PlayerSkillMid"), TEXT("Com_Texture"), reinterpret_cast<Component**>(&textureCom))))
			return E_FAIL;
	}
	break;
	case Client::UIBG::MOSTER_HP:
	{
		if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_BG_MonsterHP"), TEXT("Com_Texture"), reinterpret_cast<Component**>(&textureCom))))
			return E_FAIL;
	}
		break;
	case UIBG::MINI_MAP:
	{
		if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_BG_MiniMap"), TEXT("Com_Texture"), reinterpret_cast<Component**>(&textureCom))))
			return E_FAIL;
	}
	break;
	case UIBG::BOSS_HP:
	{
		if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_BG_BossHP"), TEXT("Com_Texture"), reinterpret_cast<Component**>(&textureCom))))
			return E_FAIL;
	}
	break;
	case Client::UIBG::BG_END:
		break;
	default:
		break;
	}


	return S_OK;
}

shared_ptr<UIBG> UIBG::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	auto pInst = make_shared<UIBG>(pDevice, pContext);

	if (FAILED(pInst->InitializePrototype()))
	{
		SHOW_ERROR_MESSAGE("Failed to Created : CUIBG");
		return nullptr;
	}

	return pInst;
}

shared_ptr<GameObject> UIBG::Clone(void* pArg)
{
	auto pInst = make_shared<UIBG>(*this);

	if (FAILED(pInst->Initialize(pArg)))
	{
		SHOW_ERROR_MESSAGE("Failed to Cloned : CUIBG");
		return nullptr;
	}

	return pInst;
}

UIBG::~UIBG()
{

	shaderCom = nullptr;
	viBufferCom = nullptr;
	textureCom = nullptr;
}
