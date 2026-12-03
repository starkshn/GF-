#include "Monster02.h"
#include "Monster02.h"
#include "Monster02.h"
#include "Monster02.h"
#include "Monster02.h"
#include "GameInstance.h"
#include "Shader.h"
#include "Transform.h"
#include "Model.h"
#include "ColBoundingBox.h"

Monster02::Monster02(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    GameObject(pDevice, pContext)
{
}

Monster02::Monster02(const Monster02& Prototype)
    :
    GameObject(Prototype)
{
}

HRESULT Monster02::InitializePrototype()
{
    return S_OK;
}

HRESULT Monster02::Initialize(void* pArg)
{
    if (__super::Initialize(pArg))
        return E_FAIL;

    if (FAILED(Ready_Components()))
        return E_FAIL;

    transformCom->SetSpeed(1.f);

    for (_int i = 0; i < modelCom->GetNumAnimations(); ++i)
        modelCom->SetupAnimation(i, Animation::PLAY_TYPE::LOOP);

	modelCom->SetCurrentAnimationIndex(0);

    return S_OK;
}

void Monster02::PriorityUpdate(_float fTimeDelta)
{
}

void Monster02::Update(_float fTimeDelta)
{
    modelCom->UpdateAnimation(fTimeDelta);
    boundingBox->Update_Bouding_Box(transformCom);
}

void Monster02::LateUpdate(_float fTimeDelta)
{
    gameInstance->AddRenderObject(Renderer::RG_NONBLEND, this);
}

HRESULT Monster02::Render()
{
	if (FAILED(Bind_ShaderResources()))
		return E_FAIL;

	// 현재 모델이 사용하고 있는 전체 메쉬수를 가지고 온다.
	_uint		iNumMeshes = modelCom->GetNumMeshes();

	for (_uint i = 0; i < iNumMeshes; ++i)
	{
		// i 번째에 해당하는 텍스쳐를 Bind 해준다.
		if (FAILED(modelCom->BindMaterial(shaderCom, "g_DiffuseTexture", i, aiTextureType_DIFFUSE, 0)))
			return E_FAIL;

		if (FAILED(modelCom->BindBoneMatrices(shaderCom, "g_BoneMatrices", i)))
			return E_FAIL;

		// 0 default, 1 wireframe
		shaderCom->Begin(0);

		modelCom->Render(i);
	}

	// 바운딩 박스 렌더
	{
		_float4x4 viewMatrix = gameInstance->GetTransformMatrixFloat4x4(CameraMatrices::DTS::D3DTS_VIEW);
		_float4x4 projMatrix = gameInstance->GetTransformMatrixFloat4x4(CameraMatrices::DTS::D3DTS_PROJ);

		if (FAILED(boundingBox->Render_Bounding_Box(transformCom, XMLoadFloat4x4(&viewMatrix), XMLoadFloat4x4(&projMatrix))))
			return E_FAIL;
	}

	return S_OK;
}

HRESULT Monster02::Ready_Components()
{
	// Com_Shader
	{
		if (FAILED(AddComponent(LEVEL_TOOL, TEXT("Prototype_Component_Shader_VtxAnimMesh"), TEXT("Com_Shader"), reinterpret_cast<Component**>(&shaderCom))))
			return E_FAIL;
	}

	// Com_Model
	{
		if (FAILED(AddComponent(LEVEL_TOOL, TEXT("Prototype_Component_Model_Monster02"), TEXT("Com_Model"), reinterpret_cast<Component**>(&modelCom))))
			return E_FAIL;
	}

	// Com_BoudingBox
	{
		if (FAILED(AddComponent(LEVEL_TOOL, TEXT("Prototype_Component_BoundingBox"), TEXT("Com_BoundingBox"), reinterpret_cast<Component**>(&boundingBox))))
			return E_FAIL;
	}

	return S_OK;
}

HRESULT Monster02::Bind_ShaderResources()
{
	if (FAILED(transformCom->BindShaderResource(shaderCom, "g_WorldMatrix")))
		return E_FAIL;

	_float4x4 viewMatrix = gameInstance->GetTransformMatrixFloat4x4(CameraMatrices::DTS::D3DTS_VIEW);
	_float4x4 projMatrix = gameInstance->GetTransformMatrixFloat4x4(CameraMatrices::DTS::D3DTS_PROJ);

	if (FAILED(shaderCom->BindMatrix("g_ViewMatrix", &viewMatrix)))
		return E_FAIL;
	if (FAILED(shaderCom->BindMatrix("g_ProjMatrix", &projMatrix)))
		return E_FAIL;

	const LIGHT_DESC* pLightDesc = gameInstance->GetLightDesc(0);

	if (FAILED(shaderCom->BindRawValue("g_vLightDir", &pLightDesc->vDirection, sizeof(_float4))))
		return E_FAIL;
	if (FAILED(shaderCom->BindRawValue("g_vLightDiffuse", &pLightDesc->vDiffuse, sizeof(_float4))))
		return E_FAIL;
	if (FAILED(shaderCom->BindRawValue("g_vLightAmbient", &pLightDesc->vAmbient, sizeof(_float4))))
		return E_FAIL;
	if (FAILED(shaderCom->BindRawValue("g_vLightSpecular", &pLightDesc->vSpecular, sizeof(_float4))))
		return E_FAIL;

	if (FAILED(shaderCom->BindRawValue("g_vCamPosition", gameInstance->GetCameraPosition(), sizeof(_float4))))
		return E_FAIL;

	return S_OK;
}

Monster02* Monster02::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	Monster02* pInst = new Monster02(pDevice, pContext);

	if (FAILED(pInst->InitializePrototype()))
	{
		SHOW_ERROR_MESSAGE("Failed to Created : CMonster02");
		SafeRelease(pInst);
	}

	return pInst;
}

GameObject* Monster02::Clone(void* pArg)
{
	Monster02* pInst = new Monster02(*this);

	if (FAILED(pInst->Initialize(pArg)))
	{
		SHOW_ERROR_MESSAGE("Failed to Cloned : CMonster02");
		SafeRelease(pInst);
	}

	return pInst;
}

void Monster02::Free()
{
	__super::Free();

	SafeRelease(shaderCom);
	SafeRelease(modelCom);
	SafeRelease(boundingBox);
}
