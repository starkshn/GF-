#pragma once
#include "Camera.h"

class ToolMainCamera : public Camera
{
public:
	typedef struct tool_main_camera_desc : public Camera::CAMERA_DESC
	{
		_float fMouseSensor = {};
	} TOOL_MAIN_CAM_DESC;

private:
	ToolMainCamera(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	ToolMainCamera(const ToolMainCamera& Prototype);
	virtual ~ToolMainCamera() = default;

public:
	virtual HRESULT				InitializePrototype() override;
	virtual HRESULT				Initialize(void* pArg) override;
	virtual void				PriorityUpdate(_float fTimeDelta) override;
	virtual void				Update(_float fTimeDelta) override;
	virtual void				LateUpdate(_float fTimeDelta) override;
	virtual HRESULT				Render() override;

public:
	_vector						Get_Pos() { return transformCom->GetTransformState(Transform::STATE_POS); }

private:
	_float						mouseSensor = { 1.f };

	_bool						blockCamMove = false;

public:
	static ToolMainCamera*	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual GameObject*		Clone(void* pArg) override;
	virtual void				Free() override;
};

