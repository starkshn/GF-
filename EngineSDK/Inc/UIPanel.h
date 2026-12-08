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
		~UIPanel() override;
		virtual shared_ptr<GameObject>		Clone(void* pArg) abstract;
		virtual HRESULT						InitializePrototype() override;
		virtual HRESULT						Initialize(void* pArg) override;
		HRESULT								AddChild(UIElement* pUI, string strName, _float fSX, _float fSY);
		void								SetEleWorldPoses(vector<_vector> vWorldPoses);
		void								SetTypeMiniMap() { miniMap = true; }
		void								SetBossPos(_fvector vBossPos, _bool bInRange);
		void								SetDoorPos(_fvector vBossPos, _bool bInRange);
		UIElement*							GetChildUI(string strName);
		map<string, shared_ptr<UIElement>>&	GetChildUIContainer() { return childUI; }

	protected:
		map<string, shared_ptr<UIElement>>	childUI;

	private:
		vector<_vector>						worldPoses;
		_bool								miniMap = false;
	};

}
