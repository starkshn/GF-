#include "RenderResourceNames.h"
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

    shader = Shader::Create(device.Get(), deviceContext.Get(), TEXT("../../EngineSDK/hlsl/DeferredRendering.hlsl"), VTX_POSTEX::Elements, VTX_POSTEX::iNumElements);
    if (nullptr == shader)
        return E_FAIL;

    viBuffer = VIBufferRect::Create(device.Get(), deviceContext.Get());
    if (nullptr == viBuffer)
        return E_FAIL;

    // ShadeRenderTarget을 위해 월드 행렬 저장
    // - 스케일만 조절하면 위치는 상관없다? 241125 수업 중
    XMStoreFloat4x4(&worldMatrix, XMMatrixScaling(ViewPortDesc.Width, ViewPortDesc.Height, 1.f));
    XMStoreFloat4x4(&viewMatrix, XMMatrixIdentity());
    XMStoreFloat4x4(&projMatrix, XMMatrixOrthographicLH(ViewPortDesc.Width, ViewPortDesc.Height, 0.f, 1.f));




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
    if (FAILED(gameInstance->CreateTexture(Engine::RenderTextureNames::Diffuse, viewportWidth, viewportHeight, DXGI_FORMAT_B8G8R8A8_UNORM, _float4(0.f, 0.f, 0.f, 0.f))))
        return E_FAIL;

    if (FAILED(gameInstance->CreateTexture(Engine::RenderTextureNames::Normal, viewportWidth, viewportHeight, DXGI_FORMAT_R16G16B16A16_UNORM, _float4(0.f, 0.f, 0.f, 1.f))))
        return E_FAIL;

    if (FAILED(gameInstance->CreateTexture(Engine::RenderTextureNames::SceneDepth, viewportWidth, viewportHeight, DXGI_FORMAT_R32G32B32A32_FLOAT, _float4(0.f, 1.f, 0.f, 1.f))))
        return E_FAIL;

    if (FAILED(gameInstance->CreateTexture(Engine::RenderTextureNames::WorldPosition, viewportWidth, viewportHeight, DXGI_FORMAT_R32G32B32A32_FLOAT, _float4(0.f, 0.f, 0.f, 0.f))))
        return E_FAIL;

    if (FAILED(gameInstance->CreateTexture(Engine::RenderTextureNames::OutlineMask, viewportWidth, viewportHeight, DXGI_FORMAT_R32G32B32A32_FLOAT, _float4(0.f, 0.f, 0.f, 0.f))))
        return E_FAIL;

    return S_OK;
}

HRESULT Renderer::CreateLightingTextures()
{
    if (FAILED(gameInstance->CreateTexture(Engine::RenderTextureNames::DiffuseLight, viewportWidth, viewportHeight, DXGI_FORMAT_R16G16B16A16_UNORM, _float4(0.f, 0.f, 0.f, 1.f))))
        return E_FAIL;

    if (FAILED(gameInstance->CreateTexture(Engine::RenderTextureNames::SpecularLight, viewportWidth, viewportHeight, DXGI_FORMAT_R16G16B16A16_UNORM, _float4(0.f, 0.f, 0.f, 1.f))))
        return E_FAIL;

    return S_OK;
}

HRESULT Renderer::CreateShadowTextures()
{
    if (FAILED(gameInstance->CreateTexture(Engine::RenderTextureNames::ShadowDepth, g_iMaxWidth, g_iMaxHeight, DXGI_FORMAT_R32G32B32A32_FLOAT, _float4(1.f, 1.f, 1.f, 1.f))))
        return E_FAIL;

    return S_OK;
}

HRESULT Renderer::CreateOutlineTextures()
{
    if (FAILED(gameInstance->CreateTexture(Engine::RenderTextureNames::Outline, viewportWidth, viewportHeight, DXGI_FORMAT_R8G8B8A8_UNORM, _float4(0.f, 0.f, 0.f, 0.f))))
        return E_FAIL;

    return S_OK;
}

