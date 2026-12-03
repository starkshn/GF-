#include "pch.h"
#include "UITexPerspective.h"
#include "GameInstance.h"
#include "VIBuffer.h"
#include "Shader.h"
#include "Texture.h"
#include "Transform.h"
#include "LevelGamePlay.h"

UITexPerspective::UITexPerspective(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:
	UIElement(pDevice, pContext)
{
}

UITexPerspective::UITexPerspective(const UITexPerspective& Prototype)
	:
	UIElement(Prototype)
{
}

HRESULT UITexPerspective::InitializePrototype()
{
	return S_OK;
}

HRESULT UITexPerspective::Initialize(void* pArg)
{
	if (!pArg)
		return E_FAIL;

	UI_TEX_P_DESC* pDesc = static_cast<UI_TEX_P_DESC*>(pArg);
	if (pDesc)
	{
		uiTexPType = pDesc->eUITexPType;
	}

	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	if (FAILED(ReadyComponents(nullptr)))
		return E_FAIL;
	
	return S_OK;
}

void UITexPerspective::PriorityUpdate(_float fTimeDelta)
{
}

void UITexPerspective::Update(_float fTimeDelta)
{
	if (showType != UI_SHOW_TYPE::UI_PERSPECTIVE)
		return;

	if (IsActiveRender())
	{
		if (GetTargetObj())
		{
			auto pCurLevel = gameInstance->GetCurrentLevel();
			if (!pCurLevel)
				return;

			if (static_cast<LevelGamePlay*>(pCurLevel)->IsGoToBossLevel())
			{
				DeActiveRender();
				return;
			}

			if (!GetTargetObj()->IsObjInCam(LEVEL_GLOBAL))
				return;

			Transform* pCom = static_cast<Transform*>(GetTargetObj()->GetComponent(TEXT("Com_Transform")));
			if (pCom)
			{
				_vector vWorldPos = pCom->GetTransformState(Transform::STATE_POS);

				// Cal World -> View -> World
				_float4 vWorldPosTmp = { };
				XMStoreFloat4(&vWorldPosTmp, CalScreenPosFromWorldPos(vWorldPos));
				_vector vNewWorldPos = CalWorldPosFromScreenPos(vWorldPosTmp.x, vWorldPosTmp.y);
				transformCom->SetTransformState(Transform::STATE_POS, vNewWorldPos);
				transformCom->Scaling(sSizeX, sSizeY, 1.f);
			}
		}
	}
}

void UITexPerspective::LateUpdate(_float fTimeDelta)
{
	if (IsActiveRender())
		gameInstance->AddRenderObject(Renderer::RG_UI, this);
}

HRESULT UITexPerspective::Render()
{
	if (FAILED(BindShaderResources()))
		return E_FAIL;

	shaderCom->ApplyPass(UIPass::Textured);
	viBufferCom->BindBufferDesc();
	viBufferCom->Render();

	return S_OK;
}

HRESULT UITexPerspective::BindShaderResources()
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

HRESULT UITexPerspective::ReadyComponents(void* pArg)
{
	if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Shader_VtxPosTex_UI"), TEXT("Com_Shader"), reinterpret_cast<Component**>(&shaderCom))))
		return E_FAIL;

	if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_VIBuffer_Rect"), TEXT("Com_VIBuffer"), reinterpret_cast<Component**>(&viBufferCom))))
		return E_FAIL;

	switch (uiTexPType)
	{
	case Client::UITexPerspective::UI_TEX_P_DOOR:
	{
		if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_UI_Tex_Door"), TEXT("Com_Texture"), reinterpret_cast<Component**>(&textureCom))))
			return E_FAIL;
	}
		break;
	case Client::UITexPerspective::UI_TEX_P_END:
		break;
	default:
		break;
	}

	return S_OK;
}

UITexPerspective* UITexPerspective::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	UITexPerspective* pInst = new UITexPerspective(pDevice, pContext);

	if (FAILED(pInst->InitializePrototype()))
	{
		SHOW_ERROR_MESSAGE("Failed to Created : CUITexPerspective");
		SafeRelease(pInst);
	}

	return pInst;
}

UITexPerspective* UITexPerspective::Clone(void* pArg)
{
	UITexPerspective* pInst = new UITexPerspective(*this);

	if (FAILED(pInst->Initialize(pArg)))
	{
		SHOW_ERROR_MESSAGE("Failed to Cloned : CUITexPerspective");
		SafeRelease(pInst);
	}

	return pInst;
}

void UITexPerspective::Free()
{
	__super::Free();

	SafeRelease(shaderCom);
	SafeRelease(viBufferCom);
	SafeRelease(textureCom);
}
