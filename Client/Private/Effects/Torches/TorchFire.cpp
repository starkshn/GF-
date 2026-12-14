#include "pch.h"
#include "GameControls.h"
#include "Shader.h"
#include "Texture.h"
#include "VIBufferRect.h"
#include "TorchFire.h"
#include "GameInstance.h"

TorchFire::TorchFire(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    Effect(pDevice, pContext)
{
}

TorchFire::TorchFire(const TorchFire& Prototype)
    :
    Effect(Prototype)
{
}

HRESULT TorchFire::InitializePrototype()
{
    return S_OK;
}

HRESULT TorchFire::Initialize(void* pArg)
{
    if (!pArg)
        return E_FAIL;

    TORCH_FIRE_DESC* pDesc = static_cast<TORCH_FIRE_DESC*>(pArg);
    noiseMax = pDesc->fNoiseMax;

    if (FAILED(__super::Initialize(pArg)))
        return E_FAIL;

    if (FAILED(ReadyComponents()))
        return E_FAIL;

    // Active();
    DeActive();

    transformCom->Scaling(5.f, 5.f, 5.f);

    return S_OK;
}

void TorchFire::PriorityUpdate(_float fTimeDelta)
{

}

void TorchFire::Update(_float fTimeDelta)
{
    if (IsActive())
    {
        // 빌보드 함수
        if (Client::torchBillboard)
            BillBoard();
        else
        {
            transformCom->SetTransformState(Transform::STATE_RIGHT, XMVectorSet(1.f, 0.f, 0.f, 0.f));
            transformCom->SetTransformState(Transform::STATE_UP, XMVectorSet(0.f, 1.f, 0.f, 0.f));
            transformCom->SetTransformState(Transform::STATE_LOOK, XMVectorSet(0.f, 0.f, 1.f, 0.f));
        }

        // m_fNoiseCur : 현재 노이즈 변화값
        // DeltaTime을 m_bReverse 여부에 따라 값을 누적하거나 감쇠합니다.
        // m_fNoiseCur가 m_fNoiseMax보다 크다면 m_bReverse를 반전시킵니다.
        if (!reverse)
            noiseCur += fTimeDelta;
        else
            noiseCur -= fTimeDelta;

        if (noiseCur > noiseMax)
            reverse == false ? reverse = true : reverse = false;
    }
}

void TorchFire::LateUpdate(_float fTimeDelta)
{
    if (IsActive())
        gameInstance->AddRenderObject(Renderer::RG_GLOW, this);
}

HRESULT TorchFire::Render()
{
    if (IsActive())
    {
        if (FAILED(BindShaderResources()))
            return E_FAIL;

        shaderCom->ApplyPass(SpriteEffectsPass::NoiseFlame);
        viBufferCom->BindBufferDesc();
        viBufferCom->Render();
    }

    return S_OK;
}

HRESULT TorchFire::ReadyComponents()
{
    if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Shader_VtxPosTex"), TEXT("Com_Shader"), reinterpret_cast<Component**>(&shaderCom))))
        return E_FAIL;
    if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_VIBuffer_Rect"), TEXT("Com_VIBuffer"), reinterpret_cast<Component**>(&viBufferCom))))
        return E_FAIL;
    if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_Effect_TorchFire"), TEXT("Com_Texture"), reinterpret_cast<Component**>(&textureCom))))
        return E_FAIL;
    if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_Effect_TorchFireNoise"), TEXT("Com_Texture_Noise"), reinterpret_cast<Component**>(&textureNoise))))
        return E_FAIL;
    
    return S_OK;
}

HRESULT TorchFire::BindShaderResources()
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
    if (FAILED(textureNoise->BindShaderResource(shaderCom, "g_TextureNoise")))
        return E_FAIL;
    if (FAILED(gameInstance->BindTextureToShader(shaderCom, "g_SceneDepthTexture", TEXT("SceneDepthTexture"))))
        return E_FAIL;
    if (FAILED(shaderCom->BindRawValue("g_fNoiseMaxTime", &noiseMax, sizeof _float)))
        return E_FAIL;
    if (FAILED(shaderCom->BindRawValue("g_fNoiseCurTime", &noiseCur, sizeof _float)))
        return E_FAIL;

    return S_OK;
}

shared_ptr<TorchFire> TorchFire::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
    auto pInstance = make_shared<TorchFire>(pDevice, pContext);

    if (FAILED(pInstance->InitializePrototype()))
    {
        SHOW_ERROR_MESSAGE("Failed to Created : CTorchFire");
        return nullptr;
    }

    return pInstance;
}

shared_ptr<GameObject> TorchFire::Clone(void* pArg)
{
    auto pInstance = make_shared<TorchFire>(*this);

    if (FAILED(pInstance->Initialize(pArg)))
    {
        SHOW_ERROR_MESSAGE("Failed to Cloned : CTorchFire");
        return nullptr;
    }

    return pInstance;
}

TorchFire::~TorchFire()
{

    textureNoise = nullptr;
}
