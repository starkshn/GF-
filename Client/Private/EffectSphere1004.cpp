#include "pch.h"
#include "Shader.h"
#include "Texture.h"
#include "EffectSphere1004.h"
#include "GameInstance.h"
#include "Model.h"

EffectSphere1004::EffectSphere1004(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    Effect(pDevice, pContext)
{
}

EffectSphere1004::EffectSphere1004(const EffectSphere1004& Prototype)
    :
    Effect(Prototype)
{
}

HRESULT EffectSphere1004::InitializePrototype()
{
    return S_OK;
}

HRESULT EffectSphere1004::Initialize(void* pArg)
{
    if (FAILED(__super::Initialize(pArg)))
        return E_FAIL;

    if (FAILED(ReadyComponents()))
        return E_FAIL;

    maxScale = 7.f;
    sp = 50.f;
    accScale = 1.f;

    return S_OK;
}

void EffectSphere1004::PriorityUpdate(_float fTimeDelta)
{

}

void EffectSphere1004::Update(_float fTimeDelta)
{
    if (IsActive())
    {
        __super::Update(fTimeDelta);
        BillBoard();

        accScale += fTimeDelta * sp;
        accScale = min(maxScale, accScale);
        transformCom->Scaling(accScale, accScale, accScale);
        // m_pTransformCom->Scaling(4.f, 4.f, 4.f);

        // m_pTransformCom->SetRotationSpeed(30.f);
        // m_pTransformCom->Turn(m_pTransformCom->GetTransformState(CTransform::STATE_UP), fTimeDelta);
    }
    else
    {
        accScale = 1.f;
        transformCom->Scaling(1.f, 1.f, 1.f);
    }
}

void EffectSphere1004::LateUpdate(_float fTimeDelta)
{
    if (IsActive())
        gameInstance->AddRenderObject(Renderer::RG_BLEND, this);
}

HRESULT EffectSphere1004::Render()
{
    if (IsActive())
    {
        if (FAILED(BindShaderResources()))
            return E_FAIL;

        _uint		iNumMeshes = modelCom->GetNumMeshes();

        for (_uint i = 0; i < iNumMeshes; ++i)
        {
            shaderCom->ApplyPass(StaticMeshPass::NoiseSphere);
            modelCom->Render(i);
        }
    }

    return S_OK;
}

HRESULT EffectSphere1004::ReadyComponents()
{
    /* Com_Shader */
    if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Shader_VtxMesh"), TEXT("Com_Shader"), reinterpret_cast<Component**>(&shaderCom))))
        return E_FAIL;

    // Model
    if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Model_EffectSphere"), TEXT("Com_Model"), reinterpret_cast<Component**>(&modelCom))))
        return E_FAIL;

    // Diffuse
    if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_Diffuse_EffectSphere1004"), TEXT("Com_Texture_Diffuse"), reinterpret_cast<Component**>(&diffuseTex))))
        return E_FAIL;

    // Noise
    if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_Noise_EffectSphere1004"), TEXT("Com_Texture_Noise"), reinterpret_cast<Component**>(&noiseTex))))
        return E_FAIL;

    return S_OK;
}

HRESULT EffectSphere1004::BindShaderResources()
{
    if (FAILED(transformCom->BindShaderResource(shaderCom, "g_WorldMatrix")))
        return E_FAIL;

    _float4x4 viewMatrix = gameInstance->GetTransformMatrixFloat4x4(CameraMatrices::DTS::D3DTS_VIEW);
    _float4x4 projMatrix = gameInstance->GetTransformMatrixFloat4x4(CameraMatrices::DTS::D3DTS_PROJ);

    if (FAILED(shaderCom->BindMatrix("g_ViewMatrix", &viewMatrix)))
        return E_FAIL;

    if (FAILED(shaderCom->BindMatrix("g_ProjMatrix", &projMatrix)))
        return E_FAIL;

    //if (FAILED(m_pTextureCom->BindShaderResource(m_pShaderCom, "g_DiffuseTexture")))
    //    return E_FAIL;

    // Diffuse, Noise
    {
        if (FAILED(diffuseTex->BindShaderResource(shaderCom, "g_DiffuseCustomTexture")))
            return E_FAIL;

        if (FAILED(noiseTex->BindShaderResource(shaderCom, "g_NoiseTexture")))
            return E_FAIL;
    }


    //if (FAILED(m_pGameInst->BindRTShaderResource(m_pShaderCom, "g_SceneDepthTexture", TEXT("SceneDepthTexture"))))
    //    return E_FAIL;

    if (FAILED(shaderCom->BindRawValue("g_MaxLifeTime", &maxLifeTime, sizeof _float)))
        return E_FAIL;

    if (FAILED(shaderCom->BindRawValue("g_CurLifeTime", &accLifeTime, sizeof _float)))
        return E_FAIL;


    return S_OK;
}

shared_ptr<EffectSphere1004> EffectSphere1004::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
    auto pInstance = make_shared<EffectSphere1004>(pDevice, pContext);

    if (FAILED(pInstance->InitializePrototype()))
    {
        SHOW_ERROR_MESSAGE("Failed to Created : CEffectSphere1004");
        return nullptr;
    }

    return pInstance;
}

shared_ptr<GameObject> EffectSphere1004::Clone(void* pArg)
{
    auto pInstance = make_shared<EffectSphere1004>(*this);

    if (FAILED(pInstance->Initialize(pArg)))
    {
        SHOW_ERROR_MESSAGE("Failed to Cloned : CEffectSphere1004");
        return nullptr;
    }

    return pInstance;
}

EffectSphere1004::~EffectSphere1004() = default;
