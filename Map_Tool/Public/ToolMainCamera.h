#pragma once
#include "Camera.h"

class ToolMainCamera : public Camera
{
public:
	typedef struct tool_main_camera_desc : public Camera::CAMERA_DESC
	{
		_float	fMouseSensor = {};
	} TOOL_MAIN_CAM_DESC;

public:
	ToolMainCamera(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	ToolMainCamera(const ToolMainCamera& Prototype);

public:
	virtual HRESULT						InitializePrototype() override;
	virtual HRESULT						Initialize(void* pArg) override;
	virtual void						PriorityUpdate(_float fTimeDelta) override;
	virtual void						Update(_float fTimeDelta) override;
	virtual void						LateUpdate(_float fTimeDelta) override;
	virtual HRESULT						Render() override;

public:
	_vector								Get_Pos() { return transformCom->GetTransformState(Transform::STATE_POS); }

private:
	_float								mouseSensor = { 1.f };

	_bool								blockCamMove = false;

public:
	static shared_ptr<ToolMainCamera>	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual shared_ptr<GameObject>		Clone(void* pArg) override;
	~ToolMainCamera() override;
};

