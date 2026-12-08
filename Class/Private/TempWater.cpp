#include "TempWater.h"
#include "Texture.h"
#include "GameInstance.h"
#include "VIBufferTempWater.h"
#include "Shader.h"
#include "Transform.h"


TempWater::TempWater(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:
	GameObject(pDevice, pContext)
{
}

TempWater::TempWater(const TempWater& Prototype)
	:
	GameObject(Prototype)
{
}

HRESULT TempWater::InitializePrototype()
{
	return S_OK;
}

HRESULT TempWater::Initialize(void* pArg)
{
	if (__super::Initialize(pArg))
		return E_FAIL;

	if (FAILED(CreateComponents()))
		return E_FAIL;


	const LIGHT_DESC* pLightDesc = gameInstance->GetLightDesc(1);

	if (nullptr != pLightDesc)
	{
		lightDir = pLightDesc->vDirection;
		lightDiffuse = pLightDesc->vDiffuse;
		lightAmbient = pLightDesc->vAmbient;
		lightSpecular = pLightDesc->vSpecular;
	}


	return S_OK;
}

void TempWater::PriorityUpdate(_float fTimeDelta)
{
}

void TempWater::Update(_float fTimeDelta)
{
	viBufferCom->UpdateYPos(fTimeDelta, 0.2f);

	transformCom->SetTransformState(Transform::STATE_POS, _vector{ -50.f, 0.f, 0.f, 1.f });
}

void TempWater::LateUpdate(_float fTimeDelta)
{
	gameInstance->AddRenderObject(Renderer::RG_NONBLEND, this);
}

HRESULT TempWater::Render()
{
	if(FAILED(BindShaderResources()))
		return E_FAIL;

	// 0 default, 1 wireframe
	shaderCom->Begin(0);

	viBufferCom->BindBufferDesc();

	viBufferCom->Render();

	return S_OK;
}

HRESULT TempWater::CreateComponents()
{
	// Com_Shader
	{
		if (FAILED(AddComponent(LEVEL_TOOL, TEXT("Prototype_Component_Shader_VtxNorTex_TempWater"), TEXT("Com_Shader"), reinterpret_cast<Component**>(&shaderCom))))
			return E_FAIL;
	}

	// Com_VIBuffer
	{
		if (FAILED(AddComponent(LEVEL_TOOL, TEXT("Prototype_Component_VIBuffer_TempWater"), TEXT("Com_VIBuffer"), reinterpret_cast<Component**>(&viBufferCom))))
			return E_FAIL;
	}

	// Com_Texture
	{
		if (FAILED(AddComponent(LEVEL_TOOL, TEXT("Prototype_Component_Texture_Water"), TEXT("Com_Texture"), reinterpret_cast<Component**>(&textureCom))))
			return E_FAIL;
	}

	return S_OK;
}

static _float fTest = 0.1f;


HRESULT TempWater::BindShaderResources()
{
	if (FAILED(transformCom->BindShaderResource(shaderCom, "g_WorldMatrix")))
		return E_FAIL;

	_float4x4 viewMatrix = gameInstance->GetTransformMatrixFloat4x4(CameraMatrices::DTS::D3DTS_VIEW);
	_float4x4 projMatrix = gameInstance->GetTransformMatrixFloat4x4(CameraMatrices::DTS::D3DTS_PROJ);

	if (FAILED(shaderCom->BindMatrix("g_ViewMatrix", &viewMatrix)))
		return E_FAIL;
	if (FAILED(shaderCom->BindMatrix("g_ProjMatrix", &projMatrix)))
		return E_FAIL;

	// Y값 조절 (임시)
	{
		fTest += 7.f;

		if (FAILED(shaderCom->Bind_Val("g_DT", 0.002f)))
			return E_FAIL;

		if (FAILED(shaderCom->Bind_Val("g_SP", fTest)))
			return E_FAIL;
	}
	

	// 빛 방향, Diffuse, Ambient, Specular 설정, 카메라 위치 설정
	{
		if (FAILED(shaderCom->BindRawValue("g_vLightDir", &lightDir, sizeof(_float4))))
			return E_FAIL;

		if (FAILED(shaderCom->BindRawValue("g_vLightDiffuse", &lightDiffuse, sizeof(_float4))))
			return E_FAIL;

		if (FAILED(shaderCom->BindRawValue("g_vLightAmbient", &lightAmbient, sizeof(_float4))))
			return E_FAIL;

		if (FAILED(shaderCom->BindRawValue("g_vLightSpecular", &lightSpecular, sizeof(_float4))))
			return E_FAIL;

		if (FAILED(shaderCom->BindRawValue("g_P", &p, sizeof(_float))))
			return E_FAIL;

		if (FAILED(shaderCom->BindRawValue("g_vCamPosition", gameInstance->GetCameraPosition(), sizeof(_float4))))
			return E_FAIL;
	}


	if (FAILED(textureCom->BindShaderResource(shaderCom, "g_DiffuseTexture", 0)))
		return E_FAIL;

	return S_OK;
}

void TempWater::Reset_Vtx_Cnt(_int iCntX, _int iCntZ)
{
	viBufferCom->ResetVtxCnt(iCntX, iCntZ);
}

shared_ptr<TempWater> TempWater::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	auto pInst = make_shared<TempWater>(pDevice, pContext);

	if (FAILED(pInst->InitializePrototype()))
	{
		SHOW_ERROR_MESSAGE("Failed to Created : CTempWater");
		return nullptr;
	}

	return pInst;
}

shared_ptr<GameObject> TempWater::Clone(void* pArg)
{
	auto pInst = make_shared<TempWater>(*this);

	if (FAILED(pInst->Initialize(pArg)))
	{
		SHOW_ERROR_MESSAGE("Failed to Cloned : CTempWater");
		return nullptr;
	}

	return pInst;
}

TempWater::~TempWater()
{

	shaderCom = nullptr;
	viBufferCom = nullptr;
	textureCom = nullptr;
}
