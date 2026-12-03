#include "pch.h"
#include "UITex.h"
#include "GameInstance.h"
#include "VIBuffer.h"
#include "Shader.h"
#include "Texture.h"
#include "Transform.h"

UITex::UITex(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:
	UIElement(pDevice, pContext)
{

}

UITex::UITex(const UITex& Prototype)
	:
	UIElement(Prototype)
{

}

HRESULT UITex::InitializePrototype()
{
	return S_OK;
}

HRESULT UITex::Initialize(void* pArg)
{
	if (!pArg)
		return E_FAIL;

	UI_TEX_DESC* pDesc = static_cast<UI_TEX_DESC*>(pArg);
	uiTexType = pDesc->eUITexType;

	if (pDesc->eUITexEffectType == UI_TEX_EFFECT_ALPHA)
		uiTexEffectType = UI_TEX_EFFECT_ALPHA;

	if (pDesc->iAnimCol != 0 && pDesc->iAnimRow != 0)
	{
		useAnimUI = pDesc->bUseAnim;
		animRow = pDesc->iAnimRow;
		animCol = pDesc->iAnimCol;
		animMaxTime = pDesc->fAnimMaxTime;
	}

	textureGunsCom.resize(4);

	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	if (FAILED(ReadyComponents(nullptr)))
		return E_FAIL;

	return S_OK;
}

void UITex::PriorityUpdate(_float fTimeDelta)
{

}

void UITex::Update(_float fTimeDelta)
{
	if (showType == UI_SHOW_TYPE::UI_PERSPECTIVE)
	{
		if (auto pOwner = GetPerspectiveUIOwner())
		{
			_float2 vOwnerSP = pOwner->GetPerspectiveScreenPos();
			_vector vWorldPos = CalWorldPosFromOwnerScreenPos(vOwnerSP);
			transformCom->SetTransformState(Transform::STATE_POS, vWorldPos);
			transformCom->Scaling(GetSizeX(), GetSizeY(), 0.f);
		}
	}

	if (startAlphaEffect)
	{
		accAlphaTime += fTimeDelta;
		if (accAlphaTime > maxAlphaTime)
		{
			accAlphaTime = 0.f;
			startAlphaEffect = false;
			DeActiveRender();
		}
	}

	if (useAnimUI)
	{
		accAnimTime += fTimeDelta;
		if (accAnimTime > animMaxTime)
		{
			accAnimTime = 0.f;
		}
	}

	if (startScaling)
	{
		// °Å = ¼Ó * ½Ã
		scalingSP = scalingMaxSizeX / 1.5f;
		static _float fAcc = 0.f;
		fAcc += fTimeDelta * scalingSP;
		if (fAcc > scalingMaxSizeX)
		{
			fAcc = scalingMaxSizeX + 1.f;

			if (hold)
			{
				static _float fHoldAcc = 0.f;
				fHoldAcc += fTimeDelta;

				if (fHoldAcc > holdTime)
				{
					fAcc = 0.f;
					fHoldAcc = 0.f;
					startScaling = false;
					transformCom->Scaling(fAcc, fAcc, 1.f);
				}
			}
			else
			{
				fAcc = 0.f;
				startScaling = false;
				transformCom->Scaling(fAcc, fAcc, 1.f);
			}
		}
		else
		{
			transformCom->Scaling(fAcc, fAcc, 1.f);
			_vector vRight = transformCom->GetTransformState(Transform::STATE_RIGHT);
			_vector vUP = transformCom->GetTransformState(Transform::STATE_UP);
		}
	}

}

void UITex::LateUpdate(_float fTimeDelta)
{
	if (!IsActiveRender())
		return;

	if (showType == UI_SHOW_TYPE::UI_PERSPECTIVE)
	{
		if (!CanRender())
			return;
	}

	if (renderAvtive && !useAnimUI)
		gameInstance->AddRenderObject(Renderer::RG_UI, this);
	else if (useAnimUI && startAnim)
		gameInstance->AddRenderObject(Renderer::RG_UI, this);
}

HRESULT UITex::Render()
{
	if (FAILED(BindShaderResources()))
		return E_FAIL;

	if (useAnimUI && startAnim)
	{
		shaderCom->ApplyPass(UIPass::Flipbook);

		viBufferCom->BindBufferDesc();
		viBufferCom->Render();
		
		return S_OK;
	}

	if (!useTexCoordFlex)
	{
		if (uiTexEffectType == UI_TEX_EFFECT_DEFAULT)
			shaderCom->ApplyPass(UIPass::TextureAlpha);
		else if (uiTexEffectType == UI_TEX_EFFECT_ALPHA)
			shaderCom->ApplyPass(UIPass::AlphaFade);
	}
	else
	{
		shaderCom->ApplyPass(UIPass::DashOverlay);
	}

	viBufferCom->BindBufferDesc();
	viBufferCom->Render();

	return S_OK;
}

void UITex::SetScalingDesc(UI_TEX_SCALE_DESC Desc)
{
	useScaling = true;
	scalingMaxSizeX = Desc.fScalingMaxSizeX;
	scalingMinSizeY = Desc.fScalingMinSizeY;

	scalingMinSizeX = Desc.fScalingMinSizeX;
	scalingMinSizeY = Desc.fScalingMinSizeY;

	hold = Desc.bHold;
	holdTime = Desc.fHoldTime;
}

void UITex::StartScaling()
{
	startScaling = true;
	ActiveRender();
	if (!startScaling)
		transformCom->Scaling(scalingMinSizeX, scalingMinSizeY, 0.f);
}

HRESULT UITex::BindShaderResources()
{
	if (FAILED(transformCom->BindShaderResource(shaderCom, "g_WorldMatrix")))
		return E_FAIL;

	if (FAILED(shaderCom->BindMatrix("g_ViewMatrix", &viewMatrix)))
		return E_FAIL;

	if (FAILED(shaderCom->BindMatrix("g_ProjMatrix", &projMatrix)))
		return E_FAIL;

	if (UI_TEX_TYPE::PLAYER_GUN_TEX == uiTexType)
	{
		if (FAILED(textureGunsCom[gunTexIdx]->BindShaderResource(shaderCom, "g_Texture", 0)))
			return E_FAIL;
	}
	else
	{
		if (FAILED(textureCom->BindShaderResource(shaderCom, "g_Texture", 0)))
			return E_FAIL;
	}

	if (useTexCoordFlex)
	{
		if (FAILED(shaderCom->BindRawValue("g_bUseTexCoordFlex", &useTexCoordFlex, sizeof _bool)))
			return E_FAIL;

		if (FAILED(shaderCom->BindRawValue("g_fTexCoordX", &texCoordX, sizeof _float)))
			return E_FAIL;
	}

	if (startAlphaEffect && uiTexEffectType == UI_TEX_EFFECT_ALPHA)
	{
		if (FAILED(shaderCom->BindRawValue("g_MaxAlphaTime", &maxAlphaTime, sizeof _float)))
			return E_FAIL;

		if (FAILED(shaderCom->BindRawValue("g_CurAlphaTime", &accAlphaTime, sizeof _float)))
			return E_FAIL;
	}

	if (useAnimUI && startAnim)
	{
		if (FAILED(shaderCom->BindRawValue("g_iAnimRow", &animRow, sizeof _int)))
			return E_FAIL;

		if (FAILED(shaderCom->BindRawValue("g_iAnimCol", &animCol, sizeof _int)))
			return E_FAIL;

		if (FAILED(shaderCom->BindRawValue("g_fMaxAnimTime", &animMaxTime, sizeof _float)))
			return E_FAIL;

		if (FAILED(shaderCom->BindRawValue("g_fCurAnimtime", &accAnimTime, sizeof _float)))
			return E_FAIL;
	}

	return S_OK;
}

HRESULT UITex::ReadyComponents(void* pArg)
{
	if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Shader_VtxPosTex_UI"), TEXT("Com_Shader"), reinterpret_cast<Component**>(&shaderCom))))
		return E_FAIL;

	if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_VIBuffer_Rect"), TEXT("Com_VIBuffer"), reinterpret_cast<Component**>(&viBufferCom))))
		return E_FAIL;


	switch (uiTexType)
	{
	case Client::UITex::PLAYER_GUN_KEY_NUMBER_1:
	{
		if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Tex_KeyNumber1"), TEXT("Com_Texture"), reinterpret_cast<Component**>(&textureCom))))
			return E_FAIL;
	}
		break;
	case Client::UITex::PLAYER_GUN_KEY_NUMBER_2:
	{
		if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Tex_KeyNumber2"), TEXT("Com_Texture"), reinterpret_cast<Component**>(&textureCom))))
			return E_FAIL;
	}
		break;
	case Client::UITex::PLAYER_GUN_KEY_NUMBER_3:
	{
		if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Tex_KeyNumber3"), TEXT("Com_Texture"), reinterpret_cast<Component**>(&textureCom))))
			return E_FAIL;
	}
		break;
	case Client::UITex::PLAYER_GUN_TEX:
	{
		if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Tex_1202"), TEXT("Com_Texture_1202"), reinterpret_cast<Component**>(&textureGunsCom[0]))))
			return E_FAIL;

		if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Tex_1004"), TEXT("Com_Texture_1004"), reinterpret_cast<Component**>(&textureGunsCom[1]))))
			return E_FAIL;

		if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Tex_1506"), TEXT("Com_Texture_1506"), reinterpret_cast<Component**>(&textureGunsCom[2]))))
			return E_FAIL;

		if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Tex_1508"), TEXT("Com_Texture_1508"), reinterpret_cast<Component**>(&textureGunsCom[3]))))
			return E_FAIL;
	}
		break;
	case Client::UITex::PLAYER_GUN_BULLET:
	{
		if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Tex_1506"), TEXT("Com_Texture"), reinterpret_cast<Component**>(&textureCom))))
			return E_FAIL;
	}
	break;
	case Client::UITex::PLAYER_SKILL_DASH_BG:
	{
		if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Tex_PlayerSkillDashBG"), TEXT("Com_Texture"), reinterpret_cast<Component**>(&textureCom))))
			return E_FAIL;
	}
		break;
	case Client::UITex::PLAYER_SKILL_DASH:
	{
		if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Tex_PlayerSkillDash"), TEXT("Com_Texture"), reinterpret_cast<Component**>(&textureCom))))
			return E_FAIL;
	}
		break;
	case Client::UITex::TEX_KEY_SHIFT:
	{

	}
		break;
	case Client::UITex::TEX_KEY_E:
	{

	}
		break;
	case Client::UITex::MONSTER_HP_BG:
	{
		if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Tex_MonsterHPBG"), TEXT("Com_Texture"), reinterpret_cast<Component**>(&textureCom))))
			return E_FAIL;
	}
		break;
	case UITex::MINI_MAP_PLAYER_POS:
	{
		if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Tex_MiniMapPlayerPos"), TEXT("Com_Texture"), reinterpret_cast<Component**>(&textureCom))))
			return E_FAIL;
	}
	break;
	case UITex::MINI_MAP_MONSTER_POS:
	{
		if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Tex_MiniMapMonsterPos"), TEXT("Com_Texture"), reinterpret_cast<Component**>(&textureCom))))
			return E_FAIL;
	}
	break;
	case UITex::MINI_MAP_BOSS:
	{
		if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Tex_MiniMapBossPos"), TEXT("Com_Texture"), reinterpret_cast<Component**>(&textureCom))))
			return E_FAIL;
	}
	break;
	case UITex::MINI_DOOR:
	{
		if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Tex_Door"), TEXT("Com_Texture"), reinterpret_cast<Component**>(&textureCom))))
			return E_FAIL;
	}
	break;
	
	case Client::UITex::BOSS_ICON:
	{
		if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Tex_BossIcon"), TEXT("Com_Texture"), reinterpret_cast<Component**>(&textureCom))))
			return E_FAIL;
	}
		break;
	case Client::UITex::BOSS_HP_BG:
	{
		if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Tex_BossHPBG"), TEXT("Com_Texture"), reinterpret_cast<Component**>(&textureCom))))
			return E_FAIL;
	}
	break;
	case Client::UITex::PLAYER_SKILL_DASH_EFFECT:
	{
		if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Tex_PlayerDashEffect"), TEXT("Com_Texture"), reinterpret_cast<Component**>(&textureCom))))
			return E_FAIL;
	}
	break;
	case Client::UITex::PLAYER_DAMAGED_EFFECT:
	{
		if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Tex_PlayerDamageEffect"), TEXT("Com_Texture"), reinterpret_cast<Component**>(&textureCom))))
			return E_FAIL;
	}
	break;
	case Client::UITex::PLAYER_SKILL_MID:
	{
		if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Tex_PlayerSkillMid"), TEXT("Com_Texture"), reinterpret_cast<Component**>(&textureCom))))
			return E_FAIL;
	}
	break;
	case Client::UITex::PLAYER_SKILL_MID_ANIM:
	{
		if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Tex_PlayerSkillMidAnim"), TEXT("Com_Texture"), reinterpret_cast<Component**>(&textureCom))))
			return E_FAIL;
	}
	break;

	case Client::UITex::PLAYER_KEY_SHIFT:
	{
		if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Tex_PlayerKeyShift"), TEXT("Com_Texture"), reinterpret_cast<Component**>(&textureCom))))
			return E_FAIL;
	}
	break;

	case Client::UITex::PLAYER_KEY_E:
	{
		if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Tex_PlayerKeyE"), TEXT("Com_Texture"), reinterpret_cast<Component**>(&textureCom))))
			return E_FAIL;
	}
	break;

	case Client::UITex::PLAYER_KEY_Q:
	{
		if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Tex_PlayerKeyQ"), TEXT("Com_Texture"), reinterpret_cast<Component**>(&textureCom))))
			return E_FAIL;
	}
	break;

	case Client::UITex::PLAYER_KEY_F:
	{
		if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Tex_PlayerKeyF"), TEXT("Com_Texture"), reinterpret_cast<Component**>(&textureCom))))
			return E_FAIL;
	}
	break;
	case Client::UITex::VICTORY:
	{
		if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Tex_Victory"), TEXT("Com_Texture"), reinterpret_cast<Component**>(&textureCom))))
			return E_FAIL;
	}
	break;
	case Client::UITex::TEX_END:
		break;

	default:
		break;
	}

	return S_OK;
}

UITex* UITex::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	UITex* pInst = new UITex(pDevice, pContext);

	if (FAILED(pInst->InitializePrototype()))
	{
		SHOW_ERROR_MESSAGE("Failed to Created : CUITex");
		SafeRelease(pInst);
	}

	return pInst;
}

UITex* UITex::Clone(void* pArg)
{
	UITex* pInst = new UITex(*this);

	if (FAILED(pInst->Initialize(pArg)))
	{
		SHOW_ERROR_MESSAGE("Failed to Cloned : CUITex");
		SafeRelease(pInst);
	}

	return pInst;
}

void UITex::Free()
{
	__super::Free();

	SafeRelease(shaderCom);
	SafeRelease(viBufferCom);
	SafeRelease(textureCom);

	for_each(textureGunsCom.begin(), textureGunsCom.end(), [](Texture* pTex) {SafeRelease(pTex); });
	textureGunsCom.clear();
}
