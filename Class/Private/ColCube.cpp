
#include "ColCube.h"
#include "GameInstance.h"
#include "ColBoundingBox.h"
#include "Transform.h"
#include "LevelTool.h"

ColCube::ColCube(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:
	GameObject(pDevice, pContext)
{
}

ColCube::ColCube(const ColCube& Prototype)
	:
	GameObject(Prototype)
{
}

HRESULT ColCube::InitializePrototype()
{
	return S_OK;
}

HRESULT ColCube::Initialize(void* pArg)
{
	if (__super::Initialize(pArg))
		return E_FAIL;

	if (FAILED(Ready_Components()))
		return E_FAIL;

	return S_OK;

}

void ColCube::PriorityUpdate(_float fTimeDelta)
{
}

void ColCube::Update(_float fTimeDelta)
{
	boundingBox->Update_Bouding_Box(transformCom);
}

void ColCube::LateUpdate(_float fTimeDelta)
{
	gameInstance->AddRenderObject(Renderer::RG_NONBLEND, this);
}

HRESULT ColCube::Render()
{
	_float4x4 viewMatrix = gameInstance->GetTransformMatrixFloat4x4(CameraMatrices::DTS::D3DTS_VIEW);
	_float4x4 projMatrix = gameInstance->GetTransformMatrixFloat4x4(CameraMatrices::DTS::D3DTS_PROJ);

	if (FAILED(boundingBox->Render_Bounding_Box(transformCom, XMLoadFloat4x4(&viewMatrix), XMLoadFloat4x4(&projMatrix))))
		return E_FAIL;

	return S_OK;
}

HRESULT ColCube::Ready_Components()
{
	// Com_BoudingBox
	{
		if (FAILED(AddComponent(LEVEL_TOOL, TEXT("Prototype_Component_BoundingBox"), TEXT("Com_BoundingBox"), reinterpret_cast<Component**>(&boundingBox))))
			return E_FAIL;
	}

	return S_OK;
}



shared_ptr<ColCube> ColCube::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	auto pInst = make_shared<ColCube>(pDevice, pContext);

	if (FAILED(pInst->InitializePrototype()))
	{
		SHOW_ERROR_MESSAGE("Failed to Created : CColCube");
		return nullptr;
	}

	return pInst;
}

shared_ptr<GameObject> ColCube::Clone(void* pArg)
{
	auto pInst = make_shared<ColCube>(*this);

	if (FAILED(pInst->Initialize(pArg)))
	{
		SHOW_ERROR_MESSAGE("Failed to Cloned : CColCube");
		return nullptr;
	}

	return pInst;
}

ColCube::~ColCube()
{

	boundingBox = nullptr;
}
