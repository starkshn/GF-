#include "pch.h"
#include "Shader.h"
#include "Texture.h"
#include "BossEyeTrail.h"
#include "GameInstance.h"
#include "GameObject.h"
#include "PartObject.h"

BossEyeTrail::BossEyeTrail(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    EffectTrail(pDevice, pContext)
{

}

BossEyeTrail::BossEyeTrail(const BossEyeTrail& Prototype)
    :
    EffectTrail(Prototype)
{

}

HRESULT BossEyeTrail::InitializePrototype()
{
    return S_OK;
}

HRESULT BossEyeTrail::Initialize(void* pArg)
{
    if (FAILED(__super::Initialize(pArg)))
        return E_FAIL;

    if (FAILED(ReadyComponents()))
        return E_FAIL;

    return S_OK;
}

void BossEyeTrail::PriorityUpdate(_float fTimeDelta)
{

}

void BossEyeTrail::Update(_float fTimeDelta)
{
    auto activeOwner = GetOwner();
    if (IsActive())
    {
        __super::Update(fTimeDelta);

        if (activeOwner)
        {
            if (PartObject* pPartObj = dynamic_cast<PartObject*>(activeOwner.get()))
            {
                _matrix MyWorld = transformCom->GetWorldMatrix();
                _matrix WorldMatrix = pPartObj->GetSocketWorldMatrix();
                viBufferTrailCom->AddVertices(MyWorld * WorldMatrix, fTimeDelta);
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

void BossEyeTrail::LateUpdate(_float fTimeDelta)
{
    if (IsActive())
        gameInstance->AddRenderObject(Renderer::RG_BLEND, this);
}

HRESULT BossEyeTrail::Render()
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

HRESULT BossEyeTrail::ReadyComponents()
{
    /* Com_Shader */
    if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Shader_VtxPosTex_Time"), TEXT("Com_Shader"), reinterpret_cast<Component**>(&shaderCom))))
        return E_FAIL;

    VIBufferTrail::TRAIL_DESC Desc = {};
    Desc.fTrailLength = 1.f;    // 
    Desc.iNumMaxVertices = 1000; // 길이 (많을 수록 길어짐)
    Desc.fOffset = 0.5f;
    Desc.fLifeTime = 0.5f;

    if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_VIBuffer_Trail"), TEXT("Com_VIBuffer"), reinterpret_cast<Component**>(&viBufferTrailCom), &Desc)))
        return E_FAIL;

    /* Com_Texture */
    if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_BossEye"), TEXT("Com_Texture"), reinterpret_cast<Component**>(&textureCom))))
        return E_FAIL;

    return S_OK;
}

HRESULT BossEyeTrail::BindShaderResources()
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

shared_ptr<BossEyeTrail> BossEyeTrail::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
    auto pInstance = make_shared<BossEyeTrail>(pDevice, pContext);

    if (FAILED(pInstance->InitializePrototype()))
    {
        SHOW_ERROR_MESSAGE("Failed to Created : CBossEyeTrail");
        return nullptr;
    }

    return pInstance;
}

shared_ptr<GameObject> BossEyeTrail::Clone(void* pArg)
{
    auto pInstance = make_shared<BossEyeTrail>(*this);

    if (FAILED(pInstance->Initialize(pArg)))
    {
        SHOW_ERROR_MESSAGE("Failed to Cloned : CBossEyeTrail");
        return nullptr;
    }

    return pInstance;
}

BossEyeTrail::~BossEyeTrail() = default;
