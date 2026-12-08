#include "pch.h"
#include "Shader.h"
#include "Texture.h"
#include "Terrain.h"
#include "GameInstance.h"
#include "Navigation.h"

Terrain::Terrain(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:
	GameObject{ pDevice, pContext }
{
}

Terrain::Terrain(const Terrain& Prototype)
	:
	GameObject(Prototype)
{
}

HRESULT Terrain::InitializePrototype()
{
	return S_OK;
}

HRESULT Terrain::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(nullptr)))
		return E_FAIL;

	if (FAILED(CreateComponents()))
		return E_FAIL;

	return S_OK;
}

void Terrain::PriorityUpdate(_float fTimeDelta)
{
	navigationCom->Update(transformCom->GetWorldMatrix());
	navigationComS2->Update(transformCom->GetWorldMatrix());
	navigationComS3->Update(transformCom->GetWorldMatrix());
}

void Terrain::Update(_float fTimeDelta)
{

}

void Terrain::LateUpdate(_float fTimeDelta)
{
	gameInstance->AddRenderObject(Renderer::RG_NONBLEND, this);

#ifdef _DEBUG
	// m_pGameInst->AddDebugComponent(m_pNavigationCom);
	// m_pGameInst->AddDebugComponent(m_pNavigationComS2);
	// m_pGameInst->AddDebugComponent(m_pNavigationComS3);
#endif
}

HRESULT Terrain::Render()
{

#ifdef _DEBUG
	// m_pNavigationCom->Render();
	// m_pNavigationComS2->Render();
	// m_pNavigationComS3->Render();
#endif


	//if (FAILED(Bind_ShaderResources()))
	//	return E_FAIL;

	//m_pShaderCom->ApplyPass(TerrainBrushPass::Textured);

	//m_pVIBufferCom->BindBufferDesc();

	//m_pVIBufferCom->Render();



	return S_OK;
}

HRESULT Terrain::CreateComponents()
{
	/* Com_Shader */
	if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Shader_VtxNorTex_Terrain_Brush"), TEXT("Com_Shader"), reinterpret_cast<Component**>(&shaderCom))))
		return E_FAIL;

	/* Com_VIBuffer */
	if (FAILED(AddComponent(LEVEL_GAMEPLAY, TEXT("Prototype_Component_VIBuffer_Terrain"),
		TEXT("Com_VIBuffer"), reinterpret_cast<Component**>(&viBufferCom))))
		return E_FAIL;

	/* Com_Texture */
	if (FAILED(AddComponent(LEVEL_GAMEPLAY, TEXT("Prototype_Component_Texture_Terrain"),
		TEXT("Com_Texture"), reinterpret_cast<Component**>(&textureCom))))
		return E_FAIL;

	// Com_Texture_Mask
	if (FAILED(AddComponent(LEVEL_GAMEPLAY, TEXT("Prototype_Component_Texture_Terrain_Mask"), TEXT("Com_Texture_Mask"), reinterpret_cast<Component**>(&textureCom[TYPE_MASK])))) 
		return E_FAIL;

	// Com_Texture_Brush
	if (FAILED(AddComponent(LEVEL_GAMEPLAY, TEXT("Prototype_Component_Texture_Terrain_Brush"), TEXT("Com_Texture_Brush"), reinterpret_cast<Component**>(&textureCom[TYPE_BRUSH])))) 
		return E_FAIL;

	/* Com_Navigation */
	if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Navigation"),
		TEXT("Com_Navigation"), reinterpret_cast<Component**>(&navigationCom))))
		return E_FAIL;

	if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Navigation_S2"),
		TEXT("Com_Navigation_S2"), reinterpret_cast<Component**>(&navigationComS2))))
		return E_FAIL;

	if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Navigation_S3"),
		TEXT("Com_Navigation_S3"), reinterpret_cast<Component**>(&navigationComS3))))
		return E_FAIL;

	return S_OK;
}

HRESULT Terrain::BindShaderResources()
{
	if (FAILED(transformCom->BindShaderResource(shaderCom, "g_WorldMatrix")))
		return E_FAIL;

	_float4x4 viewMatrix = gameInstance->GetTransformMatrixFloat4x4(CameraMatrices::DTS::D3DTS_VIEW);
	_float4x4 projMatrix = gameInstance->GetTransformMatrixFloat4x4(CameraMatrices::DTS::D3DTS_PROJ);

	if (FAILED(shaderCom->BindMatrix("g_ViewMatrix", &viewMatrix)))
		return E_FAIL;
	if (FAILED(shaderCom->BindMatrix("g_ProjMatrix", &projMatrix)))
		return E_FAIL;

	if (FAILED(shaderCom->BindRawValue("g_vCamPosition", gameInstance->GetCameraPosition(), sizeof(_float4)))) return E_FAIL;

	if (FAILED(textureCom[TYPE_DIFFUSE]->BindShaderResources(shaderCom, "g_DiffuseTexture")))
		return E_FAIL;

	if (FAILED(textureCom[TYPE_MASK]->BindShaderResource(shaderCom, "g_MaskTexture")))
		return E_FAIL;

	if (FAILED(textureCom[TYPE_BRUSH]->BindShaderResource(shaderCom, "g_BrushTexture")))
		return E_FAIL;

	return S_OK;
}

shared_ptr<Terrain> Terrain::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	auto pInstance = make_shared<Terrain>(pDevice, pContext);

	if (FAILED(pInstance->InitializePrototype()))
	{
		SHOW_ERROR_MESSAGE("Failed to Created : CTerrain");
		return nullptr;
	}

	return pInstance;
}

shared_ptr<GameObject> Terrain::Clone(void* pArg)
{
	auto pInstance = make_shared<Terrain>(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		SHOW_ERROR_MESSAGE("Failed to Cloned : CTerrain");
		return nullptr;
	}

	return pInstance;
}

Terrain::~Terrain()
{

	shaderCom = nullptr;

	for (auto& pTextureCom : textureCom)
		if (nullptr != pTextureCom)
			pTextureCom = nullptr;

	viBufferCom = nullptr;
}
