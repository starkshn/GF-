#include "pch.h"
#include "GameControls.h"
#include "CameraFree.h"
#include "GameInstance.h"
#include "Player.h"

CameraFree::CameraFree(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:
	Camera(pDevice, pContext)
{
}

CameraFree::CameraFree(const CameraFree& Prototype)
	:
	Camera(Prototype)
{
}

HRESULT CameraFree::InitializePrototype()
{
	return S_OK;
}

HRESULT CameraFree::Initialize(void* pArg)
{
	CAMERA_FREE_DESC* pDesc = static_cast<CAMERA_FREE_DESC*>(pArg);

	mouseSensor = pDesc->fMouseSensor;

	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	auto playerObject = gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, levelIndex, TEXT("A"));
    player = playerObject ? dynamic_pointer_cast<Player>(playerObject->shared_from_this()) : nullptr;
    if (!player) return E_FAIL;
	playerTransform = static_cast<Transform*>(player->GetComponent(TEXT("Com_Transform")));


	// Component lifetime belongs to its GameObject.

	return S_OK;
}

void CameraFree::PriorityUpdate(_float fTimeDelta)
{
	const float nextFov = XMConvertToRadians(static_cast<float>(cameraFovDegrees));
	if (fovy != nextFov)
	{
		fovy = nextFov;
		if (!gameInputEnabled)
			__super::Compute_PipeLine_Matrices();
	}
#ifdef _DEBUG
	if (IsLocked())
	{
		__super::Compute_PipeLine_Matrices();
		return;
	}
	if (chargeTest.active && levelIndex == LEVEL_BOSS)
	{
		const auto& camera = chargeTest.camera;
		const float yaw = XMConvertToRadians(camera.yaw);
		const float pitch = XMConvertToRadians(camera.pitch);
		const _vector eye = XMVectorSet(camera.position[0], camera.position[1], camera.position[2], 1.f);
		const _vector forward = XMVectorSet(sinf(yaw) * cosf(pitch), sinf(pitch), cosf(yaw) * cosf(pitch), 0.f);
		transformCom->SetTransformState(Transform::STATE_POS, eye);
		transformCom->LookAt(eye + forward);
		__super::Compute_PipeLine_Matrices();
		return;
	}
#endif
	switch (effectType)
	{
	case Client::CameraFree::EFFECT_DEFAULT:
	{
		if (attachToPlayer)
			UpdateImGameModeCamera(fTimeDelta);
		else
			UpdateDebugModeCamera(fTimeDelta);
	}
		break;
	case Client::CameraFree::EFFECT_CINEMATIC:
		UpdateCinematic(fTimeDelta);
		break;
	case Client::CameraFree::EFFECT_SHAKE:
		UpdateShake(fTimeDelta);
		break;
	case Client::CameraFree::EFFECT_END:
		break;
	default:
		break;
	}

}

void CameraFree::Update(_float fTimeDelta)
{

}

void CameraFree::LateUpdate(_float fTimeDelta)
{

}

HRESULT CameraFree::Render()
{
	return S_OK;
}

void CameraFree::UpdateImGameModeCamera(_float fTimeDelta)
{
	transformCom->SetTransformState(Transform::STATE_RIGHT, playerTransform->GetTransformState(Transform::STATE::STATE_RIGHT));
	transformCom->SetTransformState(Transform::STATE_UP, playerTransform->GetTransformState(Transform::STATE::STATE_UP));
	transformCom->SetTransformState(Transform::STATE_LOOK, playerTransform->GetTransformState(Transform::STATE::STATE_LOOK));
	transformCom->SetTransformState(Transform::STATE_POS, playerTransform->GetTransformState(Transform::STATE::STATE_POS));
	__super::Compute_PipeLine_Matrices();
}

void CameraFree::UpdateDebugModeCamera(_float fTimeDelta)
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

void CameraFree::UpdateShake(_float fTimeDelta)
{
	static _float fAcc = 0.f;

	fAcc += fTimeDelta;
	if (fAcc > 0.3f)
	{
		fAcc = 0.f;
		effectType = EFFECT_DEFAULT;
	}
	else
	{
		_vector vPos = transformCom->GetTransformState(Transform::STATE_POS);
		_vector vLookDir = XMVector3Normalize(transformCom->GetTransformState(Transform::STATE_LOOK));
		_vector vLookPos = vPos + vLookDir * 1000.f;

		_float fRandX = gameInstance->ComputeRandom(-30.f, 30.f);
		_float fRandY = gameInstance->ComputeRandom(-30.f, 30.f);

		_vector vShakePos = vLookPos + _vector{ fRandX, fRandY, 0.f, 0.f };

		// m_pGameInst->ComputeRandom()
		// _vector vLookAtPos{};
		transformCom->LookAt(vShakePos);
		transformCom->SetTransformState(Transform::STATE_POS, playerTransform->GetTransformState(Transform::STATE::STATE_POS));
		__super::Compute_PipeLine_Matrices();
	}


	// __super::Compute_PipeLine_Matrices();
}

void CameraFree::UpdateCinematic(_float fTimeDelta)
{
	const _float fDistance = 15.f;
	static _float fMaxTime = 13.f;
	static _float fAccTime = 0.f;
	_vector vLookAtPos = { 0.f, 5.f, 50.f, 1.f };

	gameInstance->SetPlayerUIVisible(false);

	auto pObj = gameInstance->FindLastObjectInLayer(LEVEL_BOSS, LEVEL_BOSS, TEXT("Layer_Boss"));
	if (pObj)
	{
		Transform* pTC = static_cast<Transform*>(pObj->GetComponent(TEXT("Com_Transform")));
		if (pTC)
		{
			_vector vTargetPos = pTC->GetTransformState(Transform::STATE_POS);

			_vector vLook = -pTC->GetTransformState(Transform::STATE_RIGHT);
			_matrix RotY = XMMatrixRotationY(XMConvertToRadians(10.f * fAccTime));
			_vector vRotDir = XMVector3Normalize(XMVector3TransformNormal(vLook, RotY));
			_vector vDstPos = vTargetPos += vRotDir * fDistance;
			vDstPos.m128_f32[1] = 2.f;

			transformCom->SetTransformState(Transform::STATE_POS, vDstPos);
			transformCom->LookAt(vLookAtPos);

			__super::Compute_PipeLine_Matrices();
		}
	}

	fAccTime += fTimeDelta * 2.f;
	if (fAccTime >= fMaxTime)
	{
		fAccTime = 0.f;
		effectType = EFFECT_DEFAULT;
		gameInstance->SetPlayerUIVisible(true);
	}
}

shared_ptr<CameraFree> CameraFree::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	auto pInstance = make_shared<CameraFree>(pDevice, pContext);

	if (FAILED(pInstance->InitializePrototype()))
	{
		SHOW_ERROR_MESSAGE("Failed to Created : CCamera_Free");
		return nullptr;
	}

	return pInstance;
}

shared_ptr<GameObject> CameraFree::Clone(void* pArg)
{
	auto pInstance = make_shared<CameraFree>(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		SHOW_ERROR_MESSAGE("Failed to Cloned : CCamera_Free");
		return nullptr;
	}

	return pInstance;
}

CameraFree::~CameraFree()
{

	ResetRef(player);
	playerTransform = nullptr;
}
