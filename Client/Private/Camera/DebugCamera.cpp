#include "pch.h"
#include "GameControls.h"
#include "DebugCamera.h"
#include "GameInstance.h"
#include "Player.h"

DebugCamera::DebugCamera(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:
	Camera(pDevice, pContext)
{
}

DebugCamera::DebugCamera(const DebugCamera& Prototype)
	:
	Camera(Prototype)
{
}

HRESULT DebugCamera::InitializePrototype()
{
	return S_OK;
}

HRESULT DebugCamera::Initialize(void* pArg)
{
	CAMERA_FREE_DESC* pDesc = static_cast<CAMERA_FREE_DESC*>(pArg);
	mouseSensor = pDesc->fMouseSensor;

	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	return S_OK;
}

void DebugCamera::PriorityUpdate(_float fTimeDelta)
{
	UpdateDebugModeCamera(fTimeDelta);
}

void DebugCamera::Update(_float fTimeDelta)
{

}

void DebugCamera::LateUpdate(_float fTimeDelta)
{

}

HRESULT DebugCamera::Render()
{
	return S_OK;
}

void DebugCamera::UpdateImGameModeCamera(_float fTimeDelta)
{
	//m_pTransformCom->SetTransformState(CTransform::STATE_RIGHT, m_pPlayerTransform->GetTransformState(CTransform::STATE::STATE_RIGHT));
	//m_pTransformCom->SetTransformState(CTransform::STATE_UP, m_pPlayerTransform->GetTransformState(CTransform::STATE::STATE_UP));
	//m_pTransformCom->SetTransformState(CTransform::STATE_LOOK, m_pPlayerTransform->GetTransformState(CTransform::STATE::STATE_LOOK));
	//m_pTransformCom->SetTransformState(CTransform::STATE_POS, m_pPlayerTransform->GetTransformState(CTransform::STATE::STATE_POS));
	__super::Compute_PipeLine_Matrices();
}

void DebugCamera::UpdateDebugModeCamera(_float fTimeDelta)
{
	if (!gameInputEnabled)
		return;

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

		transformCom->Turn(XMVectorSet(0.f, 1.f, 0.f, 0.f), MouseMove * mouseSensor * mouseSensitivity / 60.f);
	}

	if (MouseMove = gameInstance->GetMouseMove(MOUSE_MOVE::Y))
	{
		if (blockCamMove) return;

		transformCom->Turn(transformCom->GetTransformState(Transform::STATE_RIGHT), MouseMove * mouseSensor * mouseSensitivity / 60.f);
	}

	__super::Compute_PipeLine_Matrices();
}

shared_ptr<DebugCamera> DebugCamera::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	auto pInstance = make_shared<DebugCamera>(pDevice, pContext);

	if (FAILED(pInstance->InitializePrototype()))
	{
		SHOW_ERROR_MESSAGE("Failed to Created : CDebugCamera");
		return nullptr;
	}

	return pInstance;
}

shared_ptr<GameObject> DebugCamera::Clone(void* pArg)
{
	auto pInstance = make_shared<DebugCamera>(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		SHOW_ERROR_MESSAGE("Failed to Cloned : CDebugCamera");
		return nullptr;
	}

	return pInstance;
}

DebugCamera::~DebugCamera() = default;
