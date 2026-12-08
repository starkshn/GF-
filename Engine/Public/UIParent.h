#pragma once
#include "EngineDefines.h"
#include "UIObject.h"
#include "VIBufferRect.h"
#include "Shader.h"
#include "Texture.h"
#include "Transform.h"
#include "GameObject.h"

namespace Engine
{

	class GameInstance;

	class ENGINE_API UIParent abstract : public UIObject
	{
	public:
		typedef struct ui_parent_desc : public UIObject::UI_OBJECT_DESC
		{
			UI_SHOW_TYPE	eShowType;
			UI_TYPE			eUIType;
			_uint			iDepth;
			GameObject*		pUIOwner;
			UIParent*		pPerspectiveUIOwner;
		} UI_DEFAULT_INFO;
		UIParent(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		UIParent(const UIParent& Prototype);
		~UIParent() override;
		virtual shared_ptr<GameObject>	Clone(void* pArg) abstract;
		virtual HRESULT					InitializePrototype() override;
		virtual HRESULT					Initialize(void* pArg) override;
		void							UpdatePerspectiveMatrix();
		_vector							CalWorldPosFromOwnerScreenPos(_float2 vOwnerUIScreenPos);
		_vector							CalWorldPosFromScreenPos(_float fSX, _float fSY);
		_vector							CalScreenPosFromWorldPos(_fvector vWorldPos);
		void							DeActiveRender() { renderAvtive = false; }
		void							ActiveRender() { renderAvtive = true; }
		void							SetUIOwner(GameObject* owner) { uiOwner = owner ? owner->weak_from_this() : weak_ptr<GameObject>{}; }
		_bool							CheckPerspectiveCondition();
		void							SetDoNotRender() { doRender = false; }
		void							SetDoRender() { doRender = true; }
		void							SetDamageFontNum(_int iNum) { damageFontNum = iNum; }
		void							SetDamageFontColor(_int iColor) { damageFontColor = iColor; }
		UI_SHOW_TYPE					GetShowType() { return showType; }
		UI_TYPE							GetUIType() { return uiType; }
		_float							GetSX() { return sx; }
		_float							GetSY() { return sy; }
		_float							GetSizeX() { return sSizeX; }
		_float							GetSizeY() { return sSizeY; }
		_bool							IsActiveRender() { return renderAvtive; }
		shared_ptr<GameObject>			GetUIOwner() { return uiOwner.lock(); }
		shared_ptr<UIParent>			GetPerspectiveUIOwner()
		{
			if (showType == UI_SHOW_TYPE::UI_PERSPECTIVE)
				return perpectiveUIOwner.lock();
			else
				return nullptr;
		}
		_bool							GetPerpectiveUIOwnerIsInFrustum();
		_float2							GetPerspectiveScreenPos()
		{
			if (showType == UI_SHOW_TYPE::UI_PERSPECTIVE)
				return perpectiveScreenPos;
			else
				return _float2{0.f, 0.f};
		}
		_bool							CanRender() { return doRender; }
		_int							GetDamageFontNum() { return damageFontNum; }
		_int							GetDamageFontColor() { return damageFontColor; }
		// 병신임 UI는 z가 0이라 플레이어 위치와 내적할 수 없다.
		_bool							IsInCamera(_uint iTargetLevel);

	private:
		HRESULT							Init(UI_SHOW_TYPE eShowType, UI_TYPE eType, UI_DEFAULT_INFO Desc);
		HRESULT							InitializeOrthoMatrix(UI_DEFAULT_INFO Desc);
		HRESULT							InitializePerpectiveMatrix(UI_DEFAULT_INFO Desc);

	protected:
		UI_SHOW_TYPE					showType = UI_SHOW_TYPE::UI_END;
		UI_TYPE							uiType = UI_TYPE::UI_END;
		_bool							renderAvtive = true;
		weak_ptr<GameObject>			uiOwner;
		weak_ptr<UIParent>				perpectiveUIOwner;

	private:
		_float2							perpectiveScreenPos = {};
		_bool							doRender = false;
		_int							damageFontNum = 0;
		_int							damageFontColor = 0;

	protected:
		VIBufferRect*					viBufferCom = nullptr;
		Shader*							shaderCom = nullptr;
		Texture*						textureCom = nullptr;
	};

}
