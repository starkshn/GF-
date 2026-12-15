#pragma once
#include "ClientDefines.h"
#include "Camera.h"

namespace Client
{

	class Player;

	class CameraFree final : public Camera
	{
	public:
		typedef struct camera_free_desc : public Camera::CAMERA_DESC
		{
			_float	fMouseSensor = {};
		} CAMERA_FREE_DESC;


		enum CAMERA_EFFECT { EFFECT_DEFAULT,  EFFECT_CINEMATIC, EFFECT_SHAKE, EFFECT_END};





	public:
		CameraFree(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		CameraFree(const CameraFree& Prototype);

	public:
		virtual HRESULT					InitializePrototype() override;
		virtual HRESULT					Initialize(void* pArg) override;
		virtual void					PriorityUpdate(_float fTimeDelta) override;
		virtual void					Update(_float fTimeDelta) override;
		virtual void					LateUpdate(_float fTimeDelta) override;
		virtual HRESULT					Render() override;

	private:
		void							UpdateImGameModeCamera(_float fTimeDelta);
		void							UpdateDebugModeCamera(_float fTimeDelta);
		void							UpdateShake(_float fTimeDelta);


		void							UpdateCinematic(_float fTimeDelta);
	public:
		void							SetAttachToPlayer(_bool bAttach) { attachToPlayer = bAttach; blockCamMove = false; }
#ifdef _DEBUG
		void							LockDetachedCamera(bool locked) { blockCamMove = !attachToPlayer && locked; }
		bool							IsDetached() const { return !attachToPlayer; }
		bool							IsLocked() const { return blockCamMove; }
#endif

		void							SetCameraEffectType(CAMERA_EFFECT eType) { effectType = eType; }

	private:
		_float							mouseSensor = {1.f};
		_bool							blockCamMove = false;
		_bool							attachToPlayer = true;

		CAMERA_EFFECT					effectType = EFFECT_DEFAULT;
	

	private:
		shared_ptr<Player>				player = nullptr;
		Transform*						playerTransform = nullptr;

	public:
		static shared_ptr<CameraFree>	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		virtual shared_ptr<GameObject>	Clone(void* pArg) override;
		~CameraFree() override;
	};

}