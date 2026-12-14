#pragma once
#include "ClientDefines.h"
#include "UIElement.h"

namespace Client
{

	class UIFont final : public UIElement
	{
	public:
		enum FONT_COLOR { FONT_DEFAULT, FONT_BLUE, FONT_GREEN};

	public:
		typedef struct font_desc : public UI_DEFAULT_INFO
		{
			FONT_COLOR	eFontColor;
			_float		fFontScalingSP;

		} UI_FONT_DESC;


	public:
		UIFont(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		UIFont(const UIFont& Prototype);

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

	public:
		_uint							GetNum() { return num; }
		void							SetNum(_uint iNum) { num = iNum; }

	public:
		void							StartIncreaseScaling();
		void							StartDecreaseScaling();
		void							StopScaling();

	private:
		void							IncreaseScaling(_float fTimeDelta);
		void							DecreaseScaling(_float fTimeDelta);

	private:
		_uint							num = 0;
		FONT_COLOR						fontColor = FONT_COLOR::FONT_DEFAULT;

	private:
		_float							fontScalingSP = 0.f;
		_float							maxSizeX = 0.f;
		_float							maxSizeY = 0.f;
		_float							minSizeX = 0.f;
		_float							minSizeY = 0.f;
		_float							accSizeX = 0.f;
		_float							accSizeY = 0.f;
		_bool							startIn = false;
		_bool							startDe = false;

	private:
		Texture*						textureComs[12];


	public:
		static shared_ptr<UIFont>		Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		virtual shared_ptr<GameObject>	Clone(void* pArg);
		~UIFont() override;
	};

}