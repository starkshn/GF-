#include "TestModelBody.h"
#include "Collider.h"
#include "Shader.h"
#include "SphereBounds.h"
#include "GameInstance.h"
#include "TestModel.h"
#include "Model.h"

TestModelBody::TestModelBody(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    PartObject(pDevice, pContext)
{
}

TestModelBody::TestModelBody(const TestModelBody& Prototype)
    :
    PartObject(Prototype)
{
}

HRESULT TestModelBody::InitializePrototype()
{
    return S_OK;
}

HRESULT TestModelBody::Initialize(void* pArg)
{
    TESTMODELBODY_DESC* pDesc = static_cast<TESTMODELBODY_DESC*>(pArg);

    state = pDesc->pState;

    if (FAILED(__super::Initialize(pDesc)))
        return E_FAIL;

    if (FAILED(ReadyComponents()))
        return E_FAIL;

    modelCom->SetupAnimation(rand() % 20, Animation::LOOP);

    return S_OK;
}

void TestModelBody::PriorityUpdate(_float fTimeDelta)
{

}

void TestModelBody::Update(_float fTimeDelta)
{
    modelCom->UpdateAnimation(fTimeDelta);

    // 현재 CTestPlayerBody의 월드 행렬은 나의 월드 변환행렬(다른 말로 로컬 변환행렬) 곱하기 부모의 월드 변환행렬이 된다.
    XMStoreFloat4x4(&worldMatrix, transformCom->GetWorldMatrix() * XMLoadFloat4x4(parentMatrix));

    colliderCom->Update(XMLoadFloat4x4(&worldMatrix));
}

void TestModelBody::LateUpdate(_float fTimeDelta)
{
    if (*state & TestModel::STATE_IDLE)
        modelCom->SetupAnimation(3, Animation::LOOP);
    else if (*state & TestModel::STATE_WALK)
        modelCom->SetupAnimation(4, Animation::LOOP);

    Collider* pOtherCollider = static_cast<Collider*>(gameInstance->GetComponent(LEVEL_TOOL, TEXT("Layer_Tool_Player"), TEXT("Com_Collider")));
    colliderCom->Intersect(pOtherCollider);

    gameInstance->AddRenderObject(Renderer::RG_NONBLEND, this);
}

HRESULT TestModelBody::Render()
{
    if (FAILED(BindShaderResources()))
        return E_FAIL;

    _uint   iNumMeshes = modelCom->GetNumMeshes();

    for (_uint i = 0; i < iNumMeshes; ++i)
    {
        if (FAILED(modelCom->BindMaterial(shaderCom, "g_DiffuseTexture", i, aiTextureType_DIFFUSE))) return E_FAIL;
        if (FAILED(modelCom->BindBoneMatrices(shaderCom, "g_BoneMatrices", i))) return E_FAIL;

        shaderCom->Begin(0);
        modelCom->Render(i);
    }


#ifdef _DEBUG
    colliderCom->Render();
#endif

    return S_OK;
}

HRESULT TestModelBody::ReadyComponents()
{
    /* Com_Shader */
    if (FAILED(AddComponent(LEVEL_TOOL, TEXT("Prototype_Component_Shader_VtxAnimMesh"),
        TEXT("Com_Shader"), reinterpret_cast<Component**>(&shaderCom))))
        return E_FAIL;

    /* Com_Model */
    if (FAILED(AddComponent(LEVEL_TOOL, TEXT("Prototype_Component_Model_Fiona"),
        TEXT("Com_Model"), reinterpret_cast<Component**>(&modelCom))))
        return E_FAIL;



    /* Com_Collider */
    SphereBounds::BOUND_SPHERE_DESC		ColliderDesc = {};
    ColliderDesc.fRadius = 0.7f;
    ColliderDesc.vCenter = _float3(0.f, ColliderDesc.fRadius, 0.f);

    if (FAILED(AddComponent(LEVEL_TOOL, TEXT("Prototype_Component_Collider_Sphere"),
        TEXT("Com_Collider"), reinterpret_cast<Component**>(&colliderCom), &ColliderDesc)))
        return E_FAIL;

    return S_OK;
}

HRESULT TestModelBody::BindShaderResources()
{
    if (FAILED(shaderCom->BindMatrix("g_WorldMatrix", &worldMatrix))) return E_FAIL;

    _float4x4 viewMatrix = gameInstance->GetTransformMatrixFloat4x4(CameraMatrices::DTS::D3DTS_VIEW);
    _float4x4 projMatrix = gameInstance->GetTransformMatrixFloat4x4(CameraMatrices::DTS::D3DTS_PROJ);

    if (FAILED(shaderCom->BindMatrix("g_ViewMatrix", &viewMatrix))) return E_FAIL;
    if (FAILED(shaderCom->BindMatrix("g_ProjMatrix", &projMatrix))) return E_FAIL;

    const LIGHT_DESC* pLightDesc = gameInstance->GetLightDesc(0);
    if (FAILED(shaderCom->BindRawValue("g_vLightDir", &pLightDesc->vDirection, sizeof(_float4)))) return E_FAIL;
    if (FAILED(shaderCom->BindRawValue("g_vLightDiffuse", &pLightDesc->vDiffuse, sizeof(_float4)))) return E_FAIL;
    if (FAILED(shaderCom->BindRawValue("g_vLightAmbient", &pLightDesc->vAmbient, sizeof(_float4)))) return E_FAIL;
    if (FAILED(shaderCom->BindRawValue("g_vLightSpecular", &pLightDesc->vSpecular, sizeof(_float4)))) return E_FAIL;
    if (FAILED(shaderCom->BindRawValue("g_vCamPosition", gameInstance->GetCameraPosition(), sizeof(_float4)))) return E_FAIL;

    return S_OK;
}

shared_ptr<TestModelBody> TestModelBody::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
    auto pInstance = make_shared<TestModelBody>(pDevice, pContext);

    if (FAILED(pInstance->InitializePrototype()))
    {
        SHOW_ERROR_MESSAGE("Failed to Created : CTestModelBody");
        return nullptr;
    }

    return pInstance;
}

shared_ptr<GameObject> TestModelBody::Clone(void* pArg)
{
    auto pInstance = make_shared<TestModelBody>(*this);

    if (FAILED(pInstance->Initialize(pArg)))
    {
        SHOW_ERROR_MESSAGE("Failed to Cloned : CTestModelBody");
        return nullptr;
    }

    return pInstance;
}

TestModelBody::~TestModelBody()
{

    shaderCom = nullptr;
    modelCom = nullptr;
}
