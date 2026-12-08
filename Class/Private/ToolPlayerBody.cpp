#include "ToolPlayerBody.h"
#include "Collider.h"
#include "Shader.h"
#include "SphereBounds.h"
#include "GameInstance.h"
#include "TestModel.h"
#include "Model.h"

ToolPlayerBody::ToolPlayerBody(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    PartObject(pDevice, pContext)
{
}

ToolPlayerBody::ToolPlayerBody(const ToolPlayerBody& Prototype)
    :
    PartObject(Prototype)
{
}

HRESULT ToolPlayerBody::InitializePrototype()
{
    return S_OK;
}

HRESULT ToolPlayerBody::Initialize(void* pArg)
{
    TOOL_PLAYER_BODY_DESC* pDesc = static_cast<TOOL_PLAYER_BODY_DESC*>(pArg);

    state = pDesc->pState;

    if (FAILED(__super::Initialize(pDesc)))
        return E_FAIL;

    if (FAILED(ReadyComponents()))
        return E_FAIL;

    modelCom->SetupAnimation(rand() % 20, Animation::LOOP);

    return S_OK;
}

void ToolPlayerBody::PriorityUpdate(_float fTimeDelta)
{

}

void ToolPlayerBody::Update(_float fTimeDelta)
{
    modelCom->UpdateAnimation(fTimeDelta);

    // 현재 CTestPlayerBody의 월드 행렬은 나의 월드 변환행렬(다른 말로 로컬 변환행렬) 곱하기 부모의 월드 변환행렬이 된다.
    XMStoreFloat4x4(&worldMatrix, transformCom->GetWorldMatrix() * XMLoadFloat4x4(parentMatrix));

    colliderCom->Update(XMLoadFloat4x4(&worldMatrix));
}

void ToolPlayerBody::LateUpdate(_float fTimeDelta)
{
    if (*state & TestModel::STATE_IDLE)
        modelCom->SetupAnimation(3, Animation::LOOP);
    else if (*state & TestModel::STATE_WALK)
        modelCom->SetupAnimation(4, Animation::LOOP);

    Collider* pOtherCollider = static_cast<Collider*>(gameInstance->GetComponent(LEVEL_TOOL, TEXT("Layer_Tool_Player"), TEXT("Com_Collider")));
    colliderCom->Intersect(pOtherCollider);

    gameInstance->AddRenderObject(Renderer::RG_NONPICKING, this);
    gameInstance->AddRenderObject(Renderer::RG_SHADOW, this);

#ifdef _DEBUG
    gameInstance->AddDebugComponent(colliderCom);
#endif
}

HRESULT ToolPlayerBody::Render()
{
    if (FAILED(BindShaderResources()))
        return E_FAIL;

    _uint   iNumMeshes = modelCom->GetNumMeshes();

    for (_uint i = 0; i < iNumMeshes; ++i)
    {
        if (FAILED(modelCom->BindMaterial(shaderCom, "g_DiffuseTexture", i, aiTextureType_DIFFUSE))) return E_FAIL;
        if (FAILED(modelCom->BindBoneMatrices(shaderCom, "g_BoneMatrices", i))) return E_FAIL;

        shaderCom->Begin(1);
        modelCom->Render(i);
    }

#ifdef _DEBUG
    colliderCom->Render();
#endif

    return S_OK;
}

HRESULT ToolPlayerBody::RenderShadow()
{
    if (FAILED(shaderCom->BindMatrix("g_WorldMatrix", &worldMatrix)))
        return E_FAIL;

    if (FAILED(shaderCom->BindMatrix("g_ViewMatrix", gameInstance->GetShadowTransform(Shadow::D3DTS_VIEW))))
        return E_FAIL;

    if (FAILED(shaderCom->BindMatrix("g_ProjMatrix", gameInstance->GetShadowTransform(Shadow::D3DTS_PROJ))))
        return E_FAIL;

    _uint		iNumMeshes = modelCom->GetNumMeshes();

    for (size_t i = 0; i < iNumMeshes; i++)
    {
        if (FAILED(modelCom->BindMaterial(shaderCom, "g_DiffuseTexture", i, aiTextureType_DIFFUSE, 0)))
            return E_FAIL;
        if (FAILED(modelCom->BindBoneMatrices(shaderCom, "g_BoneMatrices", i)))
            return E_FAIL;

        shaderCom->Begin(2);
        modelCom->Render(i);
    }


    return S_OK;
}

HRESULT ToolPlayerBody::ReadyComponents()
{
    /* Com_Shader */
    if (FAILED(AddComponent(LEVEL_TOOL, TEXT("Prototype_Component_Shader_VtxAnimMesh"), TEXT("Com_Shader"), reinterpret_cast<Component**>(&shaderCom))))
        return E_FAIL;

    /* Com_Model */
    if (FAILED(AddComponent(LEVEL_TOOL, TEXT("Prototype_Component_Model_Fiona"), TEXT("Com_Model"), reinterpret_cast<Component**>(&modelCom))))
        return E_FAIL;

    /* Com_Collider */
    SphereBounds::BOUND_SPHERE_DESC		ColliderDesc = {};
    ColliderDesc.fRadius = 0.7f;
    ColliderDesc.vCenter = _float3(0.f, ColliderDesc.fRadius, 0.f);
    if (FAILED(AddComponent(LEVEL_TOOL, TEXT("Prototype_Component_Collider_Sphere"), TEXT("Com_Collider"), reinterpret_cast<Component**>(&colliderCom), &ColliderDesc)))
        return E_FAIL;

    return S_OK;
}

HRESULT ToolPlayerBody::BindShaderResources()
{
    if (FAILED(shaderCom->BindMatrix("g_WorldMatrix", &worldMatrix))) return E_FAIL;

    _float4x4 viewMatrix = gameInstance->GetTransformMatrixFloat4x4(CameraMatrices::DTS::D3DTS_VIEW);
    _float4x4 projMatrix = gameInstance->GetTransformMatrixFloat4x4(CameraMatrices::DTS::D3DTS_PROJ);

    if (FAILED(shaderCom->BindMatrix("g_ViewMatrix", &viewMatrix))) return E_FAIL;
    if (FAILED(shaderCom->BindMatrix("g_ProjMatrix", &projMatrix))) return E_FAIL;

    return S_OK;
}

shared_ptr<ToolPlayerBody> ToolPlayerBody::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
    auto pInstance = make_shared<ToolPlayerBody>(pDevice, pContext);

    if (FAILED(pInstance->InitializePrototype()))
    {
        SHOW_ERROR_MESSAGE("Failed to Created : CToolPlayerBody");
        return nullptr;
    }

    return pInstance;
}

shared_ptr<GameObject> ToolPlayerBody::Clone(void* pArg)
{
    auto pInstance = make_shared<ToolPlayerBody>(*this);

    if (FAILED(pInstance->Initialize(pArg)))
    {
        SHOW_ERROR_MESSAGE("Failed to Cloned : CToolPlayerBody");
        return nullptr;
    }

    return pInstance;
}

ToolPlayerBody::~ToolPlayerBody()
{

    shaderCom = nullptr;
    modelCom = nullptr;
}
