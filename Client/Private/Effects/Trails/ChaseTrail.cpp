#include "pch.h"
#include "Shader.h"
#include "Texture.h"
#include "ChaseTrail.h"
#include "GameInstance.h"
#include "GameObject.h"
#include "PartObject.h"

ChaseTrail::ChaseTrail(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    EffectTrail(pDevice, pContext)
{
}

ChaseTrail::ChaseTrail(const ChaseTrail& Prototype)
    :
    EffectTrail(Prototype)
{
}

HRESULT ChaseTrail::InitializePrototype()
{
    return S_OK;
}

HRESULT ChaseTrail::Initialize(void* pArg)
{
    if (FAILED(__super::Initialize(pArg)))
        return E_FAIL;

    if (FAILED(ReadyComponents()))
        return E_FAIL;

    return S_OK;
}

void ChaseTrail::PriorityUpdate(_float fTimeDelta)
{

}

void ChaseTrail::Update(_float fTimeDelta)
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
            }
            else if (GameObject* pObj = dynamic_cast<GameObject*>(activeOwner.get()))
            {
                _matrix WorldMatrix = static_cast<Transform*>(pObj->GetComponent(TEXT("Com_Transform")))->GetWorldMatrix();
                viBufferTrailCom->AddVertices(WorldMatrix, fTimeDelta);
            }
        }

        if (!IsActive())
        {
            viBufferTrailCom->ResetTrailBuffers();
        }
    }
}

void ChaseTrail::LateUpdate(_float fTimeDelta)
{
    if (IsActive())
        gameInstance->AddRenderObject(Renderer::RG_BLEND, this);
}

HRESULT ChaseTrail::Render()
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

HRESULT ChaseTrail::ReadyComponents()
{
    /* Com_Shader */
    if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Shader_VtxPosTex_Time"), TEXT("Com_Shader"), reinterpret_cast<Component**>(&shaderCom))))
        return E_FAIL;

    VIBufferTrail::TRAIL_DESC Desc = {};
    Desc.fTrailLength = 1.f;
    Desc.iNumMaxVertices = 50;
    Desc.fOffset = 10.f;
    Desc.fLifeTime = 0.25f;
    if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_VIBuffer_Trail"), TEXT("Com_VIBuffer"), reinterpret_cast<Component**>(&viBufferTrailCom), &Desc)))
        return E_FAIL;

    /* Com_Texture */
    if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_ChaseTrail"), TEXT("Com_Texture"), reinterpret_cast<Component**>(&textureCom))))
        return E_FAIL;

    return S_OK;
}

HRESULT ChaseTrail::BindShaderResources()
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

shared_ptr<ChaseTrail> ChaseTrail::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
    auto pInstance = make_shared<ChaseTrail>(pDevice, pContext);

    if (FAILED(pInstance->InitializePrototype()))
    {
        SHOW_ERROR_MESSAGE("Failed to Created : CChaseTrail");
        return nullptr;
    }

    return pInstance;
}

shared_ptr<GameObject> ChaseTrail::Clone(void* pArg)
{
    auto pInstance = make_shared<ChaseTrail>(*this);

    if (FAILED(pInstance->Initialize(pArg)))
    {
        SHOW_ERROR_MESSAGE("Failed to Cloned : CChaseTrail");
        return nullptr;
    }

    return pInstance;
}

ChaseTrail::~ChaseTrail() = default;
