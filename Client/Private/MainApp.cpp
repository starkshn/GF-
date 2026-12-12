#include "pch.h"
#include "Texture.h"
#include "VIBufferRect.h"
#include "GameControls.h"
#include "MainApp.h"
#include "GameInstance.h"
#include "LevelLoading.h"
#include "BackGround.h"
#include "LoadingBar.h"
#include "UIObject.h"
#include "LoadingColor.h"
#include "EffectManager.h"
#include "ParticleManager.h"
#include "MonsterManager.h"

#ifdef _DEBUG
#include "imgui.h"
#include "RenderTargetPreview.h"
#include "LevelGamePlay.h"
#include "LevelTrailTest.h"
#include "imgui_impl_win32.h"
#include "imgui_impl_dx11.h"
#endif

bool Client::settingsMode = false;
bool Client::gameInputEnabled = false;
float Client::mouseSensitivity = 0.25f;
bool Client::limitFrameRate = true;
int Client::cameraFovDegrees = Client::defaultFovDegrees;

MainApp::MainApp()
    : gameInstance{ GameInstance::GetInstance() }
{
}

HRESULT MainApp::Initialize()
{
    ENGINE_DESC EngineDESC{};

    EngineDESC.hInstance = g_hInst;
    EngineDESC.hWnd = g_hWnd;
    EngineDESC.isWindowed = true;
    EngineDESC.iNumLevels = LEVEL_END;
    EngineDESC.iViewportWidth = g_iWinSizeX;
    EngineDESC.iViewportHeight = g_iWinSizeY;

    if (FAILED(gameInstance->InitializeEngine(EngineDESC, &device, &deviceContext)))
        return E_FAIL;

    if (FAILED(ReadyLoadUI()))
        return E_FAIL;

    if (FAILED(SetUpStartLevel(LEVEL_GAMEPLAY)))
        return E_FAIL;

    if (FAILED(LoadFonts()))
        return E_FAIL;


#ifdef _DEBUG
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui::GetIO().ConfigFlags |= ImGuiConfigFlags_NoMouseCursorChange;
    ImGui::GetIO().ConfigFlags |= ImGuiConfigFlags_ViewportsEnable;
    ImGui::StyleColorsDark();
    ImGui::GetStyle().WindowRounding = 0.f;
    ImGui::GetStyle().Colors[ImGuiCol_WindowBg].w = 1.f;
    if (!ImGui_ImplWin32_Init(g_hWnd) || !ImGui_ImplDX11_Init(device.Get(), deviceContext.Get()))
        return E_FAIL;
    renderTargetPreview = make_unique<RenderTargetPreview>();
    if (FAILED(renderTargetPreview->Initialize(device.Get(), deviceContext.Get())))
        return E_FAIL;
#endif

    return S_OK;
}

void MainApp::Update(_float fTimeDelta)
{
    const _bool focused = GetForegroundWindow() == g_hWnd;
    const _bool distortionKey = (GetAsyncKeyState(VK_F6) & 0x8000) != 0;
    const _bool glowKey = (GetAsyncKeyState(VK_F7) & 0x8000) != 0;
    if (focused && distortionKey && !distortionKeyDown)
        gameInstance->SetActiveDistortion(!gameInstance->IsActiveDistortion());
    if (focused && glowKey && !glowKeyDown)
        gameInstance->SetActiveGlow(!gameInstance->IsActiveGlow());
    const bool frameLimitKey = (GetAsyncKeyState(VK_F8) & 0x8000) != 0;
    if (focused && frameLimitKey && !frameLimitKeyDown)
        limitFrameRate = !limitFrameRate;
    frameLimitKeyDown = frameLimitKey;
    distortionKeyDown = distortionKey;
    glowKeyDown = glowKey;

    static bool wasGameInput = false;
    const bool gameInput = focused && !settingsMode
#ifdef _DEBUG
        && !trailTest
#endif
        ;
    gameInputEnabled = gameInput && wasGameInput;
    wasGameInput = gameInput;
    static int cursorMode = -1;
    const int nextCursorMode = gameInput ? 0 : 1;
    if (cursorMode != nextCursorMode)
    {
        if (gameInput)
        {
            while (ShowCursor(FALSE) >= 0) {}
        }
        else
        {
            ClipCursor(nullptr);
            while (ShowCursor(TRUE) < 0) {}
        }
        cursorMode = nextCursorMode;
    }
#ifdef _DEBUG
    if (gameInput)
        ImGui::GetIO().ConfigFlags |= ImGuiConfigFlags_NoMouse;
    else
        ImGui::GetIO().ConfigFlags &= ~ImGuiConfigFlags_NoMouse;
#endif

#ifdef _DEBUG
    if (trailTest && trailTest->IsCloseRequested())
        ResetRef(trailTest);
    if (trailTest)
        trailTest->Update(fTimeDelta);
    else
#endif
    if (nullptr != gameInstance)
        gameInstance->UpdateEngine(fTimeDelta);

    timeAcc += fTimeDelta;
}

