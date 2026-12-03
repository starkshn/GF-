#pragma once
#include "ClientDefines.h"
#include "UIElement.h"

namespace Client
{

class UITexPerspective final : public UIElement
{
public:
	enum UI_TEX_PERSPECTIVE_TYPE { UI_TEX_P_DOOR, UI_TEX_P_END, };

public:
	typedef struct ui_tex_p_desc : UI_DEFAULT_INFO
	{
		UI_TEX_PERSPECTIVE_TYPE eUITexPType;	
	} UI_TEX_P_DESC;

private:
	UITexPerspective(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	UITexPerspective(const UITexPerspective& Prototype);
	virtual ~UITexPerspective() override = default;

public:
	virtual HRESULT			InitializePrototype() override;
	virtual HRESULT			Initialize(void* pArg) override;
	virtual void			PriorityUpdate(_float fTimeDelta) override;
	virtual void			Update(_float fTimeDelta) override;
	virtual void			LateUpdate(_float fTimeDelta) override;
	virtual HRESULT			Render() override;

public:
	void					SetTargetObj(GameObject* pTargetObj) { targetObj = pTargetObj; }
	GameObject*			GetTargetObj() { return targetObj; }

private:
	UI_TEX_PERSPECTIVE_TYPE	uiTexPType = UI_TEX_P_END;
	GameObject*			targetObj = nullptr;

private:
	HRESULT					BindShaderResources();
	HRESULT					ReadyComponents(void* pArg);

public:
	static UITexPerspective* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual UITexPerspective*	Clone(void* pArg);
	virtual void			Free() override;
};

}