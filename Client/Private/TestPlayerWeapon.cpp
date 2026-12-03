#include "pch.h"
#include "TestPlayerWeapon.h"

#include "GameInstance.h"
#include "TestPlayer.h"

#include "Model.h"

TestPlayerWeapon::TestPlayerWeapon(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    PartObject(pDevice, pContext)
{
}

TestPlayerWeapon::TestPlayerWeapon(const TestPlayerWeapon& Prototype)
    :
    PartObject(Prototype)
{
}

HRESULT TestPlayerWeapon::InitializePrototype()
{
    return S_OK;
}

HRESULT TestPlayerWeapon::Initialize(void* pArg)
{
    TESTWEAPON_DESC* pDesc = static_cast<TESTWEAPON_DESC*>(pArg);

    state = pDesc->pState;
    socketMatrix = pDesc->pSocketMatrix;

    if (FAILED(__super::Initialize(pArg)))
        return E_FAIL;

    if (FAILED(ReadyComponents()))
        return E_FAIL;

    return S_OK;
}

void TestPlayerWeapon::PriorityUpdate(_float fTimeDelta)
{
}

void TestPlayerWeapon::Update(_float fTimeDelta)
{
    _matrix     SocketMatrix = XMLoadFloat4x4(socketMatrix);

    for (_int i = 0; i < 3; ++i)
        SocketMatrix.r[i] = XMVector3Normalize(SocketMatrix.r[i]);

    transformCom->Scaling(0.1f, 0.1f, 0.1f);
    transformCom->Rotation(XMVectorSet(0.f, 1.f, 0.f, 0.f), XMConvertToRadians(90.f));
    transformCom->SetTransformState(Transform::STATE_POS, XMVectorSet(0.6f, 0.f, 0.f, 1.f));

    XMStoreFloat4x4(&worldMatrix, transformCom->GetWorldMatrix() * SocketMatrix * XMLoadFloat4x4(parentMatrix));
}

void TestPlayerWeapon::LateUpdate(_float fTimeDelta)
{
    gameInstance->AddRenderObject(Renderer::RG_NONBLEND, this);
}

HRESULT TestPlayerWeapon::Render()
{
    if (FAILED(BindShaderResources())) return E_FAIL;

    _uint		iNumMeshes = modelCom->GetNumMeshes();
    for (_uint i = 0; i < iNumMeshes; i++)
    {
        if (FAILED(modelCom->BindMaterial(shaderCom, "g_DiffuseTexture", i, aiTextureType_DIFFUSE, 0))) return E_FAIL;
        shaderCom->ApplyPass(StaticMeshPass::GBuffer);
        modelCom->Render(i);
    }

    return S_OK;
}

HRESULT TestPlayerWeapon::ReadyComponents()
{
    /* Com_Shader */
    if (FAILED(AddComponent(LEVEL_GAMEPLAY, TEXT("Prototype_Component_Shader_VtxMesh"), TEXT("Com_Shader"), reinterpret_cast<Component**>(&shaderCom)))) return E_FAIL;

    /* Com_Model */
    if (FAILED(AddComponent(LEVEL_GAMEPLAY, TEXT("Prototype_Component_Model_ForkLift"), TEXT("Com_Model"), reinterpret_cast<Component**>(&modelCom)))) return E_FAIL;

    return S_OK;
}

HRESULT TestPlayerWeapon::BindShaderResources()
{
    if (FAILED(shaderCom->BindMatrix("g_WorldMatrix", &worldMatrix))) return E_FAIL;

    _float4x4 viewMatrix = gameInstance->GetTransformMatrixFloat4x4(CameraMatrices::DTS::D3DTS_VIEW);
    _float4x4 projMatrix = gameInstance->GetTransformMatrixFloat4x4(CameraMatrices::DTS::D3DTS_PROJ);

    if (FAILED(shaderCom->BindMatrix("g_ViewMatrix", &viewMatrix))) return E_FAIL;
    if (FAILED(shaderCom->BindMatrix("g_ProjMatrix", &projMatrix))) return E_FAIL;

    return S_OK;
}

TestPlayerWeapon* TestPlayerWeapon::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
    TestPlayerWeapon* pInstance = new TestPlayerWeapon(pDevice, pContext);

    if (FAILED(pInstance->InitializePrototype()))
    {
        SHOW_ERROR_MESSAGE("Failed to Created : CTestPlayerWeapon");
        SafeRelease(pInstance);
    }

    return pInstance;
}

GameObject* TestPlayerWeapon::Clone(void* pArg)
{
    TestPlayerWeapon* pInstance = new TestPlayerWeapon(*this);

    if (FAILED(pInstance->Initialize(pArg)))
    {
        SHOW_ERROR_MESSAGE("Failed to Cloned : CTestPlayerWeapon");
        SafeRelease(pInstance);
    }

    return pInstance;
}

void TestPlayerWeapon::Free()
{
    __super::Free();

    SafeRelease(shaderCom);
    SafeRelease(modelCom);
}
