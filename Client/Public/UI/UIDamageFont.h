#pragma once
#include "ClientDefines.h"
#include "UIElement.h"

namespace Client
{

	class UIDamageFont final : public UIElement
	{
	public:
		enum UI_DAMAGE_FONT_COLOR { UI_DAMAGE_FONT_DEFAULT, UI_DAMAGE_FONT_YELLOW,  };

		typedef struct ui_damage_font_desc : public UI_DEFAULT_INFO
		{
			UI_DAMAGE_FONT_COLOR	eUIDamageFontColor;

			_float					fStartScale;
			_float					fEndSacle;
			_float					fScalingSP;

		} UI_DAMAGE_FONT_DESC;

	public:
		UIDamageFont(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		UIDamageFont(const UIDamageFont& Prototype);

	public:
		virtual HRESULT					InitializePrototype() override;
		virtual HRESULT					Initialize(void* pArg) override;
		virtual void					PriorityUpdate(_float fTimeDelta) override;
		virtual void					Update(_float fTimeDelta) override;
		virtual void					LateUpdate(_float fTimeDelta) override;
		virtual HRESULT					Render() override;

	private:
		HRESULT							BindShaderResources();
		HRESULT							ReadyComponents(void* pArg);

	private:
		UI_DAMAGE_FONT_COLOR			uiDamageColor = UI_DAMAGE_FONT_DEFAULT;
		_float							startScale = 0.f;
		_float							endScale = 0.f;
		_float							scalingSP = 0.f;

		_float							acc = 0.f;

	private:
		Texture*						textureComs[12] = {};

	public:
		static shared_ptr<UIDamageFont>	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		virtual shared_ptr<GameObject>	Clone(void* pArg);
		~UIDamageFont() override;

	};

}