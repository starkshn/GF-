#pragma once
#include "BaseObject.h"
#include "GameInstance.h"
#include "UIObject.h"
#include "UIParent.h"
#include "UIPanel.h"

namespace Engine
{

	class ENGINE_API UIManager : public BaseObject
	{
	public:
		UIManager();
		~UIManager() override;
		static unique_ptr<UIManager>		Create();
		HRESULT								Initialize();
		void								PriorityUpdate(const _float& fTimeDelta);
		void								Update(const _float& fTimeDelta);
		void								LateUpdate(const _float& fTimeDelta);
		// Panel 추가할 때 사용
		HRESULT								AddPanelUI(string strName, const shared_ptr<UIPanel>& pPanel, UI_SHOW_TYPE eShowType);
		// Panel의 자식으로 추가할 때 사용, UI 생성해서 추가한다.
		HRESULT								AddChildToPanel(string strPanelName, string strAddUIName, UIElement* pUI, _float fSX, _float fSY);
		HRESULT								AddElementUI(string strName, const shared_ptr<UIElement>& pUI);
		void								CheckDeadUI();
		void								AddPlayerUI(UIParent* pPlayerUI);
		void								SetPlayerUIVisible(_bool visible);
		void								AddElementVertical(string strName, const shared_ptr<UIElement>& pUI);
		// 0 : Default, 1 : Yellow
		void								SetDamageFont(_int iDamage, _int iColor, _float fSX, _float fSY);
		void								AllOff();
		UIPanel*							GetPanelUI(string strName);
		UIElement*							GetChildUIFromPanel(string strPanelName, string strAddUIName);
		UIElement*							GetElementUI(string strName);
		UIElement*							GetElementVertical();

	private:
		GameInstance*						gameInstance = nullptr;
		map<string, shared_ptr<UIPanel>>	panels[(_int)UI_SHOW_TYPE::UI_END];
		map<string, shared_ptr<UIElement>>	elements;
		map<string, shared_ptr<UIElement>>	elementsVertical;
		vector<shared_ptr<UIParent>>		playerUIs;
	};

}
