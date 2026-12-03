#include "pch.h"
#include "UIDamageFont.h"
#include "GameInstance.h"
#include "VIBuffer.h"
#include "Shader.h"
#include "Texture.h"
#include "Transform.h"

UIDamageFont::UIDamageFont(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    UIElement(pDevice, pContext)
{
}

UIDamageFont::UIDamageFont(const UIDamageFont& Prototype)
    :
    UIElement(Prototype)
{
}

HRESULT UIDamageFont::InitializePrototype()
{
    return S_OK;
}

HRESULT UIDamageFont::Initialize(void* pArg)
{
    if (!pArg)
        return E_FAIL;

    UI_DAMAGE_FONT_DESC* pDesc = static_cast<UI_DAMAGE_FONT_DESC*>(pArg);
    uiDamageColor = pDesc->eUIDamageFontColor;
    startScale = pDesc->fStartScale;
    endScale = pDesc->fEndSacle;
	scalingSP = pDesc->fScalingSP;

    if (FAILED(__super::Initialize(pArg)))
        return E_FAIL;

    if (FAILED(ReadyComponents(nullptr)))
        return E_FAIL;

    return S_OK;
}

void UIDamageFont::PriorityUpdate(_float fTimeDelta)
{

}

void UIDamageFont::Update(_float fTimeDelta)
{
	if (renderAvtive)
	{
		acc += fTimeDelta * scalingSP;

		if (startScale - acc < endScale)
		{
			acc = endScale;
			renderAvtive = false;
			transformCom->Scaling(startScale - acc, startScale - acc, 1.f);
		}
		else
		{
			transformCom->Scaling(startScale - acc, startScale - acc, 1.f);
		}
	}
	else
	{
		acc = 0.f;
		transformCom->Scaling(startScale, startScale, startScale);
	}
}

void UIDamageFont::LateUpdate(_float fTimeDelta)
{
	if (renderAvtive)
		gameInstance->AddRenderObject(Renderer::RG_UI, this);
}

HRESULT UIDamageFont::Render()
{
	if (FAILED(BindShaderResources()))
		return E_FAIL;

	shaderCom->ApplyPass(UIPass::DamageNumber);
	viBufferCom->BindBufferDesc();
	viBufferCom->Render();

	return S_OK;
}

HRESULT UIDamageFont::BindShaderResources()
{
	if (FAILED(transformCom->BindShaderResource(shaderCom, "g_WorldMatrix")))
		return E_FAIL;

	if (FAILED(shaderCom->BindMatrix("g_ViewMatrix", &viewMatrix)))
		return E_FAIL;

	if (FAILED(shaderCom->BindMatrix("g_ProjMatrix", &projMatrix)))
		return E_FAIL;

	if (FAILED(textureComs[GetDamageFontNum()]->BindShaderResource(shaderCom, "g_Texture")))
		return E_FAIL;

	_int iColor = GetDamageFontColor();
	if (FAILED(shaderCom->BindRawValue("g_iDamageFontColor", &iColor, sizeof _int)))
		return E_FAIL;

	_float fRatio = (acc + endScale) / startScale;
	// cout << fRatio << endl;
	if (FAILED(shaderCom->BindRawValue("g_CurAlphaTime", &fRatio, sizeof _float)))
		return E_FAIL;

	return S_OK;
}

HRESULT UIDamageFont::ReadyComponents(void* pArg)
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

	return S_OK;
}

UIDamageFont* UIDamageFont::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	UIDamageFont* pInst = new UIDamageFont(pDevice, pContext);

	if (FAILED(pInst->InitializePrototype()))
	{
		SHOW_ERROR_MESSAGE("Failed to Created : CUIDamageFont");
		SafeRelease(pInst);
	}

	return pInst;
}

UIDamageFont* UIDamageFont::Clone(void* pArg)
{
	UIDamageFont* pInst = new UIDamageFont(*this);

	if (FAILED(pInst->Initialize(pArg)))
	{
		SHOW_ERROR_MESSAGE("Failed to Cloned : CUIDamageFont");
		SafeRelease(pInst);
	}

	return pInst;
}

void UIDamageFont::Free()
{
	__super::Free();

	SafeRelease(shaderCom);
	SafeRelease(viBufferCom);
	SafeRelease(textureCom);

	for (_int i = 0; i < 12; ++i)
		SafeRelease(textureComs[i]);
}
