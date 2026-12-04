#include "pch.h"
#include "UIHPBar.h"
#include "GameInstance.h"
#include "VIBuffer.h"
#include "Shader.h"
#include "Texture.h"
#include "Transform.h"
#include "GlobalFuncs.h"
#include "MonsterBase.h"

UIHPBar::UIHPBar(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:
	UIElement(pDevice, pContext)
{

}

UIHPBar::UIHPBar(const UIHPBar& Prototype)
	:
	UIElement(Prototype)
{

}

HRESULT UIHPBar::InitializePrototype()
{
	return S_OK;
}

HRESULT UIHPBar::Initialize(void* pArg)
{
	if (pArg)
	{
		UI_HP_BAR_DESC* pDesc = static_cast<UI_HP_BAR_DESC*>(pArg);
		hpType = pDesc->eHPType;
		hpBarColorType = pDesc->eHPBarColor;
		maxHPBarVal = pDesc->fMaxHPBarVal;

		curHP = maxHPBarVal;
		prevHP = maxHPBarVal;
		hpVal = maxHPBarVal;
	}
	else
		return E_FAIL;

	if (maxHPBarVal == -1)
		return E_FAIL;

	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	if (FAILED(ReadyComponents(nullptr)))
		return E_FAIL;

	return S_OK;
}

void UIHPBar::PriorityUpdate(_float fTimeDelta)
{
}

void UIHPBar::Update(_float fTimeDelta)
{
	if (updateHP)
	{
		curUpdateRatio -= (fTimeDelta * 30.f);
		if (curUpdateRatio <= curHP)
		{
			curUpdateRatio = curHP;
			updateHP = false;
		}

		if (once)
		{
			expansionTime += fTimeDelta;
			if (expansionTime > 0.1f)
			{
				once = 0;
			}
		}
		else
		{
			expansionTime -= fTimeDelta;
			if (expansionTime < 0.f)
			{
				once = 1;
				expansionTime = 0.f;
			}
		}

	}


	if (showType == UI_SHOW_TYPE::UI_PERSPECTIVE)
	{
		if (auto pOwner = GetPerspectiveUIOwner())
		{
			_float2 vOwnerSP = pOwner->GetPerspectiveScreenPos();
			_vector vWorldPos = CalWorldPosFromOwnerScreenPos(vOwnerSP);
			transformCom->SetTransformState(Transform::STATE_POS, vWorldPos);
			transformCom->Scaling(GetSizeX(), GetSizeY(), 0.f);

			if (vertical)
			{
				// pUIVertical->ActiveRender();
				auto pCom = static_cast<Transform*>(vertical->GetComponent(TEXT("Com_Transform")));
				
				_float fSizeX = GetSizeX() / 2;
				vWorldPos.m128_f32[0] -= fSizeX;
				
				auto monster = dynamic_pointer_cast<MonsterBase>(pOwner->GetUIOwner());
                if (!monster) { DeActiveRender(); return; }
                _int iMax = monster->GetMaxHP();
				_int iCurHP = monster->GetCurHP();
				_int iHMax = iMax / 2;
				_int iHHMax = iHMax / 2;

				if (iCurHP > iHMax)
				{
					iCurHP -= iHMax;
					vWorldPos.m128_f32[1] += 18;
				}
				
				_float fRatio = (_float)iCurHP / (_float)iHMax;
				vWorldPos.m128_f32[0] += (GetSizeX() * fRatio);

				pCom->SetTransformState(Transform::STATE_POS, vWorldPos);
				pCom->Scaling(10.f, 50.f, 5.f);


				if (!vertical->IsActiveRender())
					vertical = nullptr;

				// pCom->GetTransformState(CTransform::STATE_POS);
			}
		}
	}
}

void UIHPBar::LateUpdate(_float fTimeDelta)
{
	if (showType == UI_SHOW_TYPE::UI_PERSPECTIVE)
	{
		if (!CanRender())
			return;
	}

	if (IsActiveRender())
	{
		gameInstance->AddRenderObject(Renderer::RG_UI, this);

	}

	if (hpOnce == 0)
	{
		hpAcc += fTimeDelta;
		if (hpAcc > 0.3f)
		{
			hpAcc = 0.f;
			hpOnce = 1;
		}
	}
}

HRESULT UIHPBar::Render()
{
	if (FAILED(BindShaderResources()))
		return E_FAIL;

	shaderCom->ApplyPass(UIPass::HorizontalFill);
	viBufferCom->BindBufferDesc();
	viBufferCom->Render();

	return S_OK;
}

void UIHPBar::SetHPVal(_int iVal)
{
	prevHP = curHP;				// 현재값을 이전에 저장
	curUpdateRatio = prevHP;		// m_iPrevHP -> m_iHPVal까지 줄어들 예정
	hpVal = (_float)iVal;			// 현재 값을 저장
	curHP = hpVal;
	updateHP = true;


	if (hpOnce)
	{
		hpOnce = 0;
		vertical = static_cast<UIElement*>(gameInstance->GetVerticalUI());
		if (vertical)
		{
			vertical->ActiveRender();
		}
	}



	//if (m_bHPOnce2)
	//{
	//	m_bHPOnce2 = 0;
	//	return;
	//}


	//if (m_bHPOnce2)
	//{
	//	m_bHPOnce2 = 0;

	//	
	//}
}

void UIHPBar::SetHPValPlayer(_int iVal)
{
	prevHP = curHP;				// 현재값을 이전에 저장
	curUpdateRatio = prevHP;		// m_iPrevHP -> m_iHPVal까지 줄어들 예정
	hpVal = iVal;					// 현재 값을 저장
	curHP = hpVal;
	updateHP = true;


}

HRESULT UIHPBar::BindShaderResources()
{
	if (FAILED(transformCom->BindShaderResource(shaderCom, "g_WorldMatrix")))
		return E_FAIL;

	if (FAILED(shaderCom->BindMatrix("g_ViewMatrix", &viewMatrix)))
		return E_FAIL;

	if (FAILED(shaderCom->BindMatrix("g_ProjMatrix", &projMatrix)))
		return E_FAIL;

	if (FAILED(textureCom->BindShaderResource(shaderCom, "g_Texture", 0)))
		return E_FAIL;

	if (FAILED(hpBarColor->BindShaderResource(shaderCom, "g_TextureHPBarColor", 0)))
		return E_FAIL;

	if (FAILED(shaderCom->BindRawValue("g_fHPMax", &maxHPBarVal, sizeof _float)))
		return E_FAIL;

	if (FAILED(shaderCom->BindRawValue("g_fPrevHP", &prevHP, sizeof _float)))
		return E_FAIL;

	if (FAILED(shaderCom->BindRawValue("g_fCurUpdateHP", &curUpdateRatio, sizeof _float)))
		return E_FAIL;

	if (FAILED(shaderCom->BindRawValue("g_fCurHP", &curHP, sizeof _float)))
		return E_FAIL;


	if (FAILED(shaderCom->BindRawValue("g_fExpansionTime", &expansionTime, sizeof _float)))
		return E_FAIL;

	return S_OK;
}

HRESULT UIHPBar::ReadyComponents(void* pArg)
{
	if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Shader_VtxPosTex_UI"), TEXT("Com_Shader"), reinterpret_cast<Component**>(&shaderCom))))
		return E_FAIL;

	if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_VIBuffer_Rect"), TEXT("Com_VIBuffer"), reinterpret_cast<Component**>(&viBufferCom))))
		return E_FAIL;

	switch (hpType)
	{
	case Client::UIHPBar::HP_PLAYER:
		if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_PlayerHPBarBG"), TEXT("Com_Texture"), reinterpret_cast<Component**>(&textureCom))))
			return E_FAIL;
		break;
	case Client::UIHPBar::HP_MONSTER:
	{
		if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Tex_MonsterHPBG"), TEXT("Com_Texture"), reinterpret_cast<Component**>(&textureCom))))
			return E_FAIL;
	}
		
		break;
	case Client::UIHPBar::HP_TPYE_END:
		break;
	default:
		break;
	}

	switch (hpBarColorType)
	{
	case Client::UIHPBar::HP_BLUE:
		if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_HP_Blue"), TEXT("Com_Texture_Blue"), reinterpret_cast<Component**>(&hpBarColor))))
			return E_FAIL;
		break;
	case Client::UIHPBar::HP_GREEN:
		if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_HP_Green"), TEXT("Com_Texture_Green"), reinterpret_cast<Component**>(&hpBarColor))))
			return E_FAIL;
		break;
	case Client::UIHPBar::HP_RED:
		if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_HP_Red"), TEXT("Com_Texture_Red"), reinterpret_cast<Component**>(&hpBarColor))))
			return E_FAIL;
		break;
	case Client::UIHPBar::HP_COLOR_END:
		break;
	default:
		break;
	}

	return S_OK;
}

shared_ptr<UIHPBar> UIHPBar::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	auto pInst = make_shared<UIHPBar>(pDevice, pContext);

	if (FAILED(pInst->InitializePrototype()))
	{
		SHOW_ERROR_MESSAGE("Failed to Created : CUIHPBar");
		return nullptr;
	}

	return pInst;
}

shared_ptr<GameObject> UIHPBar::Clone(void* pArg)
{
	auto pInst = make_shared<UIHPBar>(*this);

	if (FAILED(pInst->Initialize(pArg)))
	{
		SHOW_ERROR_MESSAGE("Failed to Cloned : CUIHPBar");
		return nullptr;
	}

	return pInst;
}

UIHPBar::~UIHPBar()
{

	shaderCom = nullptr;
	viBufferCom = nullptr;
	textureCom = nullptr;
	hpBarColor = nullptr;
	
}