HRESULT MainApp::Render()
{
    if (nullptr == gameInstance)
        return E_FAIL;

    _float4 clearColor(0.f, 0.f, 1.f, 1.f);
#ifdef _DEBUG
    if (trailTest) clearColor = _float4(0.12f, 0.12f, 0.12f, 1.f);
#endif
    if (FAILED(gameInstance->BeginFrame(clearColor)))
        return E_FAIL;

#ifdef _DEBUG
    ImGui_ImplDX11_NewFrame();
    ImGui_ImplWin32_NewFrame();
    ImGui::NewFrame();
    if (trailTest)
    {
        trailTest->UpdateCamera();
        trailTest->RenderFloor();
    }
#endif
    gameInstance->Draw();
#ifdef _DEBUG
    if (trailTest) trailTest->Render();
    RenderImgui();
    ImGui::Render();
    ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
    if (ImGui::GetIO().ConfigFlags & ImGuiConfigFlags_ViewportsEnable)
    {
        ComPtr<ID3D11RenderTargetView> gameRenderTarget;
        ComPtr<ID3D11DepthStencilView> gameDepthStencil;
        D3D11_VIEWPORT gameViewports[D3D11_VIEWPORT_AND_SCISSORRECT_OBJECT_COUNT_PER_PIPELINE] = {};
        UINT viewportCount = D3D11_VIEWPORT_AND_SCISSORRECT_OBJECT_COUNT_PER_PIPELINE;
        deviceContext->OMGetRenderTargets(1, &gameRenderTarget, &gameDepthStencil);
        deviceContext->RSGetViewports(&viewportCount, gameViewports);

        ImGui::UpdatePlatformWindows();
        ImGui::RenderPlatformWindowsDefault();

        deviceContext->OMSetRenderTargets(1, gameRenderTarget.GetAddressOf(), gameDepthStencil.Get());
        deviceContext->RSSetViewports(viewportCount, gameViewports);
        ResetRef(gameRenderTarget);
        ResetRef(gameDepthStencil);
    }
#endif

    if (fpsLimitMode != limitFrameRate)
    {
        // Do not mix limited and unlimited frames in the same average.
        fpsLimitMode = limitFrameRate;
        numDraw = 0;
        timeAcc = 0.f;
        swprintf_s(fps, TEXT("FPS : -- | %s | Measuring..."), fpsLimitMode ? L"60 FPS limit" : L"Unlimited");
    }
    else
    {
        ++numDraw;
        if (timeAcc >= 0.5f)
        {
            swprintf_s(fps, TEXT("FPS : %.1f | %.1f ms | %s"), numDraw / timeAcc, timeAcc * 1000.f / numDraw, fpsLimitMode ? L"60 FPS limit" : L"Unlimited");
            numDraw = 0;
            timeAcc = 0.f;
        }
    }

    gameInstance->RenderFont(TEXT("Font_147"), fps, _float2(14.f, 14.f), XMVectorSet(0.f, 0.f, 0.f, 1.f));
    gameInstance->RenderFont(TEXT("Font_147"), fps, _float2(12.f, 12.f), XMVectorSet(1.f, 1.f, 1.f, 1.f));


    if (FAILED(gameInstance->EndFrame()))
        return E_FAIL;


    return S_OK;
}

