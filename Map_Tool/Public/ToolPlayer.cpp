#include "ToolPlayer.h"
#include "GameInstance.h"
#include "Shader.h"
#include "Transform.h"
#include "Collider.h"
#include "ColBoundingBox.h"
#include "Navigation.h"

ToolPlayer::ToolPlayer(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    GameObject(pDevice, pContext)
{
}

ToolPlayer::ToolPlayer(const ToolPlayer& Prototype)
    :
    GameObject(Prototype)
{
}

HRESULT ToolPlayer::InitializePrototype()
{
    return S_OK;
}

HRESULT ToolPlayer::Initialize(void* pArg)
{
    if (__super::Initialize(pArg))
        return E_FAIL;

    if (FAILED(Ready_Components()))
        return E_FAIL;

    transformCom->SetSpeed(1.f);

    return S_OK;
}

void ToolPlayer::PriorityUpdate(_float fTimeDelta)
{
    
}

void ToolPlayer::Update(_float fTimeDelta)
{
    modelComs[currentModelIndex]->UpdateAnimation(fTimeDelta);

    boundingBox->Update_Bouding_Box(transformCom);

    colliderCom->Update(transformCom->GetWorldMatrix());


    navCom->Update(XMMatrixIdentity());
}

void ToolPlayer::LateUpdate(_float fTimeDelta)
{
    gameInstance->AddRenderObject(Renderer::RG_NONBLEND, this);
}

HRESULT ToolPlayer::Render()
{
    if (FAILED(Bind_ShaderResources()))
        return E_FAIL;

    // 현재 모델이 사용하고 있는 전체 메쉬수를 가지고 온다.
    _uint		iNumMeshes = modelComs[currentModelIndex]->GetNumMeshes();

    for (_uint i = 0; i < iNumMeshes; ++i)
    {
        // i 번째에 해당하는 텍스쳐를 Bind 해준다.
        if (FAILED(modelComs[currentModelIndex]->BindMaterial(shaderCom, "g_DiffuseTexture", i, aiTextureType_DIFFUSE, 0)))
            return E_FAIL;

        if (FAILED(modelComs[currentModelIndex]->BindBoneMatrices(shaderCom, "g_BoneMatrices", i)))
            return E_FAIL;

        // 0 default, 1 wireframe
        shaderCom->Begin(0);

        modelComs[currentModelIndex]->Render(i);
    }

    // 바운딩 박스 렌더
    {
        _float4x4 viewMatrix = gameInstance->GetTransformMatrixFloat4x4(CameraMatrices::DTS::D3DTS_VIEW);
        _float4x4 projMatrix = gameInstance->GetTransformMatrixFloat4x4(CameraMatrices::DTS::D3DTS_PROJ);

        if (FAILED(boundingBox->Render_Bounding_Box(transformCom, XMLoadFloat4x4(&viewMatrix), XMLoadFloat4x4(&projMatrix))))
            return E_FAIL;
    }

#ifdef _DEBUG
    colliderCom->Render();
#endif

    // m_pNavCom->Render();

    return S_OK;
}

HRESULT ToolPlayer::Ready_Components()
{
    // Com_Shader
    {
        if (FAILED(AddComponent(LEVEL_TOOL, TEXT("Prototype_Component_Shader_VtxAnimMesh"), TEXT("Com_Shader"), reinterpret_cast<Component**>(&shaderCom))))
            return E_FAIL;
    }

    // Com_Model
    {
        modelComs.resize(numModels);

        // 기본 권총
        if (FAILED(AddComponent(LEVEL_TOOL, TEXT("Prototype_Component_Model_Player_1201"), TEXT("Com_Model"), reinterpret_cast<Component**>(&modelComs[0]))))
            return E_FAIL;

        // 맥크리 권총
        if (FAILED(AddComponent(LEVEL_TOOL, TEXT("Prototype_Component_Model_Player_1205"), TEXT("Com_Model_1"), reinterpret_cast<Component**>(&modelComs[1]))))
            return E_FAIL;

        // 불꽃 비늘
        if (FAILED(AddComponent(LEVEL_TOOL, TEXT("Prototype_Component_Model_Player_1004"), TEXT("Com_Model_2"), reinterpret_cast<Component**>(&modelComs[2]))))
            return E_FAIL;

        // 레인보우 아치
        if (FAILED(AddComponent(LEVEL_TOOL, TEXT("Prototype_Component_Model_Player_1003"), TEXT("Com_Model_3"), reinterpret_cast<Component**>(&modelComs[3]))))
            return E_FAIL;

        // 대포 총
        if (FAILED(AddComponent(LEVEL_TOOL, TEXT("Prototype_Component_Model_Player_1401"), TEXT("Com_Model_4"), reinterpret_cast<Component**>(&modelComs[4]))))
            return E_FAIL;

        if (FAILED(AddComponent(LEVEL_TOOL, TEXT("Prototype_Component_Model_Player_1008"), TEXT("Com_Model_5"), reinterpret_cast<Component**>(&modelComs[5]))))
            return E_FAIL;


        if (FAILED(AddComponent(LEVEL_TOOL, TEXT("Prototype_Component_Model_Player_1503"), TEXT("Com_Model_6"), reinterpret_cast<Component**>(&modelComs[6]))))
            return E_FAIL;


        if (FAILED(AddComponent(LEVEL_TOOL, TEXT("Prototype_Component_Model_Player_1508"), TEXT("Com_Model_7"), reinterpret_cast<Component**>(&modelComs[7]))))
            return E_FAIL;
    }

    // Com_BoudingBox
    {
        if (FAILED(AddComponent(LEVEL_TOOL, TEXT("Prototype_Component_BoundingBox"), TEXT("Com_BoundingBox"), reinterpret_cast<Component**>(&boundingBox))))
            return E_FAIL;
    }


    /* Com_Collider */
    BoundingAABB::BOUND_AABB_DESC		ColliderDesc{};
    ColliderDesc.vExtents = _float3(0.3f, 0.7f, 0.3f);
    ColliderDesc.vCenter = _float3(0.f, ColliderDesc.vExtents.y, 0.f);

    if (FAILED(AddComponent(LEVEL_TOOL, TEXT("Prototype_Component_Collider_AABB"),
        TEXT("Com_Collider"), reinterpret_cast<Component**>(&colliderCom), &ColliderDesc)))
        return E_FAIL;


    Navigation::NAVIGATION_DESC		NaviDesc{};

    NaviDesc.iStartIndex = 0;

    if (FAILED(AddComponent(LEVEL_TOOL, TEXT("Prototype_Component_Navigation"), TEXT("Com_Navigation"), reinterpret_cast<Component**>(&navCom), &NaviDesc)))
        return E_FAIL;

    return S_OK;
}

HRESULT ToolPlayer::Bind_ShaderResources()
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

ToolPlayer* ToolPlayer::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
    ToolPlayer* pInst = new ToolPlayer(pDevice, pContext);

    if (FAILED(pInst->InitializePrototype()))
    {
        SHOW_ERROR_MESSAGE("Failed to Created : CTool_Player");
        SafeRelease(pInst);
    }

    return pInst;
}

GameObject* ToolPlayer::Clone(void* pArg)
{
    ToolPlayer* pInst = new ToolPlayer(*this);

    if (FAILED(pInst->Initialize(pArg)))
    {
        SHOW_ERROR_MESSAGE("Failed to Cloned : CTool_Player");
        SafeRelease(pInst);
    }

    return pInst;
}

void ToolPlayer::Free()
{
    __super::Free();

    for (auto pModel : modelComs)
        SafeRelease(pModel);
    modelComs.clear();

    SafeRelease(shaderCom);
    SafeRelease(boundingBox);
}
