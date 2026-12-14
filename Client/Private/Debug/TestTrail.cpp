#include "pch.h"
#include "Shader.h"
#include "Texture.h"
#include "TestTrail.h"
#include "GameInstance.h"
#include "GameObject.h"
#include "PartObject.h"

TestTrail::TestTrail(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    EffectTrail(pDevice, pContext)
{
}

TestTrail::TestTrail(const TestTrail& Prototype)
    :
    EffectTrail(Prototype)
{
}

HRESULT TestTrail::InitializePrototype()
{
    return S_OK;
}

HRESULT TestTrail::Initialize(void* pArg)
{
    if (FAILED(__super::Initialize(pArg)))
        return E_FAIL;

    if (FAILED(ReadyComponents()))
        return E_FAIL;

    return S_OK;
}

void TestTrail::PriorityUpdate(_float fTimeDelta)
{

}

void TestTrail::Update(_float fTimeDelta)
{
    auto activeOwner = GetOwner();
    if (IsActive())
    {
        __super::Update(fTimeDelta);

        if (activeOwner)
        {
            if (PartObject* pPartObj = dynamic_cast<PartObject*>(activeOwner.get()))
            {
                _matrix WorldMatrix = pPartObj->GetSocketWorldMatrix();
                viBufferTrailCom->AddVertices(WorldMatrix, fTimeDelta);
                // m_pVIBufferTrailCom->UpdateTrailTime(fTimeDelta);
            }
            else if (GameObject* pObj = dynamic_cast<GameObject*>(activeOwner.get()))
            {
                
            }
        }

        if (!IsActive())
        {
            viBufferTrailCom->ResetTrailBuffers();
        }
    }
}

void TestTrail::LateUpdate(_float fTimeDelta)
{
    if (IsActive())
        gameInstance->AddRenderObject(Renderer::RG_BLEND, this);
}

HRESULT TestTrail::Render()
{
    if (IsActive())
    {
        if (FAILED(BindShaderResources()))
            return E_FAIL;

        shaderCom->ApplyPass(TimedTrailPass::Default);

        viBufferTrailCom->BindBufferDesc();

        viBufferTrailCom->Render();
    }


    return S_OK;
}

HRESULT TestTrail::ReadyComponents()
{
    /* Com_Shader */
    if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Shader_VtxPosTex_Time"), TEXT("Com_Shader"), reinterpret_cast<Component**>(&shaderCom))))
        return E_FAIL;

    VIBufferTrail::TRAIL_DESC Desc = {};
    Desc.fTrailLength = 1.f;
    Desc.iNumMaxVertices = 100;
    Desc.fOffset = 5.f;
    Desc.fLifeTime = 0.25f;
    if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_VIBuffer_Trail"), TEXT("Com_VIBuffer"), reinterpret_cast<Component**>(&viBufferTrailCom), &Desc)))
        return E_FAIL;

    /* Com_Texture */
    if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_TestTrail"), TEXT("Com_Texture"), reinterpret_cast<Component**>(&textureCom))))
        return E_FAIL;

    return S_OK;
}

HRESULT TestTrail::BindShaderResources()
{
    if (FAILED(transformCom->BindShaderResource(shaderCom, "g_WorldMatrix")))
        return E_FAIL;

    _float4x4 viewMatrix = gameInstance->GetTransformMatrixFloat4x4(CameraMatrices::DTS::D3DTS_VIEW);
    _float4x4 projMatrix = gameInstance->GetTransformMatrixFloat4x4(CameraMatrices::DTS::D3DTS_PROJ);

    if (FAILED(shaderCom->BindMatrix("g_ViewMatrix", &viewMatrix)))
        return E_FAIL;

    if (FAILED(shaderCom->BindMatrix("g_ProjMatrix", &projMatrix)))
        return E_FAIL;

    if (FAILED(textureCom->BindShaderResource(shaderCom, "g_Texture")))
        return E_FAIL;

    if (FAILED(gameInstance->BindTextureToShader(shaderCom, "g_SceneDepthTexture", TEXT("SceneDepthTexture"))))
        return E_FAIL;

    if (FAILED(shaderCom->BindRawValue("g_MaxLifeTime", &maxLifeTime, sizeof _float)))
        return E_FAIL;

    if (FAILED(shaderCom->BindRawValue("g_CurLifeTime", &accLifeTime, sizeof _float)))
        return E_FAIL;


    return S_OK;
}

shared_ptr<TestTrail> TestTrail::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
    auto pInstance = make_shared<TestTrail>(pDevice, pContext);

    if (FAILED(pInstance->InitializePrototype()))
    {
        SHOW_ERROR_MESSAGE("Failed to Created : CTestTrail");
        return nullptr;
    }

    return pInstance;
}

shared_ptr<GameObject> TestTrail::Clone(void* pArg)
{
    auto pInstance = make_shared<TestTrail>(*this);

    if (FAILED(pInstance->Initialize(pArg)))
    {
        SHOW_ERROR_MESSAGE("Failed to Cloned : CTestTrail");
        return nullptr;
    }

    return pInstance;
}

TestTrail::~TestTrail() = default;
