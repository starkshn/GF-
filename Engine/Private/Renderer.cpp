#include "Renderer.h"
#include "GameObject.h"
#include "GameInstance.h"
#include "Level.h"
#include "AlphaObject.h"
#include "Shadow.h"

Renderer::Renderer(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    : 
    device(pDevice),
    deviceContext(pContext),
    gameInstance(GameInstance::GetInstance())
{
    SafeAddRef(device);
    SafeAddRef(deviceContext);
    SafeAddRef(gameInstance);
}

HRESULT Renderer::Initialize()
{
    // 뷰포트 정보를 가져온다.
    _uint iNumViewPorts = 1;
    D3D11_VIEWPORT ViewPortDesc = {};
    deviceContext->RSGetViewports(&iNumViewPorts, &ViewPortDesc);

    viewportWidth =  (_uint)ViewPortDesc.Width;
    viewportHeight = (_uint)ViewPortDesc.Height;
    
    if (FAILED(CreateTextures()))
        return E_FAIL;

    if (FAILED(ConfigureRenderTargetGroups()))
        return E_FAIL;

    shader = Shader::Create(device, deviceContext, TEXT("../../EngineSDK/hlsl/DeferredRendering.hlsl"), VTX_POSTEX::Elements, VTX_POSTEX::iNumElements);
    if (nullptr == shader)
        return E_FAIL;

    viBuffer = VIBufferRect::Create(device, deviceContext);
    if (nullptr == viBuffer)
        return E_FAIL;

    // ShadeRenderTarget을 위해 월드 행렬 저장
    // - 스케일만 조절하면 위치는 상관없다? 241125 수업 중
    XMStoreFloat4x4(&worldMatrix, XMMatrixScaling(ViewPortDesc.Width, ViewPortDesc.Height, 1.f));
    XMStoreFloat4x4(&viewMatrix, XMMatrixIdentity());
    XMStoreFloat4x4(&projMatrix, XMMatrixOrthographicLH(ViewPortDesc.Width, ViewPortDesc.Height, 0.f, 1.f));


#ifdef _DEBUG

    _float Y = ViewPortDesc.Height;
    // m_pGameInst->ReadyRTVDebug(TEXT("DiffuseTexture"), 50.f, Y, 100.f, 100.f);
    // m_pGameInst->ReadyRTVDebug(TEXT("NormalTexture"), 150.f, Y, 100.f, 100.f);
    // m_pGameInst->ReadyRTVDebug(TEXT("DiffuseLightTexture"), 250.f, Y, 100.f, 100.f);
    // m_pGameInst->ReadyRTVDebug(TEXT("SpecularLightTexture"), 350.f, Y, 100.f, 100.f);
    // m_pGameInst->ReadyRTVDebug(TEXT("WorldPositionTexture"), 450.f, Y, 100.f, 100.f);
    // m_pGameInst->ReadyRTVDebug(TEXT("TargetHeight"), 550.f, Y, 100.f, 100.f);
    // m_pGameInst->ReadyRTVDebug(TEXT("ShadowDepthTexture"), 650.f, Y, 100.f, 100.f);

    // m_pGameInst->ReadyRTVDebug(TEXT("GlowSourceTexture"), 150.f, Y -150.f, 300.f, 300.f);
    // m_pGameInst->ReadyRTVDebug(TEXT("GlowResultTexture"), 150.f, Y - 450.f, 300.f, 300.f);


    // m_pGameInst->ReadyRTVDebug(TEXT("GlowDownsampleTexture"), 350.f, Y - 50.f, 100.f, 100.f);
    // m_pGameInst->ReadyRTVDebug(TEXT("GlowBlurHorizontalTexture"), 450.f, Y - 150.f, 300.f, 300.f);
    // m_pGameInst->ReadyRTVDebug(TEXT("GlowBlurVerticalTexture"), 550.f, Y - 50.f, 100.f, 100.f);


    // m_pGameInst->ReadyRTVDebug(TEXT("DistortionTexture"), 150.f, Y - 150.f, 300.f, 300.f);

    // m_pGameInst->ReadyRTVDebug(TEXT("DistortionTexture"), 150.f, Y - 150.f, 300.f, 300.f);

    // 외곽선
    // m_pGameInst->ReadyRTVDebug(TEXT("OutlineTexture"), 150.f, Y - 100.f, 300.f, 300.f);
    // m_pGameInst->ReadyRTVDebug(TEXT("OutlineMaskTexture"), 450.f, Y - 100.f, 300.f, 300.f);

   /* m_pGameInst->ReadyRTVDebug(TEXT("SceneColorTexture"), 150.f, Y - 150.f, 300.f, 300.f);
    m_pGameInst->ReadyRTVDebug(TEXT("DiffuseLightTexture"), 150.f, Y - 450.f, 300.f, 300.f);*/

#endif

    return S_OK;
}

HRESULT Renderer::CreateTextures()
{
    if (FAILED(CreateSurfaceDataTextures()))
        return E_FAIL;

    if (FAILED(CreateLightingTextures()))
        return E_FAIL;

    if (FAILED(CreateShadowTextures()))
        return E_FAIL;

    if (FAILED(CreateOutlineTextures()))
        return E_FAIL;

    if (FAILED(CreateGlowTextures()))
        return E_FAIL;

    if (FAILED(CreateDistortionTextures()))
        return E_FAIL;

    if (FAILED(CreateSceneBlurTextures()))
        return E_FAIL;

    if (FAILED(CreateDepthStencilTextures()))
        return E_FAIL;

    return S_OK;
}

HRESULT Renderer::CreateSurfaceDataTextures()
{
    if (FAILED(gameInstance->CreateTexture(TEXT("DiffuseTexture"), viewportWidth, viewportHeight, DXGI_FORMAT_B8G8R8A8_UNORM, _float4(0.f, 0.f, 0.f, 0.f))))
        return E_FAIL;

    if (FAILED(gameInstance->CreateTexture(TEXT("NormalTexture"), viewportWidth, viewportHeight, DXGI_FORMAT_R16G16B16A16_UNORM, _float4(0.f, 0.f, 0.f, 1.f))))
        return E_FAIL;

    if (FAILED(gameInstance->CreateTexture(TEXT("SceneDepthTexture"), viewportWidth, viewportHeight, DXGI_FORMAT_R32G32B32A32_FLOAT, _float4(0.f, 1.f, 0.f, 1.f))))
        return E_FAIL;

    if (FAILED(gameInstance->CreateTexture(TEXT("WorldPositionTexture"), viewportWidth, viewportHeight, DXGI_FORMAT_R32G32B32A32_FLOAT, _float4(0.f, 0.f, 0.f, 0.f))))
        return E_FAIL;

    if (FAILED(gameInstance->CreateTexture(TEXT("OutlineMaskTexture"), viewportWidth, viewportHeight, DXGI_FORMAT_R32G32B32A32_FLOAT, _float4(0.f, 0.f, 0.f, 0.f))))
        return E_FAIL;

    return S_OK;
}

HRESULT Renderer::CreateLightingTextures()
{
    if (FAILED(gameInstance->CreateTexture(TEXT("DiffuseLightTexture"), viewportWidth, viewportHeight, DXGI_FORMAT_R16G16B16A16_UNORM, _float4(0.f, 0.f, 0.f, 1.f))))
        return E_FAIL;

    if (FAILED(gameInstance->CreateTexture(TEXT("SpecularLightTexture"), viewportWidth, viewportHeight, DXGI_FORMAT_R16G16B16A16_UNORM, _float4(0.f, 0.f, 0.f, 1.f))))
        return E_FAIL;

    return S_OK;
}

HRESULT Renderer::CreateShadowTextures()
{
    if (FAILED(gameInstance->CreateTexture(TEXT("ShadowDepthTexture"), g_iMaxWidth, g_iMaxHeight, DXGI_FORMAT_R32G32B32A32_FLOAT, _float4(1.f, 1.f, 1.f, 1.f))))
        return E_FAIL;

    return S_OK;
}

HRESULT Renderer::CreateOutlineTextures()
{
    if (FAILED(gameInstance->CreateTexture(TEXT("OutlineTexture"), viewportWidth, viewportHeight, DXGI_FORMAT_R8G8B8A8_UNORM, _float4(0.f, 0.f, 0.f, 0.f))))
        return E_FAIL;

    return S_OK;
}

HRESULT Renderer::CreateGlowTextures()
{
    if (FAILED(gameInstance->CreateTexture(TEXT("GlowSourceTexture"), viewportWidth, viewportHeight, DXGI_FORMAT_R8G8B8A8_UNORM, _float4(0.f, 0.f, 0.f, 0.f))))
        return E_FAIL;

    if (FAILED(gameInstance->CreateTexture(TEXT("GlowDownsampleTexture"), (viewportWidth / 2), (viewportHeight / 2), DXGI_FORMAT_R8G8B8A8_UNORM, _float4(0.f, 0.f, 0.f, 0.f))))
        return E_FAIL;

    if (FAILED(gameInstance->CreateTexture(TEXT("GlowBlurHorizontalTexture"), (viewportWidth / 2), (viewportHeight / 2), DXGI_FORMAT_R8G8B8A8_UNORM, _float4(0.f, 0.f, 0.f, 0.f))))
        return E_FAIL;

    if (FAILED(gameInstance->CreateTexture(TEXT("GlowBlurVerticalTexture"), (viewportWidth / 2), (viewportHeight / 2), DXGI_FORMAT_R8G8B8A8_UNORM, _float4(0.f, 0.f, 0.f, 0.f))))
        return E_FAIL;

    if (FAILED(gameInstance->CreateTexture(TEXT("GlowResultTexture"), viewportWidth, viewportHeight, DXGI_FORMAT_R8G8B8A8_UNORM, _float4(0.f, 0.f, 0.f, 0.f))))
        return E_FAIL;

    return S_OK;
}

HRESULT Renderer::CreateDistortionTextures()
{
    if (FAILED(gameInstance->CreateTexture(TEXT("DistortionTexture"), viewportWidth, viewportHeight, DXGI_FORMAT_R8G8B8A8_UNORM, _float4(0.f, 0.f, 0.f, 0.f))))
        return E_FAIL;

    return S_OK;
}

HRESULT Renderer::CreateSceneBlurTextures()
{
    if (FAILED(gameInstance->CreateTexture(TEXT("SceneColorTexture"), viewportWidth, viewportHeight, DXGI_FORMAT_R8G8B8A8_UNORM, _float4(1.f, 1.f, 1.f, 1.f))))
        return E_FAIL;

    if (FAILED(gameInstance->CreateTexture(TEXT("SceneBlurHorizontalTexture"), viewportWidth, viewportHeight, DXGI_FORMAT_R8G8B8A8_UNORM, _float4(1.f, 1.f, 1.f, 1.f))))
        return E_FAIL;

    return S_OK;
}

HRESULT Renderer::ConfigureRenderTargetGroups()
{
    if (FAILED(gameInstance->AddRenderTargetToGroup(TEXT("SurfaceDataTargets"), TEXT("DiffuseTexture"))))
        return E_FAIL;

    if (FAILED(gameInstance->AddRenderTargetToGroup(TEXT("SurfaceDataTargets"), TEXT("NormalTexture"))))
        return E_FAIL;

    if (FAILED(gameInstance->AddRenderTargetToGroup(TEXT("SurfaceDataTargets"), TEXT("SceneDepthTexture"))))
        return E_FAIL;

    if (FAILED(gameInstance->AddRenderTargetToGroup(TEXT("SurfaceDataTargets"), TEXT("WorldPositionTexture"))))
        return E_FAIL;

    if (FAILED(gameInstance->AddRenderTargetToGroup(TEXT("SurfaceDataTargets"), TEXT("OutlineMaskTexture"))))
        return E_FAIL;

    if (FAILED(gameInstance->AddRenderTargetToGroup(TEXT("LightingTargets"), TEXT("DiffuseLightTexture"))))
        return E_FAIL;

    if (FAILED(gameInstance->AddRenderTargetToGroup(TEXT("LightingTargets"), TEXT("SpecularLightTexture"))))
        return E_FAIL;

    if (FAILED(gameInstance->AddRenderTargetToGroup(TEXT("ShadowTargets"), TEXT("ShadowDepthTexture"))))
        return E_FAIL;

    if (FAILED(gameInstance->AddRenderTargetToGroup(TEXT("SceneColorTargets"), TEXT("SceneColorTexture"))))
        return E_FAIL;

    if (FAILED(gameInstance->AddRenderTargetToGroup(TEXT("SceneBlurHorizontalTargets"), TEXT("SceneBlurHorizontalTexture"))))
        return E_FAIL;

    if (FAILED(gameInstance->AddRenderTargetToGroup(TEXT("GlowSourceTargets"), TEXT("GlowSourceTexture"))))
        return E_FAIL;

    if (FAILED(gameInstance->AddRenderTargetToGroup(TEXT("GlowDownsampleTargets"), TEXT("GlowDownsampleTexture"))))
        return E_FAIL;

    if (FAILED(gameInstance->AddRenderTargetToGroup(TEXT("GlowHorizontalTargets"), TEXT("GlowBlurHorizontalTexture"))))
        return E_FAIL;

    if (FAILED(gameInstance->AddRenderTargetToGroup(TEXT("GlowVerticalTargets"), TEXT("GlowBlurVerticalTexture"))))
        return E_FAIL;

    if (FAILED(gameInstance->AddRenderTargetToGroup(TEXT("GlowResultTargets"), TEXT("GlowResultTexture"))))
        return E_FAIL;

    if (FAILED(gameInstance->AddRenderTargetToGroup(TEXT("DistortionTargets"), TEXT("DistortionTexture"))))
        return E_FAIL;

    if (FAILED(gameInstance->AddRenderTargetToGroup(TEXT("OutlineTargets"), TEXT("OutlineTexture"))))
        return E_FAIL;

    return S_OK;
}

HRESULT Renderer::CreateDepthStencilTextures()
{
    if (FAILED(CreateDepthStencilBuffer(viewportWidth / 2, viewportHeight / 2, glowDepthStencilView)))
        return E_FAIL;

    if (FAILED(CreateDepthStencilBuffer(g_iMaxWidth, g_iMaxHeight)))
        return E_FAIL;

    return S_OK;
}

HRESULT Renderer::AddRenderObject(RENDER_GROUP eRenderGroup, GameObject* pRenderObject)
{
    if (_uint(eRenderGroup) >= _uint(RG_END) || nullptr == pRenderObject)
        return E_FAIL;

    renderObjects[_uint(eRenderGroup)].push_back(pRenderObject);
    
    SafeAddRef(pRenderObject);
    
    return S_OK;
}

HRESULT Renderer::DrawRenderObject()
{
    ID3D11ShaderResourceView* emptyResources[D3D11_COMMONSHADER_INPUT_RESOURCE_SLOT_COUNT] = {};
    deviceContext->PSSetShaderResources(0, D3D11_COMMONSHADER_INPUT_RESOURCE_SLOT_COUNT, emptyResources);

    if (FAILED(RenderPriority()))
        return E_FAIL;

    //if (FAILED(RenderHeight()))
    //    return E_FAIL;

    if (FAILED(RenderShadow()))
        return E_FAIL;

    if (FAILED(RenderSurfaceData()))
        return E_FAIL;

    // NonBlend의 렌더가 끝나야 NormalRTV의 값이 기록이 되어 있기때문에 이때 호출한다.
    // 아래 함수가 호출되고 나면 빛연산을 수행한 뒤, DiffuseLightTexture, SpecularLightTexture에 값을 기록한 상태가 끝난다.
    if (FAILED(RenderLights()))
        return E_FAIL;

    if (FAILED(RenderOutline()))
        return E_FAIL;

    // Produce effect textures before the final composite reads them.
    if (FAILED(RenderGlow()))
        return E_FAIL;

    if (FAILED(RenderDistortion()))
        return E_FAIL;



    // RenderFinal(수업 기준과 같다)
    if (FAILED(RenderScene()))
        return E_FAIL;

    if (FAILED(RenderNonLight()))
        return E_FAIL;

    if (FAILED(RenderBlend()))
        return E_FAIL;

    if (FAILED(RenderUI()))
        return E_FAIL;



#ifdef _DEBUG

    if (FAILED(RenderRTVDebug()))
        return E_FAIL;

#endif

    return S_OK;
}

HRESULT Renderer::RenderPriority()
{
    // 241206
    // - 스카이 박스도 Blur 대상이기 때문에 SceneColorTexture에 그리도록 한다.
   /* if (FAILED(m_pGameInst->BeginMRT(TEXT("SceneColorTargets"))))
        return E_FAIL;*/

    for (auto& pRenderObj : renderObjects[RG_PRIORITY])
    {
        if (nullptr != pRenderObj)
            pRenderObj->Render();

        SafeRelease(pRenderObj);
    }

    renderObjects[RG_PRIORITY].clear();

    //if (FAILED(m_pGameInst->EndMRT()))
    //    return E_FAIL;

    return S_OK;
}

HRESULT Renderer::RenderHeight()
{
    if (FAILED(gameInstance->BeginRenderTargetGroup(TEXT("MRTHeight"), shadowDepthStencilView)))
        return E_FAIL;

    if (FAILED(SetUpViewPort(g_iMaxWidth, g_iMaxHeight)))
        return E_FAIL;

    for (auto& pRenderObject : renderObjects[RG_HEIGHT])
    {
        if (nullptr != pRenderObject)
            pRenderObject->RenderHeight();

        SafeRelease(pRenderObject);
    }
    renderObjects[RG_HEIGHT].clear();


    if (FAILED(gameInstance->EndRenderTargetGroup()))
        return E_FAIL;

    if (FAILED(SetUpViewPort(viewportWidth, viewportHeight)))
        return E_FAIL;

    return S_OK;
}

HRESULT Renderer::RenderShadow()
{
    if (FAILED(gameInstance->BeginRenderTargetGroup(TEXT("ShadowTargets"), shadowDepthStencilView)))
        return E_FAIL;

    if (FAILED(SetUpViewPort(g_iMaxWidth, g_iMaxHeight)))
        return E_FAIL;

    for (auto& pRenderObj : renderObjects[RG_SHADOW])
    {
        if (nullptr != pRenderObj)
            pRenderObj->RenderShadow();

        SafeRelease(pRenderObj);
    }
    renderObjects[RG_SHADOW].clear();

    
    if (FAILED(gameInstance->EndRenderTargetGroup()))
        return E_FAIL;

    if (FAILED(SetUpViewPort(viewportWidth, viewportHeight)))
        return E_FAIL;

    return S_OK;
}

HRESULT Renderer::RenderSurfaceData()
{
    /* Diffuse + vNormal */
    // 241119 이제 이곳에서 뭔가를 해야한다.


    /* 이 그룹에서 그려지는 객체들은 빛 연산이 필요하다. */
    /* 객체들을 마다 수행한다(x), 후처리로 한번(해상도픽셀갯수만큼)에 수행한다. */
    /* 후처리로 빛연산을 수행하기위해 어떤 데이터가 필요한가?! */
    /* 명암만 계산한다라과 가정한다면 Normal정보가 필요하다.(후처리로 명암연산이 가능) */
    /* 색상을 입혀서 그려주기위해 Diffuse정보도 필요했다. */

    if (FAILED(gameInstance->BeginRenderTargetGroup(TEXT("SurfaceDataTargets")))) 
        return E_FAIL;

    for (auto& pRenderObj : renderObjects[RG_NONBLEND])
    {
        if (nullptr != pRenderObj)
            pRenderObj->Render();

        SafeRelease(pRenderObj);
    }
    renderObjects[RG_NONBLEND].clear();

    for (auto& pRenderObj : renderObjects[RG_NONPICKING])
    {
        if (nullptr != pRenderObj)
            pRenderObj->Render();

        SafeRelease(pRenderObj);
    }
    renderObjects[RG_NONPICKING].clear();

    if (FAILED(gameInstance->EndRenderTargetGroup())) 
        return E_FAIL;

    return S_OK;
}

HRESULT Renderer::RenderLights()
{
    if (FAILED(gameInstance->BeginRenderTargetGroup(TEXT("LightingTargets"))))
        return E_FAIL;

    // 행렬들을 바인딩한다.
    shader->BindMatrix("g_WorldMatrix", &worldMatrix);
    shader->BindMatrix("g_ViewMatrix", &viewMatrix);
    shader->BindMatrix("g_ProjMatrix", &projMatrix);
    

    // 뷰스페이스 변환 행렬의 역행렬, 원근 투영 변환 행렬의 역행렬을 바인딩한다. (241128)
    {
        _float4x4 ViewInv = gameInstance->GetTransformMatrixFloat4x4Inverse(PipeLine::D3DTS_VIEW);
        shader->BindMatrix("g_ViewMatrixInv", &ViewInv);

        _float4x4 ProjInv = gameInstance->GetTransformMatrixFloat4x4Inverse(PipeLine::D3DTS_PROJ);
        shader->BindMatrix("g_ProjMatrixInv", &ProjInv);
    }


    shader->BindRawValue("g_vCamPosition", gameInstance->GetCameraPosition(), sizeof _float4);

    if (FAILED(gameInstance->BindTextureToShader(shader, "g_NormalTexture", TEXT("NormalTexture"))))
        return E_FAIL;

    // 깊이기록을 한 DepthTexture 바인딩
    if (FAILED(gameInstance->BindTextureToShader(shader, "g_SceneDepthTexture", TEXT("SceneDepthTexture"))))
        return E_FAIL;

    viBuffer->BindBufferDesc();

    // LightManager에 현재 자신의 Shader, VIBuffer를 넘겨준다.
    if (FAILED(gameInstance->RenderLights(shader, viBuffer)))
        return E_FAIL;

    if (FAILED(gameInstance->EndRenderTargetGroup()))
        return E_FAIL;
    
    return S_OK;
}

// Render Final
HRESULT Renderer::RenderScene()
{
    if (FAILED(CombineScene()))
        return E_FAIL;

    if (!adjustBlur)
        return S_OK;

    if (FAILED(BlurSceneHorizontal()))
        return E_FAIL;

    if (FAILED(BlurSceneVertical()))
        return E_FAIL;

    return S_OK;
}

HRESULT Renderer::CombineScene()
{
    _int distortionFlag = distortionEnabled ? 1 : 0;
    if (FAILED(shader->BindRawValue("g_EnableDistortion", &distortionFlag, sizeof(distortionFlag))))
        return E_FAIL;

    if (adjustBlur)
    {
        if (FAILED(gameInstance->BeginRenderTargetGroup(TEXT("SceneColorTargets"), nullptr, false)))
            return E_FAIL;
    }

    shader->BindMatrix("g_WorldMatrix", &worldMatrix);
    shader->BindMatrix("g_ViewMatrix", &viewMatrix);
    shader->BindMatrix("g_ProjMatrix", &projMatrix);

    _float4x4 ViewInv = gameInstance->GetTransformMatrixFloat4x4Inverse(PipeLine::D3DTS_VIEW);
    _float4x4 ProjInv = gameInstance->GetTransformMatrixFloat4x4Inverse(PipeLine::D3DTS_PROJ);
    shader->BindMatrix("g_ViewMatrixInv", &ViewInv);
    shader->BindMatrix("g_ProjMatrixInv", &ProjInv);

    shader->BindMatrix("g_LightViewMatrix", gameInstance->GetShadowTransform(Shadow::D3DTS_VIEW));
    shader->BindMatrix("g_LightProjMatrix", gameInstance->GetShadowTransform(Shadow::D3DTS_PROJ));

    if (FAILED(gameInstance->BindTextureToShader(shader, "g_DiffuseTexture", TEXT("DiffuseTexture"))))
        return E_FAIL;

    if (FAILED(gameInstance->BindTextureToShader(shader, "g_DiffuseLightTexture", TEXT("DiffuseLightTexture"))))
        return E_FAIL;

    if (FAILED(gameInstance->BindTextureToShader(shader, "g_SpecularLightTexture", TEXT("SpecularLightTexture"))))
        return E_FAIL;

    if (FAILED(gameInstance->BindTextureToShader(shader, "g_ShadowDepthTexture", TEXT("ShadowDepthTexture"))))
        return E_FAIL;

    if (FAILED(gameInstance->BindTextureToShader(shader, "g_SceneDepthTexture", TEXT("SceneDepthTexture"))))
        return E_FAIL;

    if (FAILED(gameInstance->BindTextureToShader(shader, "g_OutlineTexture", TEXT("OutlineTexture"))))
        return E_FAIL;

    if (FAILED(gameInstance->BindTextureToShader(shader, "g_GlowResultTexture", glowEnabled ? TEXT("GlowResultTexture") : TEXT("GlowSourceTexture"))))
        return E_FAIL;

    if (FAILED(gameInstance->BindTextureToShader(shader, "g_DistortionTexture", TEXT("DistortionTexture"))))
        return E_FAIL;

    if (FAILED(gameInstance->BindTextureToShader(shader, "g_NormalTexture", TEXT("NormalTexture"))))
        return E_FAIL;

    if (FAILED(gameInstance->BindTextureToShader(shader, "g_SceneSourceTexture", TEXT("SceneColorTexture"))))
        return E_FAIL;

    shader->ApplyPass(DeferredRenderingPass::CombineScene);

    viBuffer->BindBufferDesc();

    viBuffer->Render();


    /*if (FAILED(m_pGameInst->EndMRT()))
        return E_FAIL;*/

    if (adjustBlur) 
    {
        if (FAILED(gameInstance->EndRenderTargetGroup()))
            return E_FAIL;
    }

    return S_OK;
}

HRESULT Renderer::BlurSceneHorizontal()
{
    if (FAILED(gameInstance->BeginRenderTargetGroup(TEXT("SceneBlurHorizontalTargets"))))
        return E_FAIL;

    shader->BindMatrix("g_WorldMatrix", &worldMatrix);
    shader->BindMatrix("g_ViewMatrix", &viewMatrix);
    shader->BindMatrix("g_ProjMatrix", &projMatrix);

    if (FAILED(gameInstance->BindTextureToShader(shader, "g_SceneColorTexture", TEXT("SceneColorTexture"))))
        return E_FAIL;

    shader->ApplyPass(DeferredRenderingPass::SceneBlurHorizontal);
    viBuffer->BindBufferDesc();
    viBuffer->Render();

    if (FAILED(gameInstance->EndRenderTargetGroup()))
        return E_FAIL;
    return S_OK;
}

HRESULT Renderer::BlurSceneVertical()
{
    shader->BindMatrix("g_WorldMatrix", &worldMatrix);
    shader->BindMatrix("g_ViewMatrix", &viewMatrix);
    shader->BindMatrix("g_ProjMatrix", &projMatrix);

    if (FAILED(gameInstance->BindTextureToShader(shader, "g_SceneBlurHorizontalTexture", TEXT("SceneBlurHorizontalTexture"))))
        return E_FAIL;
    if (FAILED(gameInstance->BindTextureToShader(shader, "g_SceneColorTexture", TEXT("SceneColorTexture"))))
        return E_FAIL;

    shader->ApplyPass(DeferredRenderingPass::SceneBlurVertical);
    viBuffer->BindBufferDesc();
    viBuffer->Render();

    return S_OK;
}

HRESULT Renderer::RenderOutline()
{
    if (FAILED(gameInstance->BeginRenderTargetGroup(TEXT("OutlineTargets"))))
        return E_FAIL;

    if (FAILED(RenderOutlineObjects()))
        return E_FAIL;

    if (FAILED(RenderOutlineEdges()))
        return E_FAIL;

    if (FAILED(gameInstance->EndRenderTargetGroup()))
        return E_FAIL;

    return S_OK;
}

HRESULT Renderer::RenderOutlineObjects()
{
    for (auto& pRenderObj : renderObjects[RG_OUTER])
    {
        if (nullptr != pRenderObj)
            pRenderObj->Render();

        SafeRelease(pRenderObj);
    }

    renderObjects[RG_OUTER].clear();

    return S_OK;
}

HRESULT Renderer::RenderOutlineEdges()
{
    shader->BindMatrix("g_WorldMatrix", &worldMatrix);
    shader->BindMatrix("g_ViewMatrix", &viewMatrix);
    shader->BindMatrix("g_ProjMatrix", &projMatrix);

    if (FAILED(gameInstance->BindTextureToShader(shader, "g_OutlineMaskTexture", TEXT("OutlineMaskTexture"))))
        return E_FAIL;

    shader->ApplyPass(DeferredRenderingPass::OutlineEdges);
    viBuffer->BindBufferDesc();
    viBuffer->Render();

    return S_OK;
}

HRESULT Renderer::RenderGlow()
{
    if (FAILED(RenderGlowObjects()))
        return E_FAIL;

    if (!glowEnabled)
        return S_OK;

    if (FAILED(DownsampleGlow()))
        return E_FAIL;

    if (FAILED(BlurGlowHorizontal()))
        return E_FAIL;

    if (FAILED(BlurGlowVertical()))
        return E_FAIL;

    if (FAILED(UpsampleGlow()))
        return E_FAIL;

    return S_OK;
}

HRESULT Renderer::RenderGlowObjects()
{
    if (FAILED(gameInstance->BeginRenderTargetGroup(TEXT("GlowSourceTargets"))))
        return E_FAIL;

    for (auto& pRenderObj : renderObjects[RG_GLOW])
    {
        if (nullptr != pRenderObj)
            pRenderObj->Render();

        SafeRelease(pRenderObj);
    }
    renderObjects[RG_GLOW].clear();

    /*m_pShader->ApplyPass(DeferredRenderingPass::GlowTexture);
    m_pVIBuffer->BindBufferDesc();
    m_pVIBuffer->Render();*/

    if (FAILED(gameInstance->EndRenderTargetGroup()))
        return E_FAIL;

    return S_OK;
}

HRESULT Renderer::DownsampleGlow()
{
    _uint iNumViewPorts = 1;
    D3D11_VIEWPORT ViewPortDesc = {};
    deviceContext->RSGetViewports(&iNumViewPorts, &ViewPortDesc);
    SetUpViewPort((_uint)(ViewPortDesc.Width / 2), (_uint)(ViewPortDesc.Height / 2));

    if (FAILED(gameInstance->BeginRenderTargetGroup(TEXT("GlowDownsampleTargets"), glowDepthStencilView)))
        return E_FAIL;

    if (FAILED(gameInstance->BindTextureToShader(shader, "g_GlowSourceTexture", TEXT("GlowSourceTexture"))))
        return E_FAIL;

    shader->ApplyPass(DeferredRenderingPass::GlowDownsample);
    viBuffer->BindBufferDesc();
    viBuffer->Render();

    if (FAILED(gameInstance->EndRenderTargetGroup()))
        return E_FAIL;

    SetUpViewPort((_uint)ViewPortDesc.Width, (_uint)ViewPortDesc.Height);

    return S_OK;
}

HRESULT Renderer::BlurGlowHorizontal()
{
    _uint iNumViewPorts = 1;
    D3D11_VIEWPORT ViewPortDesc = {};
    deviceContext->RSGetViewports(&iNumViewPorts, &ViewPortDesc);

    SetUpViewPort(_uint(ViewPortDesc.Width / 2), _uint(ViewPortDesc.Height / 2));

    if (FAILED(gameInstance->BeginRenderTargetGroup(TEXT("GlowHorizontalTargets"), glowDepthStencilView)))
        return E_FAIL;

    if (FAILED(gameInstance->BindTextureToShader(shader, "g_GlowDownsampleTexture", TEXT("GlowDownsampleTexture"))))
        return E_FAIL;

    shader->ApplyPass(DeferredRenderingPass::GlowBlurHorizontal);
    viBuffer->BindBufferDesc();
    viBuffer->Render();

    if (FAILED(gameInstance->EndRenderTargetGroup()))
        return E_FAIL;

    SetUpViewPort(_uint(ViewPortDesc.Width), _uint(ViewPortDesc.Height));

    return S_OK;
}

HRESULT Renderer::BlurGlowVertical()
{
    _uint iNumViewPorts = 1;
    D3D11_VIEWPORT ViewPortDesc = {};
    deviceContext->RSGetViewports(&iNumViewPorts, &ViewPortDesc);

    SetUpViewPort(_uint(ViewPortDesc.Width / 2), _uint(ViewPortDesc.Height / 2));

    if (FAILED(gameInstance->BeginRenderTargetGroup(TEXT("GlowVerticalTargets"), glowDepthStencilView)))
        return E_FAIL;

    if (FAILED(gameInstance->BindTextureToShader(shader, "g_GlowBlurHorizontalTexture", TEXT("GlowBlurHorizontalTexture"))))
        return E_FAIL;

    shader->ApplyPass(DeferredRenderingPass::GlowBlurVertical);
    viBuffer->BindBufferDesc();
    viBuffer->Render();

    if (FAILED(gameInstance->EndRenderTargetGroup()))
        return E_FAIL;

    SetUpViewPort(_uint(ViewPortDesc.Width), _uint(ViewPortDesc.Height));

    return S_OK;
}

HRESULT Renderer::UpsampleGlow()
{
    if (FAILED(gameInstance->BeginRenderTargetGroup(TEXT("GlowResultTargets"))))
        return E_FAIL;

    if (FAILED(gameInstance->BindTextureToShader(shader, "g_GlowBlurVerticalTexture", TEXT("GlowBlurVerticalTexture"))))
        return E_FAIL;

    shader->ApplyPass(DeferredRenderingPass::GlowUpsample);
    viBuffer->BindBufferDesc();
    viBuffer->Render();

    if (FAILED(gameInstance->EndRenderTargetGroup()))
        return E_FAIL;

    return S_OK;
}

HRESULT Renderer::RenderDistortion()
{
    if (!distortionEnabled)
    {
        for (auto& object : renderObjects[RG_DISTORTION])
            SafeRelease(object);
        renderObjects[RG_DISTORTION].clear();
        return S_OK;
    }

    if (FAILED(RenderDistortionObjects()))
        return E_FAIL;

    return S_OK;
}

HRESULT Renderer::RenderDistortionObjects()
{
    if (FAILED(gameInstance->BeginRenderTargetGroup(TEXT("DistortionTargets"))))
        return E_FAIL;

    for (auto& pRenderObject : renderObjects[RG_DISTORTION])
    {
        if (nullptr != pRenderObject)
            pRenderObject->Render();

        SafeRelease(pRenderObject);
    }
    renderObjects[RG_DISTORTION].clear();

    if (FAILED(gameInstance->EndRenderTargetGroup()))
        return E_FAIL;

    return S_OK;
}

HRESULT Renderer::RenderNonLight()
{
    for (auto& pRenderObject : renderObjects[RG_NONLIGHT])
    {
        if (nullptr != pRenderObject)
            pRenderObject->Render();

        SafeRelease(pRenderObject);
    }
    renderObjects[RG_NONLIGHT].clear();

    return S_OK;
}

HRESULT Renderer::RenderBlend()
{
    // 알파 블렌딩을 해야하는 객체들을 카메라 기준 Z값을 기준으로 하여 정렬을 수행한다. : Alpha Sorting
    renderObjects[RG_BLEND].sort([](GameObject* pSrc, GameObject* pDst)
        {
            return static_cast<AlphaObject*>(pSrc)->GetViewZ() > static_cast<AlphaObject*>(pDst)->GetViewZ();
        });

    for (auto& pRenderObj : renderObjects[RG_BLEND])
    {
        if (nullptr != pRenderObj)
            pRenderObj->Render();

        SafeRelease(pRenderObj);
    }

    renderObjects[RG_BLEND].clear();

    return S_OK;
}

HRESULT Renderer::RenderUI()
{
    renderObjects[RG_UI].sort([](GameObject* pSrc, GameObject* pDst)
        {
            return static_cast<UIObject*>(pSrc)->GetDepth() > static_cast<UIObject*>(pDst)->GetDepth();
        });

    for (auto& pRenderObj : renderObjects[RG_UI])
    {

        if (nullptr != pRenderObj)
            pRenderObj->Render();

        SafeRelease(pRenderObj);
    }

    renderObjects[RG_UI].clear();

    return S_OK;
}

#ifdef _DEBUG

HRESULT Renderer::RenderRTVDebug()
{
    /*if (FAILED(m_pShader->BindMatrix("g_ViewMatrix", &m_ViewMatrix)))
        return E_FAIL;
    if (FAILED(m_pShader->BindMatrix("g_ProjMatrix", &m_ProjMatrix)))
        return E_FAIL;
    if (FAILED(m_pVIBuffer->BindBufferDesc()))
        return E_FAIL;*/

   /* if (FAILED(m_pGameInst->RenderRTVDebug(TEXT("SurfaceDataTargets"), m_pShader, m_pVIBuffer)))
        return E_FAIL;*/

    //if (FAILED(m_pGameInst->RenderRTVDebug(TEXT("LightingTargets"), m_pShader, m_pVIBuffer)))
    //    return E_FAIL;
    //// if (FAILED(m_pGameInst->RenderRTVDebug(TEXT("MRTHeight"), m_pShader, m_pVIBuffer)))
    //    // return E_FAIL;


    //if (FAILED(m_pGameInst->RenderRTVDebug(TEXT("ShadowTargets"), m_pShader, m_pVIBuffer)))
    //    return E_FAIL;

    // Outer
   /* if (FAILED(m_pGameInst->RenderRTVDebug(TEXT("OutlineTargets"), m_pShader, m_pVIBuffer)))
        return E_FAIL;*/

    // Glow 디버그 렌더 타겟
    //if (FAILED(m_pGameInst->RenderRTVDebug(TEXT("GlowSourceTargets"), m_pShader, m_pVIBuffer)))
    //    return E_FAIL;

    // 아래 주석을 해제하면 단계적으로 디버그 렌더 타겟을 볼 수 있다.
    // if (FAILED(m_pGameInst->RenderRTVDebug(TEXT("GlowDownsampleTargets"), m_pShader, m_pVIBuffer))) return E_FAIL;
    // if (FAILED(m_pGameInst->RenderRTVDebug(TEXT("GlowHorizontalTargets"), m_pShader, m_pVIBuffer))) return E_FAIL;
    // if (FAILED(m_pGameInst->RenderRTVDebug(TEXT("GlowVerticalTargets"), m_pShader, m_pVIBuffer))) return E_FAIL;
    // if (FAILED(m_pGameInst->RenderRTVDebug(TEXT("GlowResultTargets"), m_pShader, m_pVIBuffer))) return E_FAIL;

    /*if (FAILED(m_pGameInst->RenderRTVDebug(TEXT("DistortionTargets"), m_pShader, m_pVIBuffer)))
        return E_FAIL;*/

    //if (FAILED(m_pGameInst->RenderRTVDebug(TEXT("SceneColorTargets"), m_pShader, m_pVIBuffer)))
    //    return E_FAIL;

    //if (FAILED(m_pGameInst->RenderRTVDebug(TEXT("LightingTargets"), m_pShader, m_pVIBuffer)))
    //    return E_FAIL;

    return S_OK;
}

#endif

HRESULT Renderer::CreateDepthStencilBuffer(_uint iWidth, _uint iHeight)
{
    if (nullptr == device)
        return E_FAIL;

    ID3D11Texture2D*        pDST = nullptr;
    D3D11_TEXTURE2D_DESC    TexDesc;
    ZeroMemory(&TexDesc, sizeof D3D11_TEXTURE2D_DESC);

    TexDesc.Width = iWidth;
    TexDesc.Height = iHeight;
    TexDesc.MipLevels = 1;
    TexDesc.ArraySize = 1;
    TexDesc.Format = DXGI_FORMAT_D24_UNORM_S8_UINT;
    TexDesc.SampleDesc.Quality = 0;
    TexDesc.SampleDesc.Count = 1;
    TexDesc.Usage = D3D11_USAGE_DEFAULT;
    TexDesc.BindFlags = D3D11_BIND_DEPTH_STENCIL;
    TexDesc.CPUAccessFlags = 0;
    TexDesc.MiscFlags = 0;

    if (FAILED(device->CreateTexture2D(&TexDesc, nullptr, &pDST)))
        return E_FAIL;
    
    if (FAILED(device->CreateDepthStencilView(pDST, nullptr, &shadowDepthStencilView)))
        return E_FAIL;
    
    SafeRelease(pDST);

    return S_OK;
}

HRESULT Renderer::CreateDepthStencilBuffer(_uint iWidth, _uint iHeight, ID3D11DepthStencilView*& pDSV)
{
    if (nullptr == device)
        return E_FAIL;

    ID3D11Texture2D* pDST = nullptr;
    D3D11_TEXTURE2D_DESC    TexDesc;
    ZeroMemory(&TexDesc, sizeof D3D11_TEXTURE2D_DESC);

    TexDesc.Width = iWidth;
    TexDesc.Height = iHeight;
    TexDesc.MipLevels = 1;
    TexDesc.ArraySize = 1;
    TexDesc.Format = DXGI_FORMAT_D24_UNORM_S8_UINT;
    TexDesc.SampleDesc.Quality = 0;
    TexDesc.SampleDesc.Count = 1;
    TexDesc.Usage = D3D11_USAGE_DEFAULT;
    TexDesc.BindFlags = D3D11_BIND_DEPTH_STENCIL;
    TexDesc.CPUAccessFlags = 0;
    TexDesc.MiscFlags = 0;

    if (FAILED(device->CreateTexture2D(&TexDesc, nullptr, &pDST)))
        return E_FAIL;

    if (FAILED(device->CreateDepthStencilView(pDST, nullptr, &pDSV)))
    {
        SafeRelease(pDST);
        return E_FAIL;
    }

    SafeRelease(pDST);

    return S_OK;
}

HRESULT Renderer::SetUpViewPort(_uint iWidth, _uint iHeight)
{
    D3D11_VIEWPORT  Desc = {};
    ZERO(&Desc, sizeof D3D11_VIEWPORT);
    Desc.TopLeftX = 0;
    Desc.TopLeftY = 0;
    Desc.Width = (_float)iWidth;
    Desc.Height = (_float)iHeight;
    Desc.MinDepth = 0.f;
    Desc.MaxDepth = 1.f;

    deviceContext->RSSetViewports(1, &Desc);

    return S_OK;
}

Renderer* Renderer::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
    Renderer* pInst = new Renderer(pDevice, pContext);

    if (FAILED(pInst->Initialize()))
    {
        MSG_BOX("Failed to Created : CRenderer");
        SafeRelease(pInst);
    }

    return pInst;
}

void Renderer::Free()
{
    __super::Free();

    for (_uint i = 0; i < RG_END; ++i)
    {
        for (auto& pRenderObj : renderObjects[i])
            SafeRelease(pRenderObj);

        renderObjects[i].clear();
    }

    SafeRelease(device);
    SafeRelease(deviceContext);
    SafeRelease(gameInstance);
    SafeRelease(shader);
    SafeRelease(viBuffer);
    SafeRelease(shadowDepthStencilView);
    SafeRelease(glowDepthStencilView);
}