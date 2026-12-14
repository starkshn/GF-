#include "pch.h"
#include "Shader.h"
#include "Texture.h"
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

    viBufferTrailCom->SetLocalPositions(_float3(-0.85f, 0.55f, -0.60f), _float3(0.25f, 0.80f, 13.40f));
    return S_OK;
}

void PiercingSwingTrail::PriorityUpdate(_float fTimeDelta)
{

}

void PiercingSwingTrail::Update(_float fTimeDelta)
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
                if (alphaOnlyTrail)
                {
                    viBufferTrailCom->TrimExpiredSamples();
                    viewZ = XMVectorGetZ(XMVector3TransformCoord(WorldMatrix.r[3], gameInstance->GetTransformMatrix(CameraMatrices::D3DTS_VIEW)));
                }
                viBufferTrailCom->AddVertices(WorldMatrix, fTimeDelta);
            }
            else if (GameObject* pObj = dynamic_cast<GameObject*>(activeOwner.get()))
            {

            }
        }

        if (!IsActive())
        {
            viBufferTrailCom->ResetTrailBuffers();
            SetOwner(nullptr);
            ResetRef(activeOwner);
        }
    }
}

void PiercingSwingTrail::LateUpdate(_float fTimeDelta)
{
    if (IsActive())
        gameInstance->AddRenderObject(alphaOnlyTrail ? Renderer::RG_BLEND : Renderer::RG_GLOW, this);
}

HRESULT PiercingSwingTrail::Render()
{
    if (IsActive())
    {
        if (FAILED(BindShaderResources()))
            return E_FAIL;

        if (FAILED(shaderCom->ApplyPass(alphaOnlyTrail ? TimedTrailPass::AlphaOnly : TimedTrailPass::Default)))
            return E_FAIL;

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
    Desc.useBezier = true;
    Desc.fOffset = 5.f;
    Desc.fLifeTime = 0.30f;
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

    if (FAILED(BindTrailTexture()))
        return E_FAIL;

    if (FAILED(gameInstance->BindTextureToShader(shaderCom, "g_SceneDepthTexture", TEXT("SceneDepthTexture"))))
        return E_FAIL;

    if (FAILED(shaderCom->BindRawValue("g_MaxLifeTime", &maxLifeTime, sizeof _float)))
        return E_FAIL;

    if (FAILED(shaderCom->BindRawValue("g_CurLifeTime", &accLifeTime, sizeof _float)))
        return E_FAIL;


    return S_OK;
}

shared_ptr<PiercingSwingTrail> PiercingSwingTrail::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
    auto pInstance = make_shared<PiercingSwingTrail>(pDevice, pContext);

    if (FAILED(pInstance->InitializePrototype()))
    {
        SHOW_ERROR_MESSAGE("Failed to Created : CPiercingSwingTrail");
        return nullptr;
    }

    return pInstance;
}

shared_ptr<GameObject> PiercingSwingTrail::Clone(void* pArg)
{
    auto pInstance = make_shared<PiercingSwingTrail>(*this);

    if (FAILED(pInstance->Initialize(pArg)))
    {
        SHOW_ERROR_MESSAGE("Failed to Cloned : CPiercingSwingTrail");
        return nullptr;
    }

    return pInstance;
}

PiercingSwingTrail::~PiercingSwingTrail() = default;
