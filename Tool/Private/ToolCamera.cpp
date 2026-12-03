#include "ToolCamera.h"
#include "ToolDefines.h"
#include "GameInstance.h"
#include "Shader.h"
#include "Transform.h"

ToolCamera::ToolCamera(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:
	GameObject(pDevice, pContext)
{
}

ToolCamera::ToolCamera(const ToolCamera& Prototype)
	:
	GameObject(Prototype)
{
}

HRESULT ToolCamera::InitializePrototype()
{
	return S_OK;
}

HRESULT ToolCamera::Initialize(void* pArg)
{
	if (__super::Initialize(pArg))
		return E_FAIL;

	if (Ready_Components())
		return E_FAIL;

	transformCom->SetSpeed(20.f);
	transformCom->SetRotationSpeed(3.f);

	return S_OK;
}

void ToolCamera::PriorityUpdate(_float fTimeDelta)
{

}

void ToolCamera::Update(_float fTimeDelta)
{
	if (GetKeyState('W') & 0x8000)
	{
		transformCom->GoFoward(fTimeDelta);
	}

	if (GetKeyState('S') & 0x8000)
	{
		transformCom->GoBackward(fTimeDelta);
	}

	if (GetKeyState('A') & 0x8000)
	{
		transformCom->GoLeft(fTimeDelta);
	}

	if (GetKeyState('D') & 0x8000)
	{
		transformCom->GoRight(fTimeDelta);
	}

	if (GetKeyState('E') & 0x8000)
	{
		transformCom->GoUp(fTimeDelta);
	}

	if (GetKeyState('Q') & 0x8000)
	{
		transformCom->GoDown(fTimeDelta);
	}

	if (GetKeyState(VK_LEFT) & 0x8000)
	{
		_vector vUP = transformCom->GetTransformState(Transform::STATE_UP);
		transformCom->Turn(_fvector(vUP), -fTimeDelta);
	}

	if (GetKeyState(VK_RIGHT) & 0x8000)
	{
		_vector vUP = transformCom->GetTransformState(Transform::STATE_UP);
		transformCom->Turn(_fvector(vUP), fTimeDelta);
	}

	if (GetKeyState(VK_UP) & 0x8000)
	{
		_vector vRight = transformCom->GetTransformState(Transform::STATE_RIGHT);
		transformCom->Turn(_fvector(vRight), -fTimeDelta);
	}

	if (GetKeyState(VK_DOWN) & 0x8000)
	{
		_vector vRight = transformCom->GetTransformState(Transform::STATE_RIGHT);
		transformCom->Turn(_fvector(vRight), fTimeDelta);
	}

	_float4x4 matWorldView = transformCom->GetWorldMatrixToolCam();
	_matrix matWorld;
	matWorld = XMLoadFloat4x4(&matWorldView);

	_matrix matInv = XMMatrixInverse(nullptr, matWorld);
	XMStoreFloat4x4(&viewMatrix, matInv);

	XMStoreFloat4x4(&projMatrix, XMMatrixPerspectiveFovLH(90.f, static_cast<_float>(g_iWinSizeX / g_iWinSizeY), 1.f, 1000.f));
}

void ToolCamera::LateUpdate(_float fTimeDelta)
{
	gameInstance->AddRenderObject(Renderer::RG_PRIORITY, this);
}

HRESULT ToolCamera::Render()
{
	if (Bind_ShaderResources())
		return E_FAIL;
	
	return S_OK;
}

HRESULT ToolCamera::Ready_Components()
{
	if (FAILED(AddComponent(LEVEL_TOOL, TEXT("Prototype_Component_Shader_VtxNorTex"), TEXT("Com_Shader"), reinterpret_cast<Component**>(&shaderCom))))
		return E_FAIL;

	if (FAILED(AddComponent(LEVEL_TOOL, TEXT("Prototype_Component_Shader_VtxNorTex_TempWater"), TEXT("Com_Shader_TempWater"), reinterpret_cast<Component**>(&shaderTempWaterCom))))
		return E_FAIL;

	return S_OK;
}

HRESULT ToolCamera::Bind_ShaderResources()
{
	if (FAILED(shaderCom->BindMatrix("g_ViewMatrix", &viewMatrix)))
		return E_FAIL;

	if (FAILED(shaderCom->BindMatrix("g_ProjMatrix", &projMatrix)))
		return E_FAIL;

	if (FAILED(shaderTempWaterCom->BindMatrix("g_ViewMatrix", &viewMatrix)))
		return E_FAIL;

	if (FAILED(shaderTempWaterCom->BindMatrix("g_ProjMatrix", &projMatrix)))
		return E_FAIL;

	return S_OK;
}

ToolCamera* ToolCamera::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	ToolCamera* pInst = new ToolCamera(pDevice, pContext);

	if (FAILED(pInst->InitializePrototype()))
	{
		SHOW_ERROR_MESSAGE("Failed to Created : CTool_Camera");
		Safe_Release(pInst);
	}

	return pInst;
}

GameObject* ToolCamera::Clone(void* pArg)
{
	ToolCamera* pInst = new ToolCamera(*this);

	if (FAILED(pInst->Initialize(pArg)))
	{
		SHOW_ERROR_MESSAGE("Failed to Cloned : CTool_Camera");
		Safe_Release(pInst);
	}

	return pInst;
}

void ToolCamera::Free()
{
	__super::Free();

	Safe_Release(shaderCom);
}