HRESULT Renderer::CreateGlowTextures()
{
    if (FAILED(gameInstance->CreateTexture(Engine::RenderTextureNames::GlowSource, viewportWidth, viewportHeight, DXGI_FORMAT_R8G8B8A8_UNORM, _float4(0.f, 0.f, 0.f, 0.f))))
        return E_FAIL;

    if (FAILED(gameInstance->CreateTexture(Engine::RenderTextureNames::GlowDownsample, (viewportWidth / 2), (viewportHeight / 2), DXGI_FORMAT_R8G8B8A8_UNORM, _float4(0.f, 0.f, 0.f, 0.f))))
        return E_FAIL;

    if (FAILED(gameInstance->CreateTexture(Engine::RenderTextureNames::GlowBlurHorizontal, (viewportWidth / 2), (viewportHeight / 2), DXGI_FORMAT_R8G8B8A8_UNORM, _float4(0.f, 0.f, 0.f, 0.f))))
        return E_FAIL;

    if (FAILED(gameInstance->CreateTexture(Engine::RenderTextureNames::GlowBlurVertical, (viewportWidth / 2), (viewportHeight / 2), DXGI_FORMAT_R8G8B8A8_UNORM, _float4(0.f, 0.f, 0.f, 0.f))))
        return E_FAIL;

    if (FAILED(gameInstance->CreateTexture(Engine::RenderTextureNames::GlowResult, viewportWidth, viewportHeight, DXGI_FORMAT_R8G8B8A8_UNORM, _float4(0.f, 0.f, 0.f, 0.f))))
        return E_FAIL;

    return S_OK;
}

HRESULT Renderer::CreateDistortionTextures()
{
    if (FAILED(gameInstance->CreateTexture(Engine::RenderTextureNames::Distortion, viewportWidth, viewportHeight, DXGI_FORMAT_R8G8B8A8_UNORM, _float4(0.f, 0.f, 0.f, 0.f))))
        return E_FAIL;

    return S_OK;
}

HRESULT Renderer::CreateSceneBlurTextures()
{
    if (FAILED(gameInstance->CreateTexture(Engine::RenderTextureNames::SceneColor, viewportWidth, viewportHeight, DXGI_FORMAT_R8G8B8A8_UNORM, _float4(1.f, 1.f, 1.f, 1.f))))
        return E_FAIL;

    if (FAILED(gameInstance->CreateTexture(Engine::RenderTextureNames::SceneBlurHorizontal, viewportWidth, viewportHeight, DXGI_FORMAT_R8G8B8A8_UNORM, _float4(1.f, 1.f, 1.f, 1.f))))
        return E_FAIL;

    return S_OK;
}

