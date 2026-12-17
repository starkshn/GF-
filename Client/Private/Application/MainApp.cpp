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

#ifdef _DEBUG
Client::ChargeTest Client::chargeTest;
bool Client::playerSliding = true;

namespace
{
    struct ChargeTiming
    {
        double      seconds = 0;
        unsigned    frames = 0;
    };
    ChargeTiming chargeTimes[2];

    struct SceneMonitor
    {
        struct Queries
        {
            Microsoft::WRL::ComPtr<ID3D11Query> disjoint, start, finish;
            bool pending = false;
        };
        Queries slots[6];
        Queries* recording = nullptr;
        LARGE_INTEGER frequency{}, start{};
        double cpuMs = 0, gpuMs = -1;
        bool visible = false, unavailable = false;
        unsigned next = 0;

        void Begin(ID3D11Device* device, ID3D11DeviceContext* context)
        {
            // Never block rendering to read a timestamp.
            auto& q = slots[next];
            if (q.pending)
            {
                D3D11_QUERY_DATA_TIMESTAMP_DISJOINT clock{};
                UINT64 first = 0, last = 0;
                const UINT flags = D3D11_ASYNC_GETDATA_DONOTFLUSH;
                if (context->GetData(q.disjoint.Get(), &clock, sizeof(clock), flags) == S_OK &&
                    context->GetData(q.start.Get(), &first, sizeof(first), flags) == S_OK &&
                    context->GetData(q.finish.Get(), &last, sizeof(last), flags) == S_OK)
                {
                    gpuMs = !clock.Disjoint && clock.Frequency && last >= first ? 1000.0 * (last - first) / clock.Frequency : -1;
                    q.pending = false;
                }
            }
            if (!unavailable && !q.pending)
            {
                if (!q.disjoint)
                {
                    D3D11_QUERY_DESC desc{ D3D11_QUERY_TIMESTAMP_DISJOINT, 0 };
                    unavailable = FAILED(device->CreateQuery(&desc, q.disjoint.GetAddressOf()));
                    desc.Query = D3D11_QUERY_TIMESTAMP;
                    unavailable = unavailable || FAILED(device->CreateQuery(&desc, q.start.GetAddressOf())) ||
                        FAILED(device->CreateQuery(&desc, q.finish.GetAddressOf()));
                }
                if (!unavailable)
                {
                    recording = &q;
                    context->Begin(q.disjoint.Get());
                    context->End(q.start.Get());
                    next = (next + 1) % 6;
                }
            }
            QueryPerformanceFrequency(&frequency);
            QueryPerformanceCounter(&start);
        }

        void End(ID3D11DeviceContext* context)
        {
            LARGE_INTEGER stop{};
            QueryPerformanceCounter(&stop);
            cpuMs = 1000.0 * (stop.QuadPart - start.QuadPart) / frequency.QuadPart;
            if (recording)
            {
                context->End(recording->finish.Get());
                context->End(recording->disjoint.Get());
                recording->pending = true;
                recording = nullptr;
            }
        }
    };
    SceneMonitor monitor;
    const char* outlineModes[] = { "Depth AND Normal", "Depth", "Normal" };
    float modeNotice = 0.f;

    void MoveChargeCamera()
    {
        const ImGuiIO& io = ImGui::GetIO();
        const ImGuiViewport* viewport = ImGui::GetMainViewport();
        auto& camera = chargeTest.camera;
        if (camera.locked || io.WantCaptureMouse || GetForegroundWindow() != g_hWnd ||
            io.MousePos.x < viewport->Pos.x || io.MousePos.y < viewport->Pos.y ||
            io.MousePos.x >= viewport->Pos.x + viewport->Size.x || io.MousePos.y >= viewport->Pos.y + viewport->Size.y)
            return;

        if (ImGui::IsMouseDragging(ImGuiMouseButton_Right) && (io.MouseDelta.x || io.MouseDelta.y))
        {
            camera.yaw += io.MouseDelta.x * mouseSensitivity;
            camera.pitch = max(-89.f, min(89.f, camera.pitch - io.MouseDelta.y * mouseSensitivity));
            chargeTest.viewChanged = true;
        }
        const float yaw = XMConvertToRadians(camera.yaw);
        const float pitch = XMConvertToRadians(camera.pitch);
        const _vector forward = XMVectorSet(sinf(yaw) * cosf(pitch), sinf(pitch), cosf(yaw) * cosf(pitch), 0.f);
        _vector delta = forward * io.MouseWheel * 0.8f;
        if (!io.WantCaptureKeyboard)
        {
            auto down = [](int key) { return (GetAsyncKeyState(key) & 0x8000) != 0; };
            const _vector right = XMVectorSet(cosf(yaw), 0.f, -sinf(yaw), 0.f);
            _vector move = forward * float(down('W') - down('S')) + right * float(down('D') - down('A'));
            move += XMVectorSet(0.f, float(down('E') - down('Q')), 0.f, 0.f);
            delta += XMVector3Normalize(move) * min(io.DeltaTime, 0.1f) * (io.KeyShift ? 15.f : 5.f);
        }
        if (!XMVector3Equal(delta, XMVectorZero()))
        {
            camera.position[0] += XMVectorGetX(delta);
            camera.position[1] += XMVectorGetY(delta);
            camera.position[2] += XMVectorGetZ(delta);
            chargeTest.viewChanged = true;
        }
    }

