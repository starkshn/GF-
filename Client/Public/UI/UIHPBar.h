#pragma once
#include "ClientDefines.h"
#include "UIElement.h"
#include "UIBG.h"

namespace Client
{

	class UIHPBar : public UIElement
	{
	public:
		enum HP_TYPE { HP_PLAYER, HP_MONSTER, HP_TPYE_END};
		enum HP_COLOR { HP_BLUE, HP_GREEN, HP_RED, HP_COLOR_END};

	public:
		typedef struct hp_desc : public UI_DEFAULT_INFO
		{
			HP_TYPE		eHPType;
			HP_COLOR	eHPBarColor;
			_float		fMaxHPBarVal;

		} UI_HP_BAR_DESC;


	public:
		UIHPBar(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		UIHPBar(const UIHPBar& Prototype);

	public:
		virtual HRESULT					InitializePrototype() override;
		virtual HRESULT					Initialize(void* pArg) override;
		virtual void					PriorityUpdate(_float fTimeDelta) override;
		virtual void					Update(_float fTimeDelta) override;
		virtual void					LateUpdate(_float fTimeDelta) override;
		virtual HRESULT					Render() override;

	public:
		_float							GetHPVal() { return hpVal;  }
		void							SetHPVal(_int iVal);


		void							SetHPValPlayer(_int iVal);

	private:
		HP_TYPE							hpType = HP_TYPE::HP_PLAYER;
		HP_COLOR						hpBarColorType = HP_COLOR::HP_BLUE;

	private:
		_float							maxHPBarVal = -1;
		_float							hpVal = 0;
		_float							curHP = -1;
		_float							prevHP = -1;
		_float							dummy = 0.f;
		_float							curUpdateRatio = 0;
		_bool							updateHP = false;

	private:
		_float							expansionTime = 0.f;
		_bool							once = 1;

	protected:
		Texture*						hpBarColor = nullptr;

		UIElement*						vertical = nullptr;

		_float							hpAcc = 0.f;
		_bool							hpOnce = 1;
		// _bool m_bHPOnce2 = 1;

	protected:
		virtual HRESULT					BindShaderResources();
		virtual HRESULT					ReadyComponents(void* pArg);

	public:
		static shared_ptr<UIHPBar>		Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		virtual shared_ptr<GameObject>	Clone(void* pArg);
		~UIHPBar() override;
	};

}