HRESULT Renderer::ConfigureRenderTargetGroups()
{
    if (FAILED(gameInstance->AddRenderTargetToGroup(Engine::RenderTargetGroupNames::SurfaceData, Engine::RenderTextureNames::Diffuse)))
        return E_FAIL;

    if (FAILED(gameInstance->AddRenderTargetToGroup(Engine::RenderTargetGroupNames::SurfaceData, Engine::RenderTextureNames::Normal)))
        return E_FAIL;

    if (FAILED(gameInstance->AddRenderTargetToGroup(Engine::RenderTargetGroupNames::SurfaceData, Engine::RenderTextureNames::SceneDepth)))
        return E_FAIL;

    if (FAILED(gameInstance->AddRenderTargetToGroup(Engine::RenderTargetGroupNames::SurfaceData, Engine::RenderTextureNames::WorldPosition)))
        return E_FAIL;

    if (FAILED(gameInstance->AddRenderTargetToGroup(Engine::RenderTargetGroupNames::SurfaceData, Engine::RenderTextureNames::OutlineMask)))
        return E_FAIL;

    if (FAILED(gameInstance->AddRenderTargetToGroup(Engine::RenderTargetGroupNames::Lighting, Engine::RenderTextureNames::DiffuseLight)))
        return E_FAIL;

    if (FAILED(gameInstance->AddRenderTargetToGroup(Engine::RenderTargetGroupNames::Lighting, Engine::RenderTextureNames::SpecularLight)))
        return E_FAIL;

    if (FAILED(gameInstance->AddRenderTargetToGroup(Engine::RenderTargetGroupNames::Shadow, Engine::RenderTextureNames::ShadowDepth)))
        return E_FAIL;

    if (FAILED(gameInstance->AddRenderTargetToGroup(Engine::RenderTargetGroupNames::SceneColor, Engine::RenderTextureNames::SceneColor)))
        return E_FAIL;

    if (FAILED(gameInstance->AddRenderTargetToGroup(Engine::RenderTargetGroupNames::SceneBlurHorizontal, Engine::RenderTextureNames::SceneBlurHorizontal)))
        return E_FAIL;

    if (FAILED(gameInstance->AddRenderTargetToGroup(Engine::RenderTargetGroupNames::GlowSource, Engine::RenderTextureNames::GlowSource)))
        return E_FAIL;

    if (FAILED(gameInstance->AddRenderTargetToGroup(Engine::RenderTargetGroupNames::GlowDownsample, Engine::RenderTextureNames::GlowDownsample)))
        return E_FAIL;

    if (FAILED(gameInstance->AddRenderTargetToGroup(Engine::RenderTargetGroupNames::GlowHorizontal, Engine::RenderTextureNames::GlowBlurHorizontal)))
        return E_FAIL;

    if (FAILED(gameInstance->AddRenderTargetToGroup(Engine::RenderTargetGroupNames::GlowVertical, Engine::RenderTextureNames::GlowBlurVertical)))
        return E_FAIL;

    if (FAILED(gameInstance->AddRenderTargetToGroup(Engine::RenderTargetGroupNames::GlowResult, Engine::RenderTextureNames::GlowResult)))
        return E_FAIL;

    if (FAILED(gameInstance->AddRenderTargetToGroup(Engine::RenderTargetGroupNames::Distortion, Engine::RenderTextureNames::Distortion)))
        return E_FAIL;

    if (FAILED(gameInstance->AddRenderTargetToGroup(Engine::RenderTargetGroupNames::Outline, Engine::RenderTextureNames::Outline)))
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

    auto object = pRenderObject->weak_from_this().lock();
    if (!object) return E_FAIL;
    auto owner = object->GetLifetimeOwner();
    if (object->HasLifetimeOwner() && !owner) return E_FAIL;
    if (owner) renderOwners.push_back(move(owner));
    renderObjects[_uint(eRenderGroup)].push_back(move(object));

    return S_OK;
}

void Renderer::ClearRenderObjects()
{
    for (auto& objects : renderObjects) objects.clear();
#ifdef _DEBUG
    debugComponents.clear();
#endif
    renderOwners.clear();
}

HRESULT Renderer::RenderFrame()
{
    HRESULT result = RenderPasses();
    ClearRenderObjects();
    return result;
}

HRESULT Renderer::RenderPasses()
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
   /* if (FAILED(m_pGameInst->BeginMRT(Engine::RenderTargetGroupNames::SceneColor)))
        return E_FAIL;*/

    for (auto& pRenderObj : renderObjects[RG_PRIORITY])
    {
        if (nullptr != pRenderObj && FAILED(pRenderObj->Render()))
            return E_FAIL;

        ResetRef(pRenderObj);
    }

    renderObjects[RG_PRIORITY].clear();

    //if (FAILED(m_pGameInst->EndMRT()))
    //    return E_FAIL;

    return S_OK;
}

