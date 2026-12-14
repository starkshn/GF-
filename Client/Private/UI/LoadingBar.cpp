#include "pch.h"
#include "Shader.h"
#include "Texture.h"
#include "VIBufferRect.h"
#include "LoadingBar.h"
#include "GameInstance.h"

LoadingBar::LoadingBar(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    UIObject{ pDevice, pContext }
{
}

LoadingBar::LoadingBar(const LoadingBar& Prototype)
    :
    UIObject(Prototype)
{

}

HRESULT LoadingBar::InitializePrototype()
{
    return S_OK;
}

HRESULT LoadingBar::Initialize(void* pArg)
{
    if (FAILED(__super::Initialize(pArg)))
        return E_FAIL;

    if (FAILED(CreateComponents()))
        return E_FAIL;

    //// 스크린 상의 사이즈 설정
    sSizeX = 800.f;
    sSizeY = 30.f;

    // 스크린 상의 위치(중점) 설정
    sx = (g_iWinSizeX * 0.5f);
    sy = (g_iWinSizeY * 0.5f) + 300.f;

    _uint iNumViewPorts = 1;
    D3D11_VIEWPORT ViewportDesc = {};
    deviceContext->RSGetViewports(&iNumViewPorts, &ViewportDesc);

    // 직교 투영을 위한 뷰 행렬을 만들어준다.
    XMStoreFloat4x4(&viewMatrix, XMMatrixIdentity());
    XMStoreFloat4x4(&projMatrix, XMMatrixOrthographicLH(ViewportDesc.Width, ViewportDesc.Height, 0.f, 1.f));

    transformCom->Scaling(sSizeX, sSizeY, 1.f);
    transformCom->SetTransformState(Transform::STATE_POS, XMVectorSet(sx - ViewportDesc.Width * 0.5f, -sy + ViewportDesc.Height * 0.5f, 0.f, 1.f));

    return S_OK;
}

void LoadingBar::PriorityUpdate(_float fTimeDelta)
{

}

void LoadingBar::Update(_float fTimeDelta)
{

}

void LoadingBar::LateUpdate(_float fTimeDelta)
{
    if (IsActive())
        gameInstance->AddRenderObject(Renderer::RG_UI, this);
}

HRESULT LoadingBar::Render()
{
    if (IsActive())
    {
        if (FAILED(BindShaderResources()))
            return E_FAIL;

        shaderCom->ApplyPass(SpriteEffectsPass::Textured);
        viBufferCom->BindBufferDesc();
        viBufferCom->Render();
    }

    return S_OK;
}

HRESULT LoadingBar::CreateComponents()
{
    {
        if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Shader_VtxPosTex"), TEXT("Com_Shader"), reinterpret_cast<Component**>(&shaderCom))))
            return E_FAIL;
    }

    // Com_VIBuffer
    {
        if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_VIBuffer_Rect"), TEXT("Com_VIBuffer"), reinterpret_cast<Component**>(&viBufferCom))))
            return E_FAIL;
    }

    // Com_Texture
    {
        if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_LoadingBG"), TEXT("Com_Texture"), reinterpret_cast<Component**>(&textureCom))))
            return E_FAIL;
    }

    return S_OK;
}

HRESULT LoadingBar::BindShaderResources()
{
    if (FAILED(transformCom->BindShaderResource(shaderCom, "g_WorldMatrix")))
        return E_FAIL;

    if (FAILED(shaderCom->BindMatrix("g_ViewMatrix", &viewMatrix)))
        return E_FAIL;

    if (FAILED(shaderCom->BindMatrix("g_ProjMatrix", &projMatrix)))
        return E_FAIL;

    if (FAILED(textureCom->BindShaderResource(shaderCom, "g_Texture", 0)))
        return E_FAIL;

    return S_OK;
}

shared_ptr<LoadingBar> LoadingBar::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
    auto pInst = make_shared<LoadingBar>(pDevice, pContext);

    if (FAILED(pInst->InitializePrototype()))
    {
        SHOW_ERROR_MESSAGE("Failed to Created : CLoadingBar");
        return nullptr;
    }

    return pInst;
}

shared_ptr<GameObject> LoadingBar::Clone(void* pArg)
{
    // 복사 생성자를 명시적으로 호출한다.
    auto pInst = make_shared<LoadingBar>(*this);

    if (FAILED(pInst->Initialize(pArg)))
    {
        SHOW_ERROR_MESSAGE("Failed to Cloned : CLoadingBar");
        return nullptr;
    }

    return pInst;
}

LoadingBar::~LoadingBar()
{

    shaderCom = nullptr;
    viBufferCom = nullptr;
    textureCom = nullptr;
}
