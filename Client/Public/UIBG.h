#pragma once
#include "ClientDefines.h"
#include "UIPanel.h"

namespace Client
{

	class UIBG final : public UIPanel
	{
	public:
		enum UI_BG_TYPE { PLAYER_GUN_INFO, PLAYER_SKILL, PLAYER_SKILL_MID, MOSTER_HP, MINI_MAP, BOSS_HP, BG_END};

	public:
		typedef struct ui_bg_desc : public UIParent::UI_DEFAULT_INFO
		{
			UI_BG_TYPE	eBGType;
		} UI_BG_DESC;

	public:
		UIBG(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		UIBG(const UIBG& Prototype);

	public:
		virtual HRESULT					InitializePrototype() override;
		virtual HRESULT					Initialize(void* pArg) override;
		virtual void					PriorityUpdate(_float fTimeDelta) override;
		virtual void					Update(_float fTimeDelta) override;
		virtual void					LateUpdate(_float fTimeDelta) override;
		virtual HRESULT					Render() override;

	private:
		UI_BG_TYPE						bgType = UI_BG_TYPE::BG_END;

		_bool							dotRender = true;

	private:
		HRESULT							BindShaderResources();
		HRESULT							ReadyComponents(void* pArg);

	public:
		static shared_ptr<UIBG>			Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		virtual shared_ptr<GameObject>	Clone(void* pArg);
		~UIBG() override;
	};

}