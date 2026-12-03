#include "UIPanel.h"

UIPanel::UIPanel(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:
	UIParent(pDevice, pContext)
{
}

UIPanel::UIPanel(const UIPanel& Prototype)
	:
	UIParent(Prototype)
{
}

HRESULT UIPanel::InitializePrototype()
{
	return S_OK;
}

HRESULT UIPanel::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	return S_OK;
}

HRESULT UIPanel::AddChild(UIElement* pUI, string strName, _float fSX, _float fSY)
{
	if (showType != pUI->GetShowType())
	{
		SHOW_ERROR_MESSAGE("CUIPanel::AddChild Error! Mismatch ShowType!");
		return E_FAIL;
	}

	if (!pUI)
	{
		SHOW_ERROR_MESSAGE("CUIPanel::AddChild Error! pUI is nullptr!");
		return E_FAIL;
	}

	if (GetChildUI(strName))
	{
		SHOW_ERROR_MESSAGE("CUIPanel::AddChild Error! pUI is exist!");
		return E_FAIL;
	}



	Transform* pCom = static_cast<Transform*>(pUI->GetComponent(TEXT("Com_Transform")));
	if (!pCom)
		return E_FAIL;

	// 부모 월드 행렬
	_matrix PanelWorldMatrix = transformCom->GetWorldMatrix();

	_float fPSX = GetSX();
	_float fPSY = GetSY();

	_float fCSX = fPSX + fSX;
	_float fCSY = fPSY + fSY;

	_uint iNumViewPorts = 1;
	D3D11_VIEWPORT ViewportDesc = {};
	deviceContext->RSGetViewports(&iNumViewPorts, &ViewportDesc);

	pCom->SetTransformState(Transform::STATE_POS, XMVectorSet(fCSX - ViewportDesc.Width * 0.5f, -fCSY + ViewportDesc.Height * 0.5f, 0.f, 1.f));

	childUI.insert({ strName, pUI });
	SafeAddRef(pUI);

	return S_OK;
}

UIElement* UIPanel::GetChildUI(string strName)
{
	auto iter = childUI.find(strName);
	if (iter != childUI.end())
		return iter->second;
	return nullptr;
}

void UIPanel::SetEleWorldPoses(vector<_vector> vWorldPoses)
{
	_int iCSize = childUI.size();

	if (vWorldPoses.size() == 0)
	{
		for (_int i = 0; i < iCSize; ++i)
		{
			auto iter = childUI.begin();
			advance(iter, i);

			if (iter->second->GetObjectTag() == "UIMiniMapPlayerPos" || iter->second->GetObjectTag() == "UIMiniMapBossPos" || iter->second->GetObjectTag() == "UIMiniMapDoor")
				continue;

			iter->second->DeActiveRender();
		}
		return;
	}

	static _int iMaxSize = 0;

	worldPoses = vWorldPoses;
	iMaxSize = worldPoses.size();
	_int iIdx = 0;
	
	for (_int i = 0; i < iCSize; ++i)
	{
		auto iter = childUI.begin();
		advance(iter, i);

		if (iter->second->GetObjectTag() == "UIMiniMapPlayerPos" || iter->second->GetObjectTag() == "UIMiniMapBossPos" || iter->second->GetObjectTag() == "UIMiniMapDoor")
			continue;

		if (iIdx < iMaxSize)
		{
			static_cast<Transform*>((iter->second)->GetComponent(TEXT("Com_Transform")))->SetTransformState(Transform::STATE_POS, worldPoses[iIdx++]);
			iter->second->ActiveRender();
		}
		else
		{
			iter->second->DeActiveRender();
		}
	}

	worldPoses.clear();
}

void UIPanel::SetBossPos(_fvector vBossPos, _bool bInRange)
{
	UIParent* pBossMini = nullptr;

	for (auto iter = childUI.begin(); iter != childUI.end(); ++iter)
	{
		if (iter->second->GetObjectTag() == "UIMiniMapBossPos")
		{
			pBossMini = iter->second;
			break;
		}
	}

	if (pBossMini)
	{
		if (!bInRange)
		{
			pBossMini->DeActiveRender();

		}
		else
		{
			Transform* pCom = static_cast<Transform*>(pBossMini->GetComponent(TEXT("Com_Transform")));
			if (pCom)
			{
				pBossMini->ActiveRender();
				pCom->SetTransformState(Transform::STATE_POS, vBossPos);
			}
		}
	}

}

void UIPanel::SetDoorPos(_fvector vBossPos, _bool bInRange)
{
	UIParent* pDoor = nullptr;

	for (auto iter = childUI.begin(); iter != childUI.end(); ++iter)
	{
		if (iter->second->GetObjectTag() == "UIMiniMapDoor")
		{
			pDoor = iter->second;
			break;
		}
	}

	if (pDoor)
	{
		if (!bInRange)
		{
			pDoor->DeActiveRender();
		}
		else
		{
			Transform* pCom = static_cast<Transform*>(pDoor->GetComponent(TEXT("Com_Transform")));
			if (pCom)
			{
				pDoor->ActiveRender();
				pCom->SetTransformState(Transform::STATE_POS, vBossPos);
			}
		}
	}
}

void UIPanel::Free()
{
	__super::Free();

	for_each(childUI.begin(), childUI.end(), [](auto& Pair) 
		{
			if (Pair.second) 
				SafeRelease(Pair.second);
		});

	childUI.clear();
}
