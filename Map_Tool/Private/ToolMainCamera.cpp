#include "ToolMainCamera.h"
#include "GameInstance.h"
#include "InputDevice.h"
#include "imgui.h"
#include <algorithm>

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
	const auto& io = ImGui::GetIO();
	if (!io.WantTextInput && gameInstance->KeyDown(KEY::TAB))
		blockCamMove = !blockCamMove;

	if (!blockCamMove && !io.WantTextInput && !ImGui::IsAnyItemActive())
	{
		if (gameInstance->KeyPressing(KEY::W)) transformCom->GoFoward(fTimeDelta);
		if (gameInstance->KeyPressing(KEY::S)) transformCom->GoBackward(fTimeDelta);
		if (gameInstance->KeyPressing(KEY::A)) transformCom->GoLeft(fTimeDelta);
		if (gameInstance->KeyPressing(KEY::D)) transformCom->GoRight(fTimeDelta);

		const int vertical = int(gameInstance->KeyPressing(KEY::E)) - int(gameInstance->KeyPressing(KEY::Q));
		if (vertical)
		{
			const auto pos = transformCom->GetTransformState(Transform::STATE_POS);
			const float dy = vertical * transformCom->GetSpeed() * fTimeDelta;
			transformCom->SetTransformState(Transform::STATE_POS, pos + XMVectorSet(0.f, dy, 0.f, 0.f));
		}
	}

	if (!blockCamMove && !io.WantCaptureMouse)
	{
		if (!io.MouseDownOwned[ImGuiMouseButton_Right] && ImGui::IsMouseDragging(ImGuiMouseButton_Right))
		{
			transformCom->Turn(XMVectorSet(0.f, 1.f, 0.f, 0.f), io.MouseDelta.x * mouseSensor);
			const auto look = transformCom->GetTransformState(Transform::STATE_LOOK);
			const float pitch = asinf(XMVectorGetY(XMVector3Normalize(look)));
			const float limit = XMConvertToRadians(89.f);
			const float target = std::clamp(pitch - io.MouseDelta.y * mouseSensor * XM_PI, -limit, limit);
			transformCom->Turn(transformCom->GetTransformState(Transform::STATE_RIGHT), (pitch - target) / XM_PI);
		}

		fovy = std::clamp(fovy - XMConvertToRadians(io.MouseWheel * 3.f), XMConvertToRadians(15.f), XMConvertToRadians(90.f));
	}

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

shared_ptr<ToolMainCamera> ToolMainCamera::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	auto pInstance = make_shared<ToolMainCamera>(pDevice, pContext);

	if (FAILED(pInstance->InitializePrototype()))
	{
		SHOW_ERROR_MESSAGE("Failed to Created : CTool_Main_Camera");
		return nullptr;
	}

	return pInstance;
}

shared_ptr<GameObject> ToolMainCamera::Clone(void* pArg)
{
	auto pInstance = make_shared<ToolMainCamera>(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		SHOW_ERROR_MESSAGE("Failed to Cloned : CTool_Main_Camera");
		return nullptr;
	}

	return pInstance;
}

ToolMainCamera::~ToolMainCamera() = default;