    void MeasureChargeFrame(float dt)
    {
        static int groups = 0;
        static bool capped = false;
        static bool instanced = true;
        static unsigned warmup = 0;
        if (!chargeTest.active)
        {
            groups = 0;
            return;
        }

        static int lastFov = defaultFovDegrees;
        if (chargeTest.viewChanged || lastFov != cameraFovDegrees)
        {
            chargeTest.viewChanged = false;
            lastFov = cameraFovDegrees;
            chargeTimes[0] = {};
            chargeTimes[1] = {};
            warmup = chargeTest.cycles + 1;
        }
                const bool mode = Renderer::Capture().particleInstancing;
        if (groups != chargeTest.groups || capped != limitFrameRate || instanced != mode || chargeTest.restart)
        {
            if (groups != chargeTest.groups || capped != limitFrameRate)
            {
                chargeTimes[0] = {};
                chargeTimes[1] = {};
            }
            groups = chargeTest.groups;
            capped = limitFrameRate;
            instanced = mode;
            chargeTimes[mode] = {};
            chargeTest.restart = true;
            warmup = chargeTest.cycles + 1;
            return;
        }
        if (chargeTest.cycles <= warmup || dt <= 0.f)
            return;
        auto& sample = chargeTimes[mode];
        sample.seconds += dt;
        ++sample.frames;
    }
}
#endif

bool Client::freezeMonsters = false;
bool Client::torchBillboard = true;
bool Client::dissolveBoss = true;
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
#ifdef _DEBUG
    static bool previousF3 = false, previousF4 = false;
    const bool f3 = (GetAsyncKeyState(VK_F3) & 0x8000) != 0;
    const bool f4 = (GetAsyncKeyState(VK_F4) & 0x8000) != 0;
    if (focused && f3 && !previousF3)
    {
        monitor.visible = !monitor.visible;
        if (!monitor.visible) monitor = {};
    }
    modeNotice = max(0.f, modeNotice - fTimeDelta);
    if (focused && f4 && !previousF4 && !(GetAsyncKeyState(VK_MENU) & 0x8000))
    {
        auto& mode = Renderer::Capture().outlineMode;
        mode = static_cast<unsigned char>((mode + 1) % 3);
        gameInstance->SetActiveBlackOutline(true);
        modeNotice = 1.2f;
    }
    static bool previousF5 = false;
    const bool f5 = (GetAsyncKeyState(VK_F5) & 0x8000) != 0;
    if (focused && f5 && !previousF5)
        showOutlineStrip = !showOutlineStrip;
    previousF5 = f5;
    previousF3 = f3;
    previousF4 = f4;
#endif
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
    const bool fpsKey = (GetAsyncKeyState(VK_F9) & 0x8000) != 0;
    if (focused && fpsKey && !fpsKeyDown)
    {
        showFps = !showFps;
    }
    fpsKeyDown = fpsKey;
    distortionKeyDown = distortionKey;
    glowKeyDown = glowKey;

    static bool wasGameInput = false;
    const bool gameInput = focused && !settingsMode
#ifdef _DEBUG
        && !trailTest && !chargeTest.active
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
    MeasureChargeFrame(fTimeDelta);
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
    if (chargeTest.active) MoveChargeCamera();
    if (trailTest)
    {
        trailTest->UpdateCamera();
        trailTest->RenderFloor();
    }
#endif
#ifdef _DEBUG
    if (monitor.visible) monitor.Begin(device.Get(), deviceContext.Get());
#endif
    gameInstance->Draw();
