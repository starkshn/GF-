#include "pch.h"
#include "Shader.h"
#include "Texture.h"
#include "VIBufferRect.h"
#include "BackGround.h"
#include "GameInstance.h"

BackGround::BackGround(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    : 
    UIObject{ pDevice, pContext}
{
}

BackGround::BackGround(const BackGround& Prototype)
    :
    UIObject(Prototype)
{
    
}

HRESULT BackGround::InitializePrototype()
{
    return S_OK;
}

HRESULT BackGround::Initialize(void* pArg)
{
    //BACKGROUND_DESC* pDesc = static_cast<BACKGROUND_DESC*>(pArg);

    //// 사이즈 설정
    //pDesc->fSSizeX = g_iWinSizeX;
    //pDesc->fSSizeY = g_iWinSizeY;

    //// 중점 잡기
    //pDesc->fSX = (g_iWinSizeX * 0.5f);
    //pDesc->fSY = (g_iWinSizeY * 0.5f);

    if (FAILED(__super::Initialize(pArg)))
        return E_FAIL;
   
    if (FAILED(CreateComponents()))
        return E_FAIL;

    //// 스크린 상의 사이즈 설정
    sSizeX = g_iWinSizeX;
    sSizeY = g_iWinSizeY;

    // 스크린 상의 위치(중점) 설정
    sx = (g_iWinSizeX * 0.5f);
    sy = (g_iWinSizeY * 0.5f);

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

void BackGround::PriorityUpdate(_float fTimeDelta)
{

}

void BackGround::Update(_float fTimeDelta)
{

}

void BackGround::LateUpdate(_float fTimeDelta)
{
    if (IsActive())
        gameInstance->AddRenderObject(Renderer::RG_UI, this);
}

HRESULT BackGround::Render()
{
    if (IsActive())
    {
        if (FAILED(BindShaderResources()))
            return E_FAIL;

        // 어떤 pass를 사용할 것인지 설정해주고 IASetInputLayout을 설정
        shaderCom->ApplyPass(SpriteEffectsPass::Textured);

        // 이곳에서 IASet VertexBuffer, IndexBuffer, IASetTopology 셋팅을 한다.
        viBufferCom->BindBufferDesc();

        // DrawIndexed를 호출하여 VS가 동작하기 시작한다.
        viBufferCom->Render();
    }


    return S_OK;
}

HRESULT BackGround::CreateComponents()
{
    // Loader에서 원형객체들을 다 만들어 두었다. 컴포넌트 포함해서
    // 이제 원형으로 부터 사본을 만드는데 사본 초기화 함수 호출시 Ready_Components가 불려지며 아래 컴포넌트들을 Add_Component 함수로 추가한다.
    // 원형에다가 컴포넌트를 추가하는 방식이 아니다.

    // static_cast<CComponent**>가 불가한 이유
    // - m_pShader는 CShader*타입이다. 근데 CComponent**는 CComponent*에 대한 포인터를 가르키는 이중 포인터 타입인데 CChader*를 CComponent*로 형변환하는 것은 논리적인 형변환이라 가능하지만 CShader** -> CComponent**는 불가능하다.
    // - 일단 단일 레벨의 포인터에 대해서만 캐스팅을 지원하기도 하는데 CShader*가 CComponent*를 상속받고 있지 않기 때문에 이또한 논리적이지 않다. 따라서 강제 캐스팅을 지원하는 C++ 문법은 reinterpret_cast를 사용한다.
    // Com_Shader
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
        if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_Logo"), TEXT("Com_Texture"), reinterpret_cast<Component**>(&textureCom))))
            return E_FAIL;
    }

    return S_OK;
}

HRESULT BackGround::BindShaderResources()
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

shared_ptr<BackGround> BackGround::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
    auto pInst = make_shared<BackGround>(pDevice, pContext);

    if (FAILED(pInst->InitializePrototype()))
    {
        SHOW_ERROR_MESSAGE("Failed to Created : CBackGround");
        return nullptr;
    }

    return pInst;
}

shared_ptr<GameObject> BackGround::Clone(void* pArg)
{
    // 복사 생성자를 명시적으로 호출한다.
    auto pInst = make_shared<BackGround>(*this);

    if (FAILED(pInst->Initialize(pArg)))
    {
        SHOW_ERROR_MESSAGE("Failed to Cloned : CBackGround");
        return nullptr;
    }

    return pInst;
}

BackGround::~BackGround()
{

    shaderCom = nullptr;
    viBufferCom = nullptr;
    textureCom = nullptr;
}
