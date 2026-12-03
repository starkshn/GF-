#include "pch.h"
#include "UIFont.h"
#include "GameInstance.h"
#include "VIBuffer.h"
#include "Shader.h"
#include "Texture.h"
#include "Transform.h"

UIFont::UIFont(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:
	UIElement(pDevice, pContext)
{
}

UIFont::UIFont(const UIFont& Prototype)
	:
	UIElement(Prototype)
{
}

HRESULT UIFont::InitializePrototype()
{
	return S_OK;
}

HRESULT UIFont::Initialize(void* pArg)
{
	if (pArg)
	{
		UI_FONT_DESC* pDesc = static_cast<UI_FONT_DESC*>(pArg);
		fontColor = pDesc->eFontColor;

		if (pDesc->fFontScalingSP != 0.f)
			fontScalingSP = pDesc->fFontScalingSP;
	}

	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	if (FAILED(ReadyComponents(nullptr)))
		return E_FAIL;


	maxSizeX = sSizeX + 50.f;
	maxSizeY = sSizeY + 50.f;

	minSizeX = sSizeX;
	minSizeY = sSizeY;

	return S_OK;
}

void UIFont::PriorityUpdate(_float fTimeDelta)
{
}

void UIFont::Update(_float fTimeDelta)
{
	if (startIn)
		IncreaseScaling(fTimeDelta);
	else if (startDe)
		DecreaseScaling(fTimeDelta);
}

void UIFont::LateUpdate(_float fTimeDelta)
{
	if (renderAvtive)
		gameInstance->AddRenderObject(Renderer::RG_UI, this);
}

HRESULT UIFont::Render()
{
	if (FAILED(BindShaderResources()))
		return E_FAIL;

	shaderCom->ApplyPass(UIPass::FontColor);
	viBufferCom->BindBufferDesc();
	viBufferCom->Render();

	return S_OK;
}

HRESULT UIFont::BindShaderResources()
{
	if (FAILED(transformCom->BindShaderResource(shaderCom, "g_WorldMatrix")))
		return E_FAIL;

	if (FAILED(shaderCom->BindMatrix("g_ViewMatrix", &viewMatrix)))
		return E_FAIL;

	if (FAILED(shaderCom->BindMatrix("g_ProjMatrix", &projMatrix)))
		return E_FAIL;

	_uint iIdx = GetNum();
	if (FAILED(textureComs[iIdx]->BindShaderResource(shaderCom, "g_Texture")))
		return E_FAIL;

	_int iColor = _int(fontColor);
	if (FAILED(shaderCom->BindRawValue("g_iFontColorType", &iColor, sizeof _int)))
		return E_FAIL;

	switch (fontColor)
	{
	case Client::UIFont::FONT_DEFAULT:
		break;
	case Client::UIFont::FONT_BLUE:
		if (FAILED(textureCom->BindShaderResource(shaderCom, "g_TextureFontColor", 0)))
			return E_FAIL;
		break;
	case Client::UIFont::FONT_GREEN:
		if (FAILED(textureCom->BindShaderResource(shaderCom, "g_TextureFontColor", 0)))
			return E_FAIL;
		break;
	default:
		break;
	}

	return S_OK;
}

HRESULT UIFont::ReadyComponents(void* pArg)
{
	if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Shader_VtxPosTex_UI"), TEXT("Com_Shader"), reinterpret_cast<Component**>(&shaderCom))))
		return E_FAIL;

	if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_VIBuffer_Rect"), TEXT("Com_VIBuffer"), reinterpret_cast<Component**>(&viBufferCom))))
		return E_FAIL;

	// Tex
	if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Font_0"), TEXT("Com_Texture_0"), reinterpret_cast<Component**>(&textureComs[0]))))
		return E_FAIL;

	if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Font_1"), TEXT("Com_Texture_1"), reinterpret_cast<Component**>(&textureComs[1]))))
		return E_FAIL;

	if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Font_2"), TEXT("Com_Texture_2"), reinterpret_cast<Component**>(&textureComs[2]))))
		return E_FAIL;

	if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Font_3"), TEXT("Com_Texture_3"), reinterpret_cast<Component**>(&textureComs[3]))))
		return E_FAIL;

	if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Font_4"), TEXT("Com_Texture_4"), reinterpret_cast<Component**>(&textureComs[4]))))
		return E_FAIL;

	if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Font_5"), TEXT("Com_Texture_5"), reinterpret_cast<Component**>(&textureComs[5]))))
		return E_FAIL;

	if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Font_6"), TEXT("Com_Texture_6"), reinterpret_cast<Component**>(&textureComs[6]))))
		return E_FAIL;

	if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Font_7"), TEXT("Com_Texture_7"), reinterpret_cast<Component**>(&textureComs[7]))))
		return E_FAIL;

	if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Font_8"), TEXT("Com_Texture_8"), reinterpret_cast<Component**>(&textureComs[8]))))
		return E_FAIL;

	if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Font_9"), TEXT("Com_Texture_9"), reinterpret_cast<Component**>(&textureComs[9]))))
		return E_FAIL;

	if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Font_10"), TEXT("Com_Texture_10"), reinterpret_cast<Component**>(&textureComs[10]))))
		return E_FAIL;

	if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Font_11"), TEXT("Com_Texture_11"), reinterpret_cast<Component**>(&textureComs[11]))))
		return E_FAIL;


	switch (fontColor)
	{
	case Client::UIFont::FONT_DEFAULT:

		break;
	case Client::UIFont::FONT_BLUE:
		if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Font_Blue"), TEXT("Com_Texture_12"), reinterpret_cast<Component**>(&textureCom))))
			return E_FAIL;
		break;
	case Client::UIFont::FONT_GREEN:
		if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Font_Green"), TEXT("Com_Texture_13"), reinterpret_cast<Component**>(&textureCom))))
			return E_FAIL;
		break;
	default:
		break;
	}

	return S_OK;
}

void UIFont::StartIncreaseScaling()
{
	if (!startIn)
	{
		accSizeX = minSizeX;
		accSizeY = minSizeY;

		startIn = true;
		startDe = false;
	}
}

void UIFont::StartDecreaseScaling()
{
	if (!startDe)
	{
		startIn = false;
		startDe = true;
	}
}

void UIFont::StopScaling()
{

	startIn = false;
	startDe = false;

	transformCom->Scaling(minSizeX, minSizeY, 1.f);
}

void UIFont::IncreaseScaling(_float fTimeDelta)
{
	accSizeX += fontScalingSP * fTimeDelta;
	accSizeX = min(maxSizeX, accSizeX);

	accSizeY += fontScalingSP * fTimeDelta;
	accSizeY = min(maxSizeY, accSizeY);

	transformCom->Scaling(accSizeX, accSizeY, 1.f);
}

void UIFont::DecreaseScaling(_float fTimeDelta)
{
	accSizeX = max(minSizeX, accSizeX -= fontScalingSP * fTimeDelta);
	accSizeY = max(minSizeY, accSizeY -= fontScalingSP * fTimeDelta);
	transformCom->Scaling(accSizeX, accSizeY, 1.f);
}

UIFont* UIFont::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	UIFont* pInst = new UIFont(pDevice, pContext);

	if (FAILED(pInst->InitializePrototype()))
	{
		SHOW_ERROR_MESSAGE("Failed to Created : CUIFont");
		SafeRelease(pInst);
	}

	return pInst;
}

UIFont* UIFont::Clone(void* pArg)
{
	UIFont* pInst = new UIFont(*this);

	if (FAILED(pInst->Initialize(pArg)))
	{
		SHOW_ERROR_MESSAGE("Failed to Cloned : CUIFont");
		SafeRelease(pInst);
	}

	return pInst;
}

void UIFont::Free()
{
	__super::Free();

	SafeRelease(shaderCom);
	SafeRelease(viBufferCom);
	SafeRelease(textureCom);

	for (_int i = 0; i < 12; ++i)
		SafeRelease(textureComs[i]);
}
