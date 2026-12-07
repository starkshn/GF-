#pragma once
#include "EngineDefines.h"
#include "UIParent.h"
#include "UIPanel.h"
#include "UIElement.h"

namespace Engine
{

	class ENGINE_API UIPanel : public UIParent
	{
	public:
		UIPanel(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		UIPanel(const UIPanel& Prototype);

	public:
		virtual HRESULT						InitializePrototype() override;
		virtual HRESULT						Initialize(void* pArg) override;

	public:
		HRESULT								AddChild(UIElement* pUI, string strName, _float fSX, _float fSY);
		UIElement*							GetChildUI(string strName);

	public:
		map<string, shared_ptr<UIElement>>&	GetChildUIContainer() { return childUI; }

	public:
		void								SetEleWorldPoses(vector<_vector> vWorldPoses);
		void								SetTypeMiniMap() { miniMap = true; }
		void								SetBossPos(_fvector vBossPos, _bool bInRange);
		void								SetDoorPos(_fvector vBossPos, _bool bInRange);

	protected:
		map<string, shared_ptr<UIElement>>	childUI;

	
	private:
		vector<_vector>						worldPoses;
		_bool								miniMap = false;

	public:
		virtual shared_ptr<GameObject>		Clone(void* pArg) abstract;
		~UIPanel() override;
	};

}