#ifdef _DEBUG
void MainApp::RenderImgui()
{
    const ImGuiViewport* mainViewport = ImGui::GetMainViewport();
    ImGui::SetNextWindowPos(ImVec2(mainViewport->WorkPos.x + mainViewport->WorkSize.x - 12.f, mainViewport->WorkPos.y + 12.f), ImGuiCond_FirstUseEver, ImVec2(1.f, 0.f));
    ImGui::SetNextWindowSize(ImVec2(430.f, 520.f), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowSizeConstraints(ImVec2(320.f, 240.f), ImVec2(FLT_MAX, FLT_MAX));
    ImGui::SetNextWindowCollapsed(true, ImGuiCond_Once);
    if (ImGui::Begin("Settings"))
    {
        ImGui::Text("Tab: %s | Esc: Exit", settingsMode ? "Return to game" : "Mouse / settings");
        if (ImGui::BeginTabBar("SettingsTabs"))
        {
            if (ImGui::BeginTabItem("Options"))
            {
                ImGui::Text("%ls", fps);
                ImGui::Checkbox("Limit to 60 FPS (F8)", &limitFrameRate);
                ImGui::Text("FOV: %d deg | Ctrl +/-: Zoom | Ctrl 0: Reset", cameraFovDegrees);
                ImGui::SetNextItemWidth(120.f);
                ImGui::SliderFloat("Mouse sensitivity", &mouseSensitivity, 0.05f, 1.f, "%.2f");
                auto* gameplayLevel = dynamic_cast<LevelGamePlay*>(gameInstance->GetCurLevel());
                if (gameplayLevel && !trailTest && ImGui::Button("Enter Boss Map"))
                    gameplayLevel->GoBossLevel();
                bool blackOutline = gameInstance->IsActiveBlackOutline();
                if (ImGui::Checkbox("Black outline", &blackOutline))
                    gameInstance->SetActiveBlackOutline(blackOutline);
                bool toon = gameInstance->IsActiveToon();
                bool distortion = gameInstance->IsActiveDistortion();
                bool glow = gameInstance->IsActiveGlow();
                if (ImGui::Checkbox("Toon shading", &toon))
                    gameInstance->SetActiveToon(toon);
                if (ImGui::Checkbox("Distortion", &distortion))
                    gameInstance->SetActiveDistortion(distortion);
                if (ImGui::Checkbox("Glow blur", &glow))
                    gameInstance->SetActiveGlow(glow);

                const LIGHT_DESC* light = gameInstance->GetLightDesc(0);
                if (light && light->eType == LIGHT_DESC::TYPE_DIRECTIONAL)
                {
                    ImGui::Separator();
                    ImGui::TextUnformatted("Directional light");
                    _float4 ambient = light->vAmbient;
                    _float4 diffuse = light->vDiffuse;
                    _float4 specular = light->vSpecular;
                    bool changed = false;
                    if (ImGui::SliderFloat("Ambient", &ambient.x, 0.f, 1.f, "%.2f"))
                    {
                        ambient.y = ambient.z = ambient.x;
                        changed = true;
                    }
                    if (ImGui::ColorEdit3("Diffuse", &diffuse.x, ImGuiColorEditFlags_Float))
                        changed = true;
                    if (ImGui::SliderFloat("Specular", &specular.x, 0.f, 1.f, "%.2f"))
                    {
                        specular.y = specular.z = specular.x;
                        changed = true;
                    }
                    if (changed)
                        gameInstance->SetLightColors(0, ambient, diffuse, specular);
                }
                ImGui::EndTabItem();
            }
            if (ImGui::BeginTabItem("Render passes"))
            {
                renderTargetPreview->Draw(gameInstance);
                ImGui::EndTabItem();
            }
            auto* level = dynamic_cast<LevelGamePlay*>(gameInstance->GetCurLevel());
            if (level && ImGui::BeginTabItem("Trail test"))
            {
                if (trailTest) trailTest->RenderImgui();
                else if (ImGui::Button("Open trail test scene"))
                {
                    auto scene = make_unique<LevelTrailTest>(device.Get(), deviceContext.Get());
                    if (SUCCEEDED(scene->Initialize()))
                    {
                        trailTest = move(scene);
                        settingsMode = true;
                    }
                    else SHOW_ERROR_MESSAGE("Failed to open trail test scene");
                }
                ImGui::EndTabItem();
            }
            if (level && !trailTest && ImGui::BeginTabItem("Gameplay"))
            {
                level->RenderImgui();
                ImGui::EndTabItem();
            }
            ImGui::EndTabBar();
        }
    }
    ImGui::End();
}
#endif

HRESULT MainApp::SetUpStartLevel(const LEVELID eLevelID)
{
    if (FAILED(gameInstance->OpenLevel(LEVEL_LOADING, LevelLoading::Create(device.Get(), deviceContext.Get(), eLevelID))))
        return E_FAIL;
    return S_OK;
}

HRESULT MainApp::ReadyLoadUI()
{
    {
        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_BackGround"), BackGround::Create(device.Get(), deviceContext.Get()))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_Logo"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/resources/Textures/Default_BG.png")))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Shader_VtxPosTex"), Shader::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/ShaderFiles/SpriteEffects.hlsl"), VTX_POSTEX::Elements, VTX_POSTEX::iNumElements))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_VIBuffer_Rect"), VIBufferRect::Create(device.Get(), deviceContext.Get()))))
            return E_FAIL;


        _wstring strLayerTag = TEXT("Layer_Loading_UI");
        BackGround::BACKGROUND_DESC Desc{};
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_BackGround"), LEVEL_GLOBAL, strLayerTag, &Desc)))
            return E_FAIL;

        auto pUI = static_cast<UIObject*>(gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, LEVEL_GLOBAL, TEXT("Layer_Loading_UI")));

        pUI->SetActive(true);
        pUI->SetDepth(2);
    }


    // LoadingBar
    {
        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Shader_VtxPosTex_LoadingBar"), Shader::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/ShaderFiles/LoadingBar.hlsl"), VTX_POSTEX::Elements, VTX_POSTEX::iNumElements))))
            return E_FAIL;


        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_LoadingBG"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/UI/Loading/bar_bg_loading.png")))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_GLOBAL, TEXT("Prototype_Component_Texture_LoadingColor"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/resources/Textures/UI/Loading/bar_loading.png")))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_LoadingBar"), LoadingBar::Create(device.Get(), deviceContext.Get()))))
            return E_FAIL;

        _wstring strLayerTag = TEXT("Layer_LoadingBar");
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_LoadingBar"), LEVEL_GLOBAL, strLayerTag)))
            return E_FAIL;


        auto pObj = static_cast<UIObject*>(gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, LEVEL_GLOBAL, TEXT("Layer_LoadingBar")));
        pObj->SetActive(false);
        pObj->SetDepth(1);
    }


    {
        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_GLOBAL, TEXT("Prototype_GameObject_LoadingColor"), LoadingColor::Create(device.Get(), deviceContext.Get()))))
            return E_FAIL;

        _wstring strLayerTag = TEXT("Layer_LoadingColor");
        if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_GLOBAL, TEXT("Prototype_GameObject_LoadingColor"), LEVEL_GLOBAL, strLayerTag)))
            return E_FAIL;


        auto pObj = static_cast<UIObject*>(gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, LEVEL_GLOBAL, strLayerTag));
        pObj->SetActive(false);
        pObj->SetDepth(0);
    }


    return S_OK;
}

