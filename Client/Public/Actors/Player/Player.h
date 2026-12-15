#pragma once

#include "ClientDefines.h"
#include "StateObjectContainer.h"
#include "Model.h"
#include "PlayerBody.h"
#include "PlayerWeapon.h"

namespace Engine
{

	class Collider;

}
namespace Client
{

	class PlayerBody;
	class PlayerWeapon;

	class Player final : public StateObjectContainer
	{
	public:
		typedef struct player_desc : public CONTAINER_OBJECT_DESC
		{

			_float	fMouseSensor = {};

		} PLAYER_DESC;

	public:
		enum PS
		{
			RESET = 0,
			IDLE = 0x00000001,
			WALK = STATE_IDLE << 1,
			JUMP = STATE_IDLE << 2,
			FIRE = STATE_IDLE << 3,
			RELOAD = STATE_IDLE << 4,
			PUT = STATE_IDLE << 5,
			DRAW = STATE_IDLE << 6,
			DASH = STATE_IDLE << 7,
		};

	private:
		enum KEY_DOWN_DIR
		{
			LEFT = 0x000000001,
			RIGHT = LEFT << 1,
			FRONT = LEFT << 2,
			BACK = LEFT << 3,
		};

	public:
		Player(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		Player(const Player& Prototype);

	public:
		virtual HRESULT					InitializePrototype() override;
		virtual HRESULT					Initialize(void* pArg) override;
		virtual void					PriorityUpdate(_float fTimeDelta) override;
		virtual void					Update(_float fTimeDelta) override;
		virtual void					LateUpdate(_float fTimeDelta) override;
		virtual HRESULT					Render() override;

	private:
		void							InitHPUI();
		void							InitGunUI();

	private:
		void							HandleInput(_float fTimeDelta);
		void							KeyMove(_float fTimeDelta);
		void							KeyLook();
		void							KeyReload(_float fTimeDelta);
		void							KeyFire(_float fTimeDelta);
		void							KeySwap(_float fTimeDelta);
		void							KeyDash(_float fTimeDelta);
		void							KeySkillMid(_float fTimeDelta);
		void							LockCursorToCenter();
		void							UpdateCurrentEndAnimation();

	private:
		PlayerBody*						GetPlayerBody();
		PlayerWeapon*					GetPlayerWeapon();

	public:
		_uint							GetCurrentModelIndex();
		_uint							GetNextDrawModelIndex() { return nextDrawModelIndex; }
		_uint							GetPendingState() { return pendingState; }
		void							SetPendingState(_uint iState) { pendingState = iState; }

	private:
		void							SetNextDrawModelIndex(_uint iNextDrawModelIndex) { nextDrawModelIndex = iNextDrawModelIndex; }
		void							ReadyToPlayPutAnimation(_uint iNextDrawModelIndex);

	public:
		void							SetCurrentEndAnimationName(string strCurEndAnimName) { currentEndAnimationName = strCurEndAnimName; }
		void							SetCurrentAlertAnimationName(string strCurAlertAnimName) { currentAlertAnimationName = strCurAlertAnimName; }

	private:
		void							ActivateGunMuzzleEffect(_uint iGunFireCount);
		void							ClearPendingState() { pendingState &= RESET; }

	public:
		void							SetResetState(_uint iState) { resetState &= RESET; resetState = iState; }
		_uint							GetResetState() { return resetState; }

	public:
		virtual void					SetDamage(_int iDamage) override;
		virtual void					UpdateHPUI() override;

		_bool							CheckMag();
		void							UpdateUIGunFire();
		void							UpdateUIReload();
		void							UpdateUIGunMagSwap(_int iNextModel);

	private:
		void							UpdateDash(_float fTimeDelta);

		void							UpdateDashUI(_float fTimeDelta);
		void							UpdateDashUIEffect(_float fTimeDelta);

	private:
		_uint							nextDrawModelIndex = 0;
		_float							mouseSensor = 0.2f;
		_bool							lockCursorPos = true;
		string							currentEndAnimationName = "NONE";
		string							currentAlertAnimationName = "NONE";
		_uint							pendingState = 0;
		_uint							movePressCount = 0;
		_uint							resetState = 0;

	private:
		_bool							startAcc = false;
		_float							accAttackCoolTime = 0.f;
		const _float					attackCoolTimes[4] = { 0.35f, 0.4f, 0.55f, 0.6f };

	private:
		_uint							keyDir = 0;

	private:
		_uint							defaultFireCount = 0;
		const _uint						defaultFireCountMax = 2;

	private:
		const _uint						maxHP = 200;
		string							hpFontBlueNames[3] = { "UIPlayerHPBlueFirst", "UIPlayerHPBlueTwo", "UIPlayerHPBlueThree" };
		_uint							fontBlueNums[3] = {};

		string							hpFontGreenNames[3] = { "UIPlayerHPGreenFirst", "UIPlayerHPGreenTwo", "UIPlayerHPGreenThree" };
		_uint							fontGreenNums[3] = {};

	private:
		vector<_int>					curMagCnt{ 9, 15, 15, 15 };		// ÇöÀç ÅºÃ¢ ÃÑ¾Ë ¼ö
		vector<_int>					magCnt{ -1, 99, 99, 99 };		// ÀüÃ¼ ÅºÃ¢ ÃÑ¾Ë ¼ö
		vector<_int>					maxMagCnt{ 9, 15, 15, 15 };		// ÅºÃ¢ ÃÖ´ë ÃÑ¾Ë ¼ö
	
		string							bulletFonts[6] =
			{
				"UIPlayerBulletFontFirst", "UIPlayerBulletFontTwo", "UIPlayerBulletFontThree", "UIPlayerBulletFontFour", "UIPlayerBulletFontFive",
				"UIPlayerBulletFontSix"
	};

	private:
		_bool							dash = false;
		_int							dashDir = BACK;
		_float							dashTime = 0.2f;
		_float							dashSP = 5.f;
		_bool							dashReStart = true;

	private:
		_bool							skillMid = false;

	private:
		_bool							startAccFontSize = false;
		const _float					skillMidCoolTime = 3.f;
		_float							accSkillMid = 0.f;
	
	private:
		_bool							getDamageCoolDone = true;

	private:
		_bool							fireSoundRepeatActive = false;

	private:
		virtual HRESULT					ReadyComponents() override;
		virtual HRESULT					ReadyPartObjects() override;

	public:
		static shared_ptr<Player>		Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		virtual shared_ptr<GameObject>	Clone(void* pArg) override;
		~Player() override;
	};

}