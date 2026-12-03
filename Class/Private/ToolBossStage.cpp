#include "ToolBossStage.h"
#include "GameInstance.h"
#include "Shader.h"
#include "Transform.h"
#include "Model.h"

ToolBossStage::ToolBossStage(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    GameObject(pDevice, pContext)
{
}

ToolBossStage::ToolBossStage(const ToolBossStage& Prototype)
    :
    GameObject(Prototype)
{
}

HRESULT ToolBossStage::InitializePrototype()
{
    return S_OK;
}

HRESULT ToolBossStage::Initialize(void* pArg)
{
    if (__super::Initialize(pArg))
        return E_FAIL;

    if (FAILED(Ready_Components()))
        return E_FAIL;


    return S_OK;
}

void ToolBossStage::PriorityUpdate(_float fTimeDelta)
{
}

void ToolBossStage::Update(_float fTimeDelta)
{
}

void ToolBossStage::LateUpdate(_float fTimeDelta)
{
    gameInstance->AddRenderObject(Renderer::RG_NONBLEND, this);
}

HRESULT ToolBossStage::Render()
{
    if (FAILED(Bind_ShaderResources()))
        return E_FAIL;

    _uint		iNumMeshes = modelCom->GetNumMeshes();

    for (_uint i = 0; i < iNumMeshes; ++i)
    {
        // i 번째에 해당하는 텍스쳐를 Bind 해준다.
        if (FAILED(modelCom->BindMaterial(shaderCom, "g_DiffuseTexture", i, aiTextureType_DIFFUSE, 0)))
            return E_FAIL;

        // 0 default, 1 wireframe
        shaderCom->Begin(0);

        modelCom->Render(i);
    }

    return S_OK;
}

HRESULT ToolBossStage::Ready_Components()
{
    // Com_Shader
    {
        if (FAILED(AddComponent(LEVEL_TOOL, TEXT("Prototype_Component_00_Shader_VtxMesh"), TEXT("Com_Shader"), reinterpret_cast<Component**>(&shaderCom))))
            return E_FAIL;
    }

    // Com_Model
    {
        if (FAILED(AddComponent(LEVEL_TOOL, TEXT("Prototype_Component_Boss_Stage"), TEXT("Com_Model"), reinterpret_cast<Component**>(&modelCom))))
            return E_FAIL;
    }


    return S_OK;
}

HRESULT ToolBossStage::Bind_ShaderResources()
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

ToolBossStage* ToolBossStage::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
    ToolBossStage* pInst = new ToolBossStage(pDevice, pContext);

    if (FAILED(pInst->InitializePrototype()))
    {
        SHOW_ERROR_MESSAGE("Failed to Created : CTool_Boss_Stage");
        SafeRelease(pInst);
    }

    return pInst;
}

GameObject* ToolBossStage::Clone(void* pArg)
{
    ToolBossStage* pInst = new ToolBossStage(*this);

    if (FAILED(pInst->Initialize(pArg)))
    {
        SHOW_ERROR_MESSAGE("Failed to Cloned : CTool_Boss_Stage");
        SafeRelease(pInst);
    }

    return pInst;
}

void ToolBossStage::Free()
{
    __super::Free();

    SafeRelease(shaderCom);
    SafeRelease(modelCom);
}