HRESULT MainApp::GenerateTestNavigation()
{
    CreateDirectory(TEXT("../Bin/DataFiles/Tests"), nullptr);
    _ulong dwByte = {};
    HANDLE hFile = CreateFile(TEXT("../Bin/DataFiles/Tests/NavigationSample.dat"), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);

    if (INVALID_HANDLE_VALUE == hFile)
        return E_FAIL;

    _float3     vPoints[3] = {};

    vPoints[0] = _float3(0.f, 0.f, 10.f);
    vPoints[1] = _float3(10.f, 0.f, 0.f);
    vPoints[2] = _float3(0.f, 3.f, 0.f);
    if (!WriteFile(hFile, vPoints, sizeof(vPoints), &dwByte, nullptr) || dwByte != sizeof(vPoints))
    {
        CloseHandle(hFile);
        return E_FAIL;
    }

    vPoints[0] = _float3(0.f, 0.f, 10.f);
    vPoints[1] = _float3(10.f, 0.f, 10.f);
    vPoints[2] = _float3(10.f, 0.f, 0.f);
    if (!WriteFile(hFile, vPoints, sizeof(vPoints), &dwByte, nullptr) || dwByte != sizeof(vPoints))
    {
        CloseHandle(hFile);
        return E_FAIL;
    }

    vPoints[0] = _float3(0.f, 0.f, 20.f);
    vPoints[1] = _float3(10.f, 0.f, 10.f);
    vPoints[2] = _float3(0.f, 0.f, 10.f);
    if (!WriteFile(hFile, vPoints, sizeof(vPoints), &dwByte, nullptr) || dwByte != sizeof(vPoints))
    {
        CloseHandle(hFile);
        return E_FAIL;
    }

    vPoints[0] = _float3(10.f, 0.f, 10.f);
    vPoints[1] = _float3(20.f, 0.f, 0.f);
    vPoints[2] = _float3(10.f, 0.f, 0.f);
    if (!WriteFile(hFile, vPoints, sizeof(vPoints), &dwByte, nullptr) || dwByte != sizeof(vPoints))
    {
        CloseHandle(hFile);
        return E_FAIL;
    }

    CloseHandle(hFile);


    return S_OK;
}

