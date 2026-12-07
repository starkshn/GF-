#pragma once
#include "ClientDefines.h"
#include "Camera.h"

namespace Client
{

	class Player;

	class DebugCamera final : public Camera
	{
	public:
		typedef struct camera_free_desc : public Camera::CAMERA_DESC
		{
			_float	fMouseSensor = {};
		} CAMERA_FREE_DESC;

	public:
		DebugCamera(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		DebugCamera(const DebugCamera& Prototype);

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

	private:
		_float							mouseSensor = {1.f};
		_bool							blockCamMove = false;
		_bool							attachToPlayer = true;

	public:
		static shared_ptr<DebugCamera>	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		virtual shared_ptr<GameObject>	Clone(void* pArg) override;
		~DebugCamera() override;
	};

}