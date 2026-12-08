#include "pch.h"
#include "Shader.h"
#include "TestPlayerBody.h"

#include "GameInstance.h"
#include "TestPlayer.h"
#include "Model.h"


TestPlayerBody::TestPlayerBody(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    PartObject(pDevice, pContext)
{
}

TestPlayerBody::TestPlayerBody(const TestPlayerBody& Prototype)
    :
    PartObject(Prototype)
{
}

HRESULT TestPlayerBody::InitializePrototype()
{
    return S_OK;
}

HRESULT TestPlayerBody::Initialize(void* pArg)
{
    TESTPLAYERBODY_DESC* pDesc = static_cast<TESTPLAYERBODY_DESC*>(pArg);

    state = pDesc->pState;

    if (FAILED(__super::Initialize(pDesc)))
        return E_FAIL;

    if (FAILED(ReadyComponents()))
        return E_FAIL;


    modelCom->SetupAnimation(3, Animation::LOOP);


    return S_OK;
}

void TestPlayerBody::PriorityUpdate(_float fTimeDelta)
{
}

void TestPlayerBody::Update(_float fTimeDelta)
{
    modelCom->UpdateAnimation(fTimeDelta);

    // 현재 CTestPlayerBody의 월드 행렬은 나의 월드 변환행렬(다른 말로 로컬 변환행렬) 곱하기 부모의 월드 변환행렬이 된다.
    XMStoreFloat4x4(&worldMatrix, transformCom->GetWorldMatrix() * XMLoadFloat4x4(parentMatrix));
}

void TestPlayerBody::LateUpdate(_float fTimeDelta)
{
    if (*state & TestPlayer::STATE_IDLE)
        modelCom->SetupAnimation(3, Animation::LOOP);
    else if (*state & TestPlayer::STATE_WALK)
        modelCom->SetupAnimation(4, Animation::LOOP);
    
    gameInstance->AddRenderObject(Renderer::RG_NONBLEND, this);
}

HRESULT TestPlayerBody::Render()
{
    if (FAILED(BindShaderResources()))
        return E_FAIL;

    _uint   iNumMeshes = modelCom->GetNumMeshes();

    for (_uint i = 0; i < iNumMeshes; ++i)
    {
        if (FAILED(modelCom->BindMaterial(shaderCom, "g_DiffuseTexture", i, aiTextureType_DIFFUSE))) return E_FAIL;
        if (FAILED(modelCom->BindBoneMatrices(shaderCom, "g_BoneMatrices", i))) return E_FAIL;

        shaderCom->ApplyPass(SkinnedMeshPass::GBuffer);
        modelCom->Render(i);
    }

    return S_OK;
}

HRESULT TestPlayerBody::ReadyComponents()
{
    /* Com_Shader */
    if (FAILED(AddComponent(LEVEL_GAMEPLAY, TEXT("Prototype_Component_Shader_VtxAnimMesh"),
        TEXT("Com_Shader"), reinterpret_cast<Component**>(&shaderCom))))
        return E_FAIL;

    /* Com_Model */
    if (FAILED(AddComponent(LEVEL_GAMEPLAY, TEXT("Prototype_Component_Model_Fiona"),
        TEXT("Com_Model"), reinterpret_cast<Component**>(&modelCom))))
        return E_FAIL;

    return S_OK;
}

HRESULT TestPlayerBody::BindShaderResources()
{
    if (FAILED(shaderCom->BindMatrix("g_WorldMatrix", &worldMatrix))) return E_FAIL;

    _float4x4 viewMatrix = gameInstance->GetTransformMatrixFloat4x4(CameraMatrices::DTS::D3DTS_VIEW);
    _float4x4 projMatrix = gameInstance->GetTransformMatrixFloat4x4(CameraMatrices::DTS::D3DTS_PROJ);

    if (FAILED(shaderCom->BindMatrix("g_ViewMatrix", &viewMatrix))) return E_FAIL;
    if (FAILED(shaderCom->BindMatrix("g_ProjMatrix", &projMatrix))) return E_FAIL;

    return S_OK;
}

shared_ptr<TestPlayerBody> TestPlayerBody::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
    auto pInstance = make_shared<TestPlayerBody>(pDevice, pContext);

    if (FAILED(pInstance->InitializePrototype()))
    {
        SHOW_ERROR_MESSAGE("Failed to Created : CTestPlayerBody");
        return nullptr;
    }

    return pInstance;
}

shared_ptr<GameObject> TestPlayerBody::Clone(void* pArg)
{
    auto pInstance = make_shared<TestPlayerBody>(*this);

    if (FAILED(pInstance->Initialize(pArg)))
    {
        SHOW_ERROR_MESSAGE("Failed to Cloned : CTestPlayerBody");
        return nullptr;
    }

    return pInstance;
}

TestPlayerBody::~TestPlayerBody()
{

    shaderCom = nullptr;
    modelCom = nullptr;
}