HRESULT MainApp::LoadFonts()
{
    return gameInstance->AddFont(TEXT("Font_147"), TEXT("../Bin/Resources/Fonts/146ex.spritefont"));
}

unique_ptr<MainApp> MainApp::Create()
{
    auto pInst = make_unique<MainApp>();

    if (FAILED(pInst->Initialize()))
    {
        SHOW_ERROR_MESSAGE("Failed to Created : CMainApp");
        return nullptr;
    }

    return pInst;
}

MainApp::~MainApp()
{
    ClipCursor(nullptr);
    while (ShowCursor(TRUE) < 0) {}
#ifdef _DEBUG
    if (ImGui::GetCurrentContext())
        ImGui::DestroyPlatformWindows();
    ResetRef(trailTest);
    ResetRef(renderTargetPreview);
    renderTargetPreview = nullptr;
    if (ImGui::GetCurrentContext())
    {
        if (ImGui::GetIO().BackendRendererUserData)
            ImGui_ImplDX11_Shutdown();
        if (ImGui::GetIO().BackendPlatformUserData)
            ImGui_ImplWin32_Shutdown();
        ImGui::DestroyContext();
    }
#endif

    // 부모 멤버를 먼저 정리한다.

    // 내 맴버를 정리한다.
    gameInstance = nullptr;
    ResetRef(device);
    ResetRef(deviceContext);

    GameInstance::ReleaseEngine();
    EffectManager::DestroyInstance();
    ParticleManager::DestroyInstance();
    MonsterManager::DestroyInstance();
}