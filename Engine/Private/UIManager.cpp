#include "UIManager.h"
#include "GameInstance.h"
#include "Layer.h"

UIManager::UIManager()
	:
	gameInstance(GameInstance::GetInstance())
{
}

HRESULT UIManager::Initialize()
{
	return S_OK;
}

void UIManager::PriorityUpdate(const _float& fTimeDelta)
{
}

void UIManager::Update(const _float& fTimeDelta)
{
	CheckDeadUI();
}

void UIManager::LateUpdate(const _float& fTimeDelta)
{
}

HRESULT UIManager::AddPanelUI(string strName, UIPanel* pPanel, UI_SHOW_TYPE eShowType)
{
	if (!pPanel)
		return E_FAIL;

	UIParent* pPenel = GetPanelUI(strName);
	if (pPenel)
	{
		SHOW_ERROR_MESSAGE("CUIManager::AddPanelUI Error! Exist Panel UI");
		return E_FAIL;
	}

	panels[(_int)eShowType].insert({ strName, static_pointer_cast<UIPanel>(pPanel->shared_from_this()) });
	return S_OK;
}

UIPanel* UIManager::GetPanelUI(string strName)
{
	for (_int i = 0; i < (_int)UI_SHOW_TYPE::UI_END; ++i)
	{
		auto iter = panels[i].find(strName);
		if (iter != panels[i].end())
			return iter->second.get();
	}
	return nullptr;
}

HRESULT UIManager::AddChildToPanel(string strPanelName, string strAddUIName, UIElement* pUI, _float fSX, _float fSY)
{
	UIPanel* pPanel = nullptr;
	if (pPanel = GetPanelUI(strPanelName))
	{
		if (!pPanel)
		{
			SHOW_ERROR_MESSAGE("CUIManager::AddChildToPanel Error! pPanel is nullptr");
			return E_FAIL;
		}
		pPanel->AddChild(pUI, strAddUIName, fSX, fSY);
	}
	return S_OK;
}

UIElement* UIManager::GetChildUIFromPanel(string strPanelName, string strAddUIName)
{
	UIPanel* pPanel = nullptr;
	if (pPanel = GetPanelUI(strPanelName))
	{
		if (!pPanel)
		{
			SHOW_ERROR_MESSAGE("CUIManager::GetChildUIFromPanel Error! pPanel is nullptr");
			return nullptr;
		}

		return pPanel->GetChildUI(strAddUIName);
	}
	return nullptr;
}

HRESULT UIManager::AddElementUI(string strName, UIElement* pUI)
{
	if (GetElementUI(strName))
	{
		SHOW_ERROR_MESSAGE("CUIManager::AddElementUI Error! pUI is Exist");
		return E_FAIL;
	}

	elements.insert({ strName, static_pointer_cast<UIElement>(pUI->shared_from_this()) });
	return S_OK;
}

UIElement* UIManager::GetElementUI(string strName)
{
	auto iter = elements.find(strName);
	if (iter != elements.end())
		return iter->second.get();
	return nullptr;
}

void UIManager::CheckDeadUI()
{
	for (_int i = 0; i < (_int)UI_SHOW_TYPE::UI_END; ++i)
	{
		for (auto iter = panels[i].begin(); iter != panels[i].end(); )
		{
			if (UIParent* pUI = static_cast<UIParent*>(iter->second.get()))
			{
				if (pUI->GetRemoveFromLayerNextTick())
				{
					_int iCurLevel = gameInstance->GetCurrentLevelIndex();

					UIPanel* pCurRemovePanel = static_cast<UIPanel*>(pUI);
					map<string, shared_ptr<UIElement>>& ChildContainer = pCurRemovePanel->GetChildUIContainer();

					for (auto citer = ChildContainer.begin(); citer != ChildContainer.end(); )
					{
						if (UIElement* pChildUI = static_cast<UIElement*>(citer->second.get()))
						{
							// m_Panels[i].erase(iter->first);
							gameInstance->RemoveObject(iCurLevel, pChildUI);
						}

						citer = ChildContainer.erase(citer); // 반복자
					}

					gameInstance->RemoveObject(iCurLevel, pUI);

					iter = panels[i].erase(iter);
				}
				else
				{
					++iter;
				}
			}
			else
			{
				++iter;
			}
		}

	}
}

void UIManager::AddPlayerUI(UIParent* pPlayerUI)
{
	if (pPlayerUI) playerUIs.push_back(static_pointer_cast<UIParent>(pPlayerUI->shared_from_this()));
}

void UIManager::SetPlayerUIVisible(_bool visible)
{
    for (const auto& playerUI : playerUIs)
    {
        if (visible)
            playerUI->ActiveRender();
        else
            playerUI->DeActiveRender();
    }
}

void UIManager::AddElementVertical(string strName, UIElement* pUI)
{
	elementsVertical.insert({ strName, static_pointer_cast<UIElement>(pUI->shared_from_this()) });
	// SafeAddRef(pUI);
}

UIElement* UIManager::GetElementVertical()
{
	for (auto iter = elementsVertical.begin(); iter != elementsVertical.end(); ++iter)
	{
		if ((iter->second)->IsActiveRender())
			continue;
		else
			return iter->second.get();
	}
	return nullptr;
}

void UIManager::SetDamageFont(_int iDamage, _int iColor, _float fSX, _float fSY)
{
	_int iNum = iDamage;
	_int iNums = 0;

	vector<_int> Values;

	// 999
	while (iNum != 0)
	{
		iNum /= 10;
		++iNums;
	}

	_int iTmp = iDamage;

	// 999 / 100 => 9
	// 99 / 10 => 9
	// 9 / 1 => 9
	for (_int i = iNums; i > 0; --i)
	{
		Values.push_back(iTmp / (_int)pow(10, i - 1));
		iTmp %= (_int)pow(10, i - 1);
	}

	vector<UIElement*> Damages;
	for (auto iter = elements.begin(); iter != elements.end(); ++iter)
	{
		if (iter->second->GetUIType() == UI_TYPE::UI_DAMAGE_FONT && !iter->second->IsActiveRender())
			if (iter->second)
				Damages.push_back(iter->second.get());

		if (Damages.size() == iNums)
			break;
	}

	// 여기서 전달받은 fSX, fSY와 데미지 크기에 따라 fOffset크기를 잡고 스크린 좌표 설정해야한다.
	// Cal SX, SY
	_float fOffSet = 25.f;
	_float fStartSX = fSX - fOffSet * (iNums / 2);

	for (_int i = 0; i < Damages.size(); ++i)
	{
		_vector vWorldPos = Damages[i]->CalWorldPosFromScreenPos(fStartSX + fOffSet * i, fSY);
		Transform* pCom = static_cast<Transform*>(Damages[i]->GetComponent(TEXT("Com_Transform")));
		pCom->SetTransformState(Transform::STATE_POS, vWorldPos);
		Damages[i]->SetDamageFontNum(Values[i]);
		Damages[i]->SetDamageFontColor(iColor);
		Damages[i]->ActiveRender();
	}
}

void UIManager::AllOff()
{
	
}


unique_ptr<UIManager> UIManager::Create()
{
	auto pInst = make_unique<UIManager>();

	if (FAILED(pInst->Initialize()))
	{
		SHOW_ERROR_MESSAGE("Failed to Created : CUIManager");
		return nullptr;
	}

	return pInst;
}

UIManager::~UIManager() = default;
