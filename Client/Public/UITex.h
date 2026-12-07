#pragma once
#include "ClientDefines.h"
#include "UIElement.h"

namespace Client
{

	class UITex final : public UIElement
	{
	public:
		enum UI_TEX_TYPE
		{
			PLAYER_GUN_KEY_NUMBER_1, PLAYER_GUN_KEY_NUMBER_2, PLAYER_GUN_KEY_NUMBER_3,
			PLAYER_GUN_TEX,
			PLAYER_GUN_BULLET, PLAYER_SKILL_DASH_BG, PLAYER_SKILL_DASH,
			TEX_KEY_SHIFT, TEX_KEY_E,
			MONSTER_HP_BG,
			MINI_MAP_PLAYER_POS, MINI_MAP_MONSTER_POS, MINI_MAP_BOSS, MINI_DOOR,
			BOSS_ICON, BOSS_HP_BG,
			PLAYER_SKILL_MID,

			PLAYER_SKILL_DASH_EFFECT, PLAYER_DAMAGED_EFFECT,

			PLAYER_SKILL_MID_ANIM,

			PLAYER_KEY_SHIFT, PLAYER_KEY_E, PLAYER_KEY_Q, PLAYER_KEY_F,

			VICTORY,

			TEX_END
		};

		enum UI_TEX_EFFECT_TYPE
		{
			UI_TEX_EFFECT_DEFAULT, UI_TEX_EFFECT_ALPHA,
		};

	public:
		typedef struct ui_tex_desc : public UI_DEFAULT_INFO
		{
			UI_TEX_TYPE			eUITexType;
			UI_TEX_EFFECT_TYPE	eUITexEffectType = UI_TEX_EFFECT_TYPE::UI_TEX_EFFECT_DEFAULT;

			_int				iAnimRow = 0;
			_int				iAnimCol = 0;
			_bool				bUseAnim = false;
			_float				fAnimMaxTime = 0.f;

		} UI_TEX_DESC;

		struct UI_TEX_SCALE_DESC
		{
			_float	fScalingMaxSizeX;
			_float	fScalingMaxSizeY;
			_float	fScalingMinSizeX;
			_float	fScalingMinSizeY;

			_bool	bHold = false;
			_float	fHoldTime = 0.f;
		};

	public:
		UITex(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		UITex(const UITex& Prototype);

	public:
		virtual HRESULT					InitializePrototype() override;
		virtual HRESULT					Initialize(void* pArg) override;
		virtual void					PriorityUpdate(_float fTimeDelta) override;
		virtual void					Update(_float fTimeDelta) override;
		virtual void					LateUpdate(_float fTimeDelta) override;
		virtual HRESULT					Render() override;

	public:
		void							SetGunTexIdx(_int iIdx) { gunTexIdx = iIdx; }

	public:
		void							SetUseTexCoordFlex() { useTexCoordFlex = true; }
		void							SetTexCoordX(_float fTexCoordX) { texCoordX = fTexCoordX; }

	public:
		void							StartAlphaEffect()
		{
			if (uiTexEffectType == UI_TEX_EFFECT_ALPHA)
				startAlphaEffect = true;
		}

		void							StopAnim() { startAnim = false; }
		void							StartAnim() { startAnim = true; }

	public:
		_bool							GetStartScaling() { return startScaling; }
		void							SetScalingDesc(UI_TEX_SCALE_DESC Desc);
		void							StartScaling();

	private:
		UI_TEX_TYPE						uiTexType = UI_TEX_TYPE::TEX_END;
		UI_TEX_EFFECT_TYPE				uiTexEffectType = UI_TEX_EFFECT_TYPE::UI_TEX_EFFECT_DEFAULT;

	private:
		vector<Texture*>				textureGunsCom = { nullptr, nullptr, nullptr, nullptr };
		_int							gunTexIdx = 0;

	private:
		_bool							useTexCoordFlex = false;
		_float							texCoordX = 0.f;

	private:
		_bool							startAlphaEffect = false;
		const _float					maxAlphaTime = 0.5f;
		_float							accAlphaTime = 0.f;

	private:
		_bool							useAnimUI = false;
		_bool							startAnim = true;
		_int							animRow = 0;
		_int							animCol = 0;
		_float							animMaxTime = 0.f;
		_float							accAnimTime = 0.f;

	private:
		_bool							useScaling = false;
		_bool							startScaling = false;
		_float							scalingSP = 0.f;
		_float							scalingMaxSizeX = 0.f;
		_float							scalingMaxSizeY = 0.f;
		_float							scalingMinSizeX = 0.f;
		_float							scalingMinSizeY = 0.f;
		_float							curScale = 0.f;

		_bool							hold = false;
		_float							holdTime = 0.f;

	private:
		HRESULT							BindShaderResources();
		HRESULT							ReadyComponents(void* pArg);

	public:
		static shared_ptr<UITex>		Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		virtual shared_ptr<GameObject>	Clone(void* pArg);
		~UITex() override;
	};

}