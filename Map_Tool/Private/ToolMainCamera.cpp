#include "ToolMainCamera.h"
#include "GameInstance.h"
#include "InputDevice.h"

ToolMainCamera::ToolMainCamera(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:
	Camera(pDevice, pContext)
{
}

ToolMainCamera::ToolMainCamera(const ToolMainCamera& Prototype)
	:
	Camera(Prototype)
{
}

HRESULT ToolMainCamera::InitializePrototype()
{
	return S_OK;
}

HRESULT ToolMainCamera::Initialize(void* pArg)
{
	TOOL_MAIN_CAM_DESC* pDesc = static_cast<TOOL_MAIN_CAM_DESC*>(pArg);

	mouseSensor = pDesc->fMouseSensor;

	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	return S_OK;
}

void ToolMainCamera::PriorityUpdate(_float fTimeDelta)
{
	if (gameInstance->KeyDown(KEY::TAB))
	{
		blockCamMove == false ? blockCamMove = true : blockCamMove = false;
	}

	if (gameInstance->KeyPressing(KEY::W))
	{
		if (blockCamMove) return;

		transformCom->GoFoward(fTimeDelta);
	}

	if (gameInstance->KeyPressing(KEY::S))
	{
		if (blockCamMove) return;

		transformCom->GoBackward(fTimeDelta);
	}

	if (gameInstance->KeyPressing(KEY::A))
	{
		if (blockCamMove) return;

		transformCom->GoLeft(fTimeDelta);
	}

	if (gameInstance->KeyPressing(KEY::D))
	{
		if (blockCamMove) return;

		transformCom->GoRight(fTimeDelta);
	}

	if (gameInstance->KeyPressing(KEY::E))
	{
		if (blockCamMove) return;

		transformCom->GoUp(fTimeDelta);
	}

	if (gameInstance->KeyPressing(KEY::Q))
	{
		if (blockCamMove) return;

		transformCom->GoDown(fTimeDelta);
	}

	_long MouseMove = {};

	if (MouseMove = gameInstance->GetMouseMove(MOUSE_MOVE::X))
	{
		if (blockCamMove) return;

		transformCom->Turn(XMVectorSet(0.f, 1.f, 0.f, 0.f), MouseMove * fTimeDelta * mouseSensor);
	}

	if (MouseMove = gameInstance->GetMouseMove(MOUSE_MOVE::Y))
	{
		if (blockCamMove) return;

		transformCom->Turn(transformCom->GetTransformState(Transform::STATE_RIGHT), MouseMove * fTimeDelta * mouseSensor);
	}

	// 파이프 라인에 뷰, 투영 행렬 계산하도록 넘긴다.
	__super::Compute_PipeLine_Matrices();
}

void ToolMainCamera::Update(_float fTimeDelta)
{
}

void ToolMainCamera::LateUpdate(_float fTimeDelta)
{
}

HRESULT ToolMainCamera::Render()
{
	return S_OK;
}

ToolMainCamera* ToolMainCamera::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	ToolMainCamera* pInstance = new ToolMainCamera(pDevice, pContext);

	if (FAILED(pInstance->InitializePrototype()))
	{
		SHOW_ERROR_MESSAGE("Failed to Created : CTool_Main_Camera");
		SafeRelease(pInstance);
	}

	return pInstance;
}

GameObject* ToolMainCamera::Clone(void* pArg)
{
	ToolMainCamera* pInstance = new ToolMainCamera(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		SHOW_ERROR_MESSAGE("Failed to Cloned : CTool_Main_Camera");
		SafeRelease(pInstance);
	}

	return pInstance;
}

void ToolMainCamera::Free()
{
	__super::Free();
}