HRESULT Renderer::RenderHeight()
{
    if (FAILED(gameInstance->BeginRenderTargetGroup(TEXT("MRTHeight"), shadowDepthStencilView.Get())))
        return E_FAIL;

    if (FAILED(SetUpViewPort(g_iMaxWidth, g_iMaxHeight)))
        return E_FAIL;

    for (auto& pRenderObject : renderObjects[RG_HEIGHT])
    {
        if (nullptr != pRenderObject)
            pRenderObject->RenderHeight();

        ResetRef(pRenderObject);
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
    if (FAILED(gameInstance->BeginRenderTargetGroup(Engine::RenderTargetGroupNames::Shadow, shadowDepthStencilView.Get())))
        return E_FAIL;

    if (FAILED(SetUpViewPort(g_iMaxWidth, g_iMaxHeight)))
        return E_FAIL;

    for (auto& pRenderObj : renderObjects[RG_SHADOW])
    {
        if (nullptr != pRenderObj)
            pRenderObj->RenderShadow();

        ResetRef(pRenderObj);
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

    if (FAILED(gameInstance->BeginRenderTargetGroup(Engine::RenderTargetGroupNames::SurfaceData)))
        return E_FAIL;

    for (auto& pRenderObj : renderObjects[RG_NONBLEND])
    {
        if (nullptr != pRenderObj)
            pRenderObj->Render();

        ResetRef(pRenderObj);
    }
    renderObjects[RG_NONBLEND].clear();

    for (auto& pRenderObj : renderObjects[RG_NONPICKING])
    {
        if (nullptr != pRenderObj)
            pRenderObj->Render();

        ResetRef(pRenderObj);
    }
    renderObjects[RG_NONPICKING].clear();

    if (FAILED(gameInstance->EndRenderTargetGroup()))
        return E_FAIL;

    return S_OK;
}

HRESULT Renderer::RenderLights()
{
    if (FAILED(gameInstance->BeginRenderTargetGroup(Engine::RenderTargetGroupNames::Lighting)))
        return E_FAIL;

    // 행렬들을 바인딩한다.
    if (FAILED(BindFullscreenMatrices()))
        return E_FAIL;


    // 뷰스페이스 변환 행렬의 역행렬, 원근 투영 변환 행렬의 역행렬을 바인딩한다. (241128)
    {
        _float4x4 ViewInv = gameInstance->GetTransformMatrixFloat4x4Inverse(CameraMatrices::D3DTS_VIEW);
        shader->BindMatrix("g_ViewMatrixInv", &ViewInv);

        _float4x4 ProjInv = gameInstance->GetTransformMatrixFloat4x4Inverse(CameraMatrices::D3DTS_PROJ);
        shader->BindMatrix("g_ProjMatrixInv", &ProjInv);
    }


    shader->BindRawValue("g_vCamPosition", gameInstance->GetCameraPosition(), sizeof _float4);

    if (FAILED(gameInstance->BindTextureToShader(shader.get(), "g_NormalTexture", Engine::RenderTextureNames::Normal)))
        return E_FAIL;

    // 깊이기록을 한 DepthTexture 바인딩
    if (FAILED(gameInstance->BindTextureToShader(shader.get(), "g_SceneDepthTexture", Engine::RenderTextureNames::SceneDepth)))
        return E_FAIL;

    viBuffer->BindBufferDesc();

    // LightManager에 현재 자신의 Shader, VIBuffer를 넘겨준다.
    if (FAILED(gameInstance->RenderLights(shader.get(), viBuffer.get())))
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
        if (FAILED(gameInstance->BeginRenderTargetGroup(Engine::RenderTargetGroupNames::SceneColor, nullptr, false)))
            return E_FAIL;
    }

    if (FAILED(BindFullscreenMatrices()))
        return E_FAIL;

    _float4x4 ViewInv = gameInstance->GetTransformMatrixFloat4x4Inverse(CameraMatrices::D3DTS_VIEW);
    _float4x4 ProjInv = gameInstance->GetTransformMatrixFloat4x4Inverse(CameraMatrices::D3DTS_PROJ);
    shader->BindMatrix("g_ViewMatrixInv", &ViewInv);
    shader->BindMatrix("g_ProjMatrixInv", &ProjInv);

    shader->BindMatrix("g_LightViewMatrix", gameInstance->GetShadowTransform(Shadow::D3DTS_VIEW));
    shader->BindMatrix("g_LightProjMatrix", gameInstance->GetShadowTransform(Shadow::D3DTS_PROJ));

    if (FAILED(gameInstance->BindTextureToShader(shader.get(), "g_DiffuseTexture", Engine::RenderTextureNames::Diffuse)))
        return E_FAIL;

    if (FAILED(gameInstance->BindTextureToShader(shader.get(), "g_DiffuseLightTexture", Engine::RenderTextureNames::DiffuseLight)))
        return E_FAIL;

    if (FAILED(gameInstance->BindTextureToShader(shader.get(), "g_SpecularLightTexture", Engine::RenderTextureNames::SpecularLight)))
        return E_FAIL;

    if (FAILED(gameInstance->BindTextureToShader(shader.get(), "g_ShadowDepthTexture", Engine::RenderTextureNames::ShadowDepth)))
        return E_FAIL;

    if (FAILED(gameInstance->BindTextureToShader(shader.get(), "g_SceneDepthTexture", Engine::RenderTextureNames::SceneDepth)))
        return E_FAIL;

    if (FAILED(gameInstance->BindTextureToShader(shader.get(), "g_OutlineTexture", Engine::RenderTextureNames::Outline)))
        return E_FAIL;

    if (FAILED(gameInstance->BindTextureToShader(shader.get(), "g_GlowResultTexture", glowEnabled ? Engine::RenderTextureNames::GlowResult : Engine::RenderTextureNames::GlowSource)))
        return E_FAIL;

    if (FAILED(gameInstance->BindTextureToShader(shader.get(), "g_DistortionTexture", Engine::RenderTextureNames::Distortion)))
        return E_FAIL;

    if (FAILED(gameInstance->BindTextureToShader(shader.get(), "g_NormalTexture", Engine::RenderTextureNames::Normal)))
        return E_FAIL;

    if (FAILED(gameInstance->BindTextureToShader(shader.get(), "g_SceneSourceTexture", Engine::RenderTextureNames::SceneColor)))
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
    if (FAILED(gameInstance->BeginRenderTargetGroup(Engine::RenderTargetGroupNames::SceneBlurHorizontal)))
        return E_FAIL;

    if (FAILED(BindFullscreenMatrices()))
        return E_FAIL;

    if (FAILED(gameInstance->BindTextureToShader(shader.get(), "g_SceneColorTexture", Engine::RenderTextureNames::SceneColor)))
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
    if (FAILED(BindFullscreenMatrices()))
        return E_FAIL;

    if (FAILED(gameInstance->BindTextureToShader(shader.get(), "g_SceneBlurHorizontalTexture", Engine::RenderTextureNames::SceneBlurHorizontal)))
        return E_FAIL;
    if (FAILED(gameInstance->BindTextureToShader(shader.get(), "g_SceneColorTexture", Engine::RenderTextureNames::SceneColor)))
        return E_FAIL;

    shader->ApplyPass(DeferredRenderingPass::SceneBlurVertical);
    viBuffer->BindBufferDesc();
    viBuffer->Render();

    return S_OK;
}

HRESULT Renderer::RenderOutline()
{
    if (FAILED(gameInstance->BeginRenderTargetGroup(Engine::RenderTargetGroupNames::Outline)))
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

        ResetRef(pRenderObj);
    }

    renderObjects[RG_OUTER].clear();

    return S_OK;
}