#ifdef _DEBUG
    if (monitor.visible) monitor.End(deviceContext.Get());
    if (monitor.visible || modeNotice > 0.f)
    {
        const auto& data = Renderer::Capture();
        const auto& io = ImGui::GetIO();
        const auto* vp = ImGui::GetMainViewport();
        ImGui::SetNextWindowPos(ImVec2(vp->Pos.x + 12, vp->Pos.y + 42));
        ImGui::SetNextWindowBgAlpha(0.87f);
        if (ImGui::Begin("Performance Monitor##F3", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoInputs | ImGuiWindowFlags_NoSavedSettings))
        {
            ImGui::Text("F4  Outline: %s", gameInstance->IsActiveBlackOutline() ? outlineModes[data.outlineMode] : "Off");
            if (monitor.visible)
            {
                ImGui::SeparatorText("Performance (F3)");
                ImGui::Text("Debug | %.0f x %.0f | VSync OFF | Cap %s", io.DisplaySize.x, io.DisplaySize.y, limitFrameRate ? "60" : "OFF");
                if (io.Framerate > 0) ImGui::Text("%.1f FPS | %.2f ms/frame", io.Framerate, 1000.0 / io.Framerate);
                ImGui::Text("Scene CPU submit: %.2f ms", monitor.cpuMs);
                if (monitor.gpuMs >= 0) ImGui::Text("Scene GPU (delayed): %.2f ms", monitor.gpuMs);
                else ImGui::TextUnformatted(monitor.unavailable ? "GPU unavailable" : "GPU pending");
                ImGui::Text("Particles: %u | Draw calls: %u", data.particleCount, data.particleDraws);
                ImGui::Text("Instancing: %s", data.particleInstancing ? "ON" : "OFF");
                if (chargeTest.active)
                    for (int i = 0; i < 2; ++i)
                    {
                        const auto& avg = chargeTimes[i];
                        if (avg.seconds > 0) ImGui::Text("%s avg: %.1f FPS (%.1fs)", i ? "ON" : "OFF", avg.frames / avg.seconds, avg.seconds);
                    }
            }
        }
        ImGui::End();
    }
#endif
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

#ifdef _DEBUG
    if (showOutlineStrip)
        renderTargetPreview->DrawOutlineStrip(gameInstance, stripMode == 1, stripSize);
