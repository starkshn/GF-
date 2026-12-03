#include "pch.h"
#include "PiercingSwingTrail.h"
#include "GameInstance.h"
#include "GameObject.h"
#include "PartObject.h"

PiercingSwingTrail::PiercingSwingTrail(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    EffectTrail(pDevice, pContext)
{
}

PiercingSwingTrail::PiercingSwingTrail(const PiercingSwingTrail& Prototype)
    :
    EffectTrail(Prototype)
{
}

HRESULT PiercingSwingTrail::InitializePrototype()
{
    return S_OK;
}

HRESULT PiercingSwingTrail::Initialize(void* pArg)
{
    if (FAILED(__super::Initialize(pArg)))
        return E_FAIL;

    if (FAILED(ReadyComponents()))
        return E_FAIL;

    return S_OK;
}

void PiercingSwingTrail::PriorityUpdate(_float fTimeDelta)
{

}

void PiercingSwingTrail::Update(_float fTimeDelta)
{
    if (IsActive())
    {
        __super::Update(fTimeDelta);

        if (owner)
        {
            if (PartObject* pPartObj = dynamic_cast<PartObject*>(owner))
            {
                _matrix MyWorld = transformCom->GetWorldMatrix();
                _matrix WorldMatrix = pPartObj->GetSocketWorldMatrix();
                viBufferTrailCom->AddVertices(WorldMatrix, fTimeDelta);
            }
            else if (GameObject* pObj = dynamic_cast<GameObject*>(owner))
            {

            }
        }

        if (!IsActive())
        {
            viBufferTrailCom->ResetTrailBuffers();
            owner = nullptr;
        }
    }
}

void PiercingSwingTrail::LateUpdate(_float fTimeDelta)
{
    if (IsActive())
        gameInstance->AddRenderObject(Renderer::RG_GLOW, this);
}

HRESULT PiercingSwingTrail::Render()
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

HRESULT PiercingSwingTrail::ReadyComponents()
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
    if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_PiercingSwingTrail"), TEXT("Com_Texture"), reinterpret_cast<Component**>(&textureCom))))
        return E_FAIL;

    return S_OK;
}

HRESULT PiercingSwingTrail::BindShaderResources()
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

PiercingSwingTrail* PiercingSwingTrail::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
    PiercingSwingTrail* pInstance = new PiercingSwingTrail(pDevice, pContext);

    if (FAILED(pInstance->InitializePrototype()))
    {
        SHOW_ERROR_MESSAGE("Failed to Created : CPiercingSwingTrail");
        SafeRelease(pInstance);
    }

    return pInstance;
}

GameObject* PiercingSwingTrail::Clone(void* pArg)
{
    PiercingSwingTrail* pInstance = new PiercingSwingTrail(*this);

    if (FAILED(pInstance->Initialize(pArg)))
    {
        SHOW_ERROR_MESSAGE("Failed to Cloned : CPiercingSwingTrail");
        SafeRelease(pInstance);
    }

    return pInstance;
}

void PiercingSwingTrail::Free()
{
    __super::Free();
}