HRESULT Renderer::RenderOutlineEdges()
{
    if (FAILED(BindFullscreenMatrices()))
        return E_FAIL;

    if (FAILED(gameInstance->BindTextureToShader(shader.get(), "g_OutlineMaskTexture", Engine::RenderTextureNames::OutlineMask)))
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
    if (FAILED(gameInstance->BeginRenderTargetGroup(Engine::RenderTargetGroupNames::GlowSource)))
        return E_FAIL;

    for (auto& pRenderObj : renderObjects[RG_GLOW])
    {
        if (nullptr != pRenderObj)
            pRenderObj->Render();

        ResetRef(pRenderObj);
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

    if (FAILED(gameInstance->BeginRenderTargetGroup(Engine::RenderTargetGroupNames::GlowDownsample, glowDepthStencilView.Get())))
        return E_FAIL;

    if (FAILED(gameInstance->BindTextureToShader(shader.get(), "g_GlowSourceTexture", Engine::RenderTextureNames::GlowSource)))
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

    if (FAILED(gameInstance->BeginRenderTargetGroup(Engine::RenderTargetGroupNames::GlowHorizontal, glowDepthStencilView.Get())))
        return E_FAIL;

    if (FAILED(gameInstance->BindTextureToShader(shader.get(), "g_GlowDownsampleTexture", Engine::RenderTextureNames::GlowDownsample)))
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

    if (FAILED(gameInstance->BeginRenderTargetGroup(Engine::RenderTargetGroupNames::GlowVertical, glowDepthStencilView.Get())))
        return E_FAIL;

    if (FAILED(gameInstance->BindTextureToShader(shader.get(), "g_GlowBlurHorizontalTexture", Engine::RenderTextureNames::GlowBlurHorizontal)))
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
    if (FAILED(gameInstance->BeginRenderTargetGroup(Engine::RenderTargetGroupNames::GlowResult)))
        return E_FAIL;

    if (FAILED(gameInstance->BindTextureToShader(shader.get(), "g_GlowBlurVerticalTexture", Engine::RenderTextureNames::GlowBlurVertical)))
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
            ResetRef(object);
        renderObjects[RG_DISTORTION].clear();
        return S_OK;
    }

    if (FAILED(RenderDistortionObjects()))
        return E_FAIL;

    return S_OK;
}

HRESULT Renderer::RenderDistortionObjects()
{
    if (FAILED(gameInstance->BeginRenderTargetGroup(Engine::RenderTargetGroupNames::Distortion)))
        return E_FAIL;

    for (auto& pRenderObject : renderObjects[RG_DISTORTION])
    {
        if (nullptr != pRenderObject)
            pRenderObject->Render();

        ResetRef(pRenderObject);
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

        ResetRef(pRenderObject);
    }
    renderObjects[RG_NONLIGHT].clear();

    return S_OK;
}

HRESULT Renderer::RenderBlend()
{
    // 알파 블렌딩을 해야하는 객체들을 카메라 기준 Z값을 기준으로 하여 정렬을 수행한다. : Alpha Sorting
    renderObjects[RG_BLEND].sort([](const shared_ptr<GameObject>& pSrc, const shared_ptr<GameObject>& pDst)
        {
            return static_cast<AlphaObject*>(pSrc.get())->GetViewZ() > static_cast<AlphaObject*>(pDst.get())->GetViewZ();
        });

    for (auto& pRenderObj : renderObjects[RG_BLEND])
    {
        if (nullptr != pRenderObj)
            pRenderObj->Render();

        ResetRef(pRenderObj);
    }

    renderObjects[RG_BLEND].clear();

    return S_OK;
}

HRESULT Renderer::RenderUI()
{
    renderObjects[RG_UI].sort([](const shared_ptr<GameObject>& pSrc, const shared_ptr<GameObject>& pDst)
        {
            return static_cast<UIObject*>(pSrc.get())->GetDepth() > static_cast<UIObject*>(pDst.get())->GetDepth();
        });

    for (auto& pRenderObj : renderObjects[RG_UI])
    {

        if (nullptr != pRenderObj)
            pRenderObj->Render();

        ResetRef(pRenderObj);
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

   /* if (FAILED(m_pGameInst->RenderRTVDebug(Engine::RenderTargetGroupNames::SurfaceData, m_pShader, m_pVIBuffer)))
        return E_FAIL;*/

    //if (FAILED(m_pGameInst->RenderRTVDebug(Engine::RenderTargetGroupNames::Lighting, m_pShader, m_pVIBuffer)))
    //    return E_FAIL;
    //// if (FAILED(m_pGameInst->RenderRTVDebug(TEXT("MRTHeight"), m_pShader, m_pVIBuffer)))
    //    // return E_FAIL;


    //if (FAILED(m_pGameInst->RenderRTVDebug(Engine::RenderTargetGroupNames::Shadow, m_pShader, m_pVIBuffer)))
    //    return E_FAIL;

    // Outer
   /* if (FAILED(m_pGameInst->RenderRTVDebug(Engine::RenderTargetGroupNames::Outline, m_pShader, m_pVIBuffer)))
        return E_FAIL;*/

    // Glow 디버그 렌더 타겟
    //if (FAILED(m_pGameInst->RenderRTVDebug(Engine::RenderTargetGroupNames::GlowSource, m_pShader, m_pVIBuffer)))
    //    return E_FAIL;

    // 아래 주석을 해제하면 단계적으로 디버그 렌더 타겟을 볼 수 있다.
    // if (FAILED(m_pGameInst->RenderRTVDebug(Engine::RenderTargetGroupNames::GlowDownsample, m_pShader, m_pVIBuffer))) return E_FAIL;
    // if (FAILED(m_pGameInst->RenderRTVDebug(Engine::RenderTargetGroupNames::GlowHorizontal, m_pShader, m_pVIBuffer))) return E_FAIL;
    // if (FAILED(m_pGameInst->RenderRTVDebug(Engine::RenderTargetGroupNames::GlowVertical, m_pShader, m_pVIBuffer))) return E_FAIL;
    // if (FAILED(m_pGameInst->RenderRTVDebug(Engine::RenderTargetGroupNames::GlowResult, m_pShader, m_pVIBuffer))) return E_FAIL;

    /*if (FAILED(m_pGameInst->RenderRTVDebug(Engine::RenderTargetGroupNames::Distortion, m_pShader, m_pVIBuffer)))
        return E_FAIL;*/

    //if (FAILED(m_pGameInst->RenderRTVDebug(Engine::RenderTargetGroupNames::SceneColor, m_pShader, m_pVIBuffer)))
    //    return E_FAIL;

    //if (FAILED(m_pGameInst->RenderRTVDebug(Engine::RenderTargetGroupNames::Lighting, m_pShader, m_pVIBuffer)))
    //    return E_FAIL;

    return S_OK;
}

#endif

HRESULT Renderer::CreateDepthStencilBuffer(_uint iWidth, _uint iHeight)
{
    if (nullptr == device)
        return E_FAIL;

    ComPtr<ID3D11Texture2D> pDST;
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

    if (FAILED(device->CreateDepthStencilView(pDST.Get(), nullptr, &shadowDepthStencilView)))
        return E_FAIL;

    ResetRef(pDST);

    return S_OK;
}

HRESULT Renderer::CreateDepthStencilBuffer(_uint iWidth, _uint iHeight, ComPtr<ID3D11DepthStencilView>& pDSV)
{
    if (nullptr == device)
        return E_FAIL;

    ComPtr<ID3D11Texture2D> pDST;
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

    if (FAILED(device->CreateDepthStencilView(pDST.Get(), nullptr, &pDSV)))
    {
        ResetRef(pDST);
        return E_FAIL;
    }

    ResetRef(pDST);

    return S_OK;
}

HRESULT Renderer::SetUpViewPort(_uint iWidth, _uint iHeight)
{
    D3D11_VIEWPORT  Desc = {};
    ZeroMemory(&Desc, sizeof D3D11_VIEWPORT);
    Desc.TopLeftX = 0;
    Desc.TopLeftY = 0;
    Desc.Width = (_float)iWidth;
    Desc.Height = (_float)iHeight;
    Desc.MinDepth = 0.f;
    Desc.MaxDepth = 1.f;

    deviceContext->RSSetViewports(1, &Desc);

    return S_OK;
}

unique_ptr<Renderer> Renderer::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
    auto pInst = make_unique<Renderer>(pDevice, pContext);

    if (FAILED(pInst->Initialize()))
    {
        SHOW_ERROR_MESSAGE("Failed to Created : CRenderer");
        return nullptr;
    }

    return pInst;
}

Renderer::~Renderer()
{

    for (_uint i = 0; i < RG_END; ++i)
    {
        for (auto& pRenderObj : renderObjects[i])
            ResetRef(pRenderObj);

        renderObjects[i].clear();
    }

    ResetRef(device);
    ResetRef(deviceContext);
    gameInstance = nullptr;
    ResetRef(shader);
    ResetRef(viBuffer);
    ResetRef(shadowDepthStencilView);
    ResetRef(glowDepthStencilView);
}
HRESULT Renderer::BindFullscreenMatrices()
{
    if (FAILED(shader->BindMatrix("g_WorldMatrix", &worldMatrix)))
        return E_FAIL;
    if (FAILED(shader->BindMatrix("g_ViewMatrix", &viewMatrix)))
        return E_FAIL;
    return shader->BindMatrix("g_ProjMatrix", &projMatrix);
}

#ifdef _DEBUG
HRESULT Renderer::AddDebugComponent(Component* component)
{
    if (!component) return E_FAIL;
    auto owner = component->GetLifetimeOwner();
    if (!owner) return E_FAIL;
    auto parent = owner->GetLifetimeOwner();
    if (owner->HasLifetimeOwner() && !parent) return E_FAIL;
    if (parent) renderOwners.push_back(move(parent));
    debugComponents.emplace_back(owner, component);
    return S_OK;
}
#endif