#endif

    if (showFps)
    {
        gameInstance->RenderFont(TEXT("Font_147"), fps, _float2(14.f, 14.f), XMVectorSet(0.f, 0.f, 0.f, 1.f));
        gameInstance->RenderFont(TEXT("Font_147"), fps, _float2(12.f, 12.f), XMVectorSet(1.f, 1.f, 1.f, 1.f));
    }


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
                ImGui::Checkbox("Show FPS (F9)", &showFps);
                ImGui::Checkbox("Render targets (F5)", &showOutlineStrip);
                const char* stripModes[] = { "All Targets", "Target Outline" };
                ImGui::SetNextItemWidth(160.f);
                ImGui::Combo("Target view", &stripMode, stripModes, IM_ARRAYSIZE(stripModes));
                ImGui::SetNextItemWidth(160.f);
                ImGui::SliderInt("Target size", &stripSize, 60, 120, "%d%%", ImGuiSliderFlags_AlwaysClamp);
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
            if (ImGui::BeginTabItem("Capture"))
            {
                auto& capture = Renderer::Capture();
                ImGui::Text("%ls", fps);
                ImGui::Checkbox("Limit to 60 FPS (F8)", &limitFrameRate);
                ImGui::Checkbox("Show FPS (F9)", &showFps);
                ImGui::SeparatorText("Scene");
                ImGui::Checkbox("Freeze monsters and boss", &freezeMonsters);
                ImGui::Checkbox("Red outline", &capture.redOutline);
                ImGui::Checkbox("Green navigation mesh", &capture.showNavigation);
                ImGui::Checkbox("Player sliding", &playerSliding);
                ImGui::SameLine();
                const ImVec4 statusColor = playerSliding ? ImVec4(0.2f, 0.9f, 1.f, 1.f) : ImVec4(1.f, 0.55f, 0.2f, 1.f);
                ImGui::TextColored(statusColor, "%s", playerSliding ? "ON" : "OFF");
                ImGui::SeparatorText("Torch");
                if (ImGui::RadioButton("Fixed", !torchBillboard)) torchBillboard = false;
                ImGui::SameLine();
                if (ImGui::RadioButton("Billboard", torchBillboard)) torchBillboard = true;
                ImGui::SeparatorText("Boss death");
                if (ImGui::RadioButton("Fall and hide", !dissolveBoss)) dissolveBoss = false;
                ImGui::SameLine();
                if (ImGui::RadioButton("Fall and dissolve", dissolveBoss)) dissolveBoss = true;
                ImGui::SeparatorText("Particle rendering");
                if (ImGui::RadioButton("Individual", !capture.particleInstancing)) capture.particleInstancing = false;
                ImGui::SameLine();
                if (ImGui::RadioButton("Instanced", capture.particleInstancing)) capture.particleInstancing = true;
                ImGui::Text("Submitted: %u | Draw calls: %u", capture.particleCount, capture.particleDraws);
                ImGui::EndTabItem();
            }
            if (ImGui::BeginTabItem("Render passes"))
            {
                renderTargetPreview->Draw(gameInstance);
                ImGui::EndTabItem();
            }
            auto* level = dynamic_cast<LevelGamePlay*>(gameInstance->GetCurLevel());
            if ((level || chargeTest.active || chargeTest.requested) && ImGui::BeginTabItem("Particle test"))
            {
                auto& capture = Renderer::Capture();
                ImGui::SeparatorText("Boss | Right hand charge");
                if (chargeTest.active)
                {
                    ImGui::Text("%ls", fps);
                    ImGui::Checkbox("Limit to 60 FPS (F8)", &limitFrameRate);
                    ImGui::SameLine();
                    ImGui::Checkbox("FPS (F9)", &showFps);
                    int total = chargeTest.groups * 4;
                    if (ImGui::SliderInt("Particles", &total, 4, ChargeTest::maxGroups * 4, "%d", ImGuiSliderFlags_AlwaysClamp))
                        chargeTest.groups = max(1, (total + 2) / 4);
                    for (int count : {400, 1000, 5000, 10000, 50000, 100000})
                    {
                        if (count != 400 && count != 10000) ImGui::SameLine();
                        if (ImGui::Button(std::to_string(count).c_str())) chargeTest.groups = count / 4;
                    }
                    ImGui::Text("Glow %d  |  Dust %d", chargeTest.groups, chargeTest.groups * 3);
                    if (ImGui::RadioButton("Individual##charge", !capture.particleInstancing)) capture.particleInstancing = false;
                    ImGui::SameLine();
                    if (ImGui::RadioButton("Instanced##charge", capture.particleInstancing)) capture.particleInstancing = true;
                    ImGui::Text("Scene particles: %u  |  Draw calls: %u", capture.particleCount, capture.particleDraws);
                    ImGui::SeparatorText("Average after one warm-up loop");
                    for (int i = 0; i < 2; ++i)
                    {
                        const auto& sample = chargeTimes[i];
                        const char* label = i ? "Instanced" : "Individual";
                        if (sample.frames)
                            ImGui::Text("%-10s %7.1f FPS  %6.2f ms  (%.1f s)", label, sample.frames / sample.seconds, 1000.0 * sample.seconds / sample.frames, sample.seconds);
                        else ImGui::Text("%-10s --", label);
                    }
                    ImGui::SeparatorText("Camera");
                    auto& camera = chargeTest.camera;
                    ImGui::Checkbox("Lock camera", &camera.locked);
                    ImGui::SameLine();
                    if (ImGui::Button("Reset camera"))
                    {
                        camera = ChargeCamera{};
                        cameraFovDegrees = defaultFovDegrees;
                        chargeTest.viewChanged = true;
                    }
                    ImGui::BeginDisabled(camera.locked);
                    chargeTest.viewChanged |= ImGui::DragFloat3("Position", camera.position, 0.05f, 0.f, 0.f, "%.2f");
                    ImGui::EndDisabled();
                    ImGui::TextWrapped("RMB: look | WASD: move | Q/E: down/up | Shift: fast | Wheel: dolly");
                    ImGui::Separator();
                    if (ImGui::Button("Restart sample")) chargeTest.restart = true;
                    ImGui::SameLine();
                    if (ImGui::Button("End test / play boss")) chargeTest.stop = true;
                }
                else if (chargeTest.requested)
                    ImGui::TextUnformatted("Loading boss arena...");
                else if (ImGui::Button("Open boss particle test"))
                {
                    if (trailTest) ResetRef(trailTest);
                    chargeTest.requested = true;
                    level->GoBossLevel();
                }
                ImGui::EndTabItem();
            }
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
    monitor = {};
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