#pragma once
#include "Base.h"
#include "GameInstance.h"
#include "UIObject.h"
#include "UIParent.h"
#include "UIPanel.h"

BEGIN(Engine)

class ENGINE_DLL UIManager : public Base
{
public:
	UIManager();
	virtual ~UIManager() override = default;

public:
	HRESULT						Initialize();
	void						PriorityUpdate(const _float& fTimeDelta);
	void						Update(const _float& fTimeDelta);
	void						LateUpdate(const _float& fTimeDelta);

public:
	// Panel 추가할 때 사용
	HRESULT						AddPanelUI(string strName, UIPanel* pPanel, UI_SHOW_TYPE eShowType);
	UIPanel*					GetPanelUI(string strName);

	// Panel의 자식으로 추가할 때 사용, UI 생성해서 추가한다.
	HRESULT						AddChildToPanel(string strPanelName, string strAddUIName, UIElement* pUI, _float fSX, _float fSY);
	UIElement*					GetChildUIFromPanel(string strPanelName, string strAddUIName);

	HRESULT						AddElementUI(string strName, UIElement* pUI);
	UIElement*					GetElementUI(string strName);

public:
	void						CheckDeadUI();


public:
	void						AddPlayerUI(UIParent* pPlayerUI);
	void						RenderOffPlayerUI();
	void						RenderOnPlayerUI();

	
public:
	void						AddElementVertical(string strName, UIElement* pUI);
	UIElement*					 GetElementVertical();


public:
	// 0 : Default, 1 : Yellow
	void						SetDamageFont(_int iDamage, _int iColor, _float fSX, _float fSY);


public:
	void						AllOff();

private:
	GameInstance*				gameInstance = nullptr;
	map<string, UIPanel*>		panels[(_int)UI_SHOW_TYPE::UI_END];
	map<string, UIElement*>	elements;


	map<string, UIElement*>	elementsVertical;


private:
	vector<UIParent*>			playerUIs;


public:
	static UIManager*			Create();
	virtual void				Free() override;
};

END