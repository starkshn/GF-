// Client.cpp : Defines the entry point for the application.
//

#include "pch.h"
#include "GameControls.h"
#include "framework.h"
#include "Client.h"
#include "MainApp.h"
#include "GameInstance.h"
#include <chrono>
#include <thread>

#ifdef _DEBUG
#include "imgui.h"
#include "imgui_impl_win32.h"
#include "imgui_impl_dx11.h"
#endif

#define MAX_LOADSTRING 100

HINSTANCE   g_hInst;                               
HWND        g_hWnd;
WCHAR       szTitle[MAX_LOADSTRING];
WCHAR       szWindowClass[MAX_LOADSTRING];

ATOM                MyRegisterClass(HINSTANCE hInstance);
BOOL                InitInstance(HINSTANCE, int);
LRESULT CALLBACK    WndProc(HWND, UINT, WPARAM, LPARAM);
INT_PTR CALLBACK    About(HWND, UINT, WPARAM, LPARAM);
static void WaitForNextFrame(int framesPerSecond);

int APIENTRY wWinMain(_In_ HINSTANCE hInstance, _In_opt_ HINSTANCE hPrevInstance, _In_ LPWSTR lpCmdLine, _In_ int       nCmdShow)
{

#ifdef _DEBUG
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
#endif
    

    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);

    unique_ptr<MainApp> pMainApp;

    // Initialize global strings
    LoadStringW(hInstance, IDS_APP_TITLE, szTitle, MAX_LOADSTRING);
    LoadStringW(hInstance, IDC_CLIENT, szWindowClass, MAX_LOADSTRING);
    MyRegisterClass(hInstance);

    // Perform application initialization:
    if (!InitInstance(hInstance, nCmdShow))
    {
        return FALSE;
    }

    pMainApp = MainApp::Create();
    if (nullptr == pMainApp)
        return FALSE;

    GameInstance* pGameInst = GameInstance::GetInstance();
    if (nullptr == pGameInst)
        return FALSE;


    if (FAILED(pGameInst->AddTimer(TEXT("FrameTimer"))))
        return E_FAIL;

    HACCEL hAccelTable = LoadAccelerators(hInstance, MAKEINTRESOURCE(IDC_CLIENT));
    MSG msg = {};

    while (msg.message != WM_QUIT)
    {
        while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE))
        {
            if (msg.message == WM_QUIT)
                break;
            if (!TranslateAccelerator(msg.hwnd, hAccelTable, &msg))
            {
                TranslateMessage(&msg);
                DispatchMessage(&msg);
            }
        }
        if (msg.message == WM_QUIT)
            break;
        if (!IsWindow(g_hWnd))
            continue;

#pragma region FrameLimitOff
        /*
        pGameInst->UpdateTimeDelta(TEXT("FrameTimer"));
        pMainApp->Update(pGameInst->GetTimeDelta(TEXT("FrameTimer")));
        pMainApp->Render();
        */
#pragma endregion

#pragma region FrameLimit60
        if (g_limitFrameRate)
            WaitForNextFrame(60);

        pGameInst->UpdateTimeDelta(TEXT("FrameTimer"));
        pMainApp->Update(pGameInst->GetTimeDelta(TEXT("FrameTimer")));
        pMainApp->Render();
#pragma endregion
    }

    pGameInst = nullptr;
    ResetRef(pMainApp);

    return (int) msg.wParam;
}

static void WaitForNextFrame(int framesPerSecond)
{
    using Clock = chrono::steady_clock;
    const auto frameInterval = chrono::duration_cast<Clock::duration>(chrono::duration<double>(1.0 / framesPerSecond));
    static auto nextFrameTime = Clock::now() + frameInterval;
    static unique_ptr<void, decltype(&CloseHandle)> timer(CreateWaitableTimerExW(nullptr, nullptr, CREATE_WAITABLE_TIMER_HIGH_RESOLUTION, TIMER_MODIFY_STATE | SYNCHRONIZE), &CloseHandle);
    if (!timer)
        timer.reset(CreateWaitableTimerExW(nullptr, nullptr, 0, TIMER_MODIFY_STATE | SYNCHRONIZE));

    // Wait only for the time left until the next frame.
    const double remainingSeconds = chrono::duration<double>(nextFrameTime - Clock::now()).count();
    if (remainingSeconds > 0.0)
    {
        // Windows timer: 10,000,000 ticks per second; negative means relative time.
        constexpr long long timerTicksPerSecond = 10000000;
        LARGE_INTEGER waitTime = {};
        waitTime.QuadPart = -(max)(1LL, static_cast<long long>(remainingSeconds * timerTicksPerSecond));
        if (timer && SetWaitableTimer(timer.get(), &waitTime, 0, nullptr, nullptr, FALSE))
            WaitForSingleObject(timer.get(), INFINITE);
        else
            this_thread::sleep_until(nextFrameTime);
    }

    // Keep the schedule. Start fresh if rendering took too long or the limit was off.
    const auto now = Clock::now();
    nextFrameTime += frameInterval;
    if (nextFrameTime <= now)
        nextFrameTime = now + frameInterval;
}

ATOM MyRegisterClass(HINSTANCE hInstance)
{
    WNDCLASSEXW wcex;

    wcex.cbSize = sizeof(WNDCLASSEX);

    wcex.style          = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc    = WndProc;
    wcex.cbClsExtra     = 0;
    wcex.cbWndExtra     = 0;
    wcex.hInstance      = hInstance;
    wcex.hIcon          = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_CLIENT));
    wcex.hCursor        = LoadCursor(nullptr, IDC_ARROW);
    wcex.hbrBackground  = (HBRUSH)(COLOR_WINDOW+1);
    wcex.lpszMenuName   = MAKEINTRESOURCEW(IDC_CLIENT);
    wcex.lpszClassName  = szWindowClass;
    wcex.hIconSm        = LoadIcon(wcex.hInstance, MAKEINTRESOURCE(IDI_SMALL));

    return RegisterClassExW(&wcex);
}

BOOL InitInstance(HINSTANCE hInstance, int nCmdShow)
{
   // 인스턴스 핸들을 전역 변수에 저장합니다.
   g_hInst = hInstance;
   
   // AdjustWindowRect 함수란? : 위에 bar 제외하고 영역을 제대로 찝어주는 함수이다.
   // http://www.soen.kr/lecture/win32api/reference/Function/AdjustWindowRect.htm#:~:text=AdjustWindowRect%20%ED%95%A8%EC%88%98%EB%8A%94%20%EC%9C%88%EB%8F%84%EC%9A%B0%20%EC%8A%A4%ED%83%80%EC%9D%BC,%EC%98%81%EC%97%AD%EC%9D%84%20%EB%A6%AC%ED%84%B4%ED%95%B4%20%EC%A4%80%EB%8B%A4.
   RECT    rcWindowed = { 0, 0, g_iWinSizeX, g_iWinSizeY };
   AdjustWindowRect(&rcWindowed, WS_OVERLAPPEDWINDOW, TRUE);

   // HWND hWnd = CreateWindowW(szWindowClass, szTitle, WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, 0, CW_USEDEFAULT, 0, nullptr, nullptr, hInstance, nullptr);
   HWND hWnd = CreateWindowW(szWindowClass, szTitle, WS_OVERLAPPEDWINDOW,
       CW_USEDEFAULT, 0, rcWindowed.right - rcWindowed.left, rcWindowed.bottom - rcWindowed.top, nullptr, nullptr, hInstance, nullptr);


   if (!hWnd)
   {
      return FALSE;
   }

   ShowWindow(hWnd, nCmdShow);
   UpdateWindow(hWnd);

   g_hWnd = hWnd;

   return TRUE;
}


#ifdef _DEBUG

// Win32 메시지 처리 함수
extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

#endif

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    if (message == WM_KEYDOWN && (lParam & (1LL << 30)) == 0)
    {
        if (wParam == VK_ESCAPE)
        {
            PostMessage(hWnd, WM_CLOSE, 0, 0);
            return 0;
        }
        if (wParam == VK_TAB)
        {
            Client::g_bSettingsMode = !Client::g_bSettingsMode;
            return 0;
        }
    }
    if (message == WM_ACTIVATEAPP && !wParam)
    {
        Client::g_bSettingsMode = true;
        Client::g_bGameInputEnabled = false;
        ClipCursor(nullptr);
        while (ShowCursor(TRUE) < 0) {}
    }


#ifdef _DEBUG

    if (ImGui::GetCurrentContext() && ImGui_ImplWin32_WndProcHandler(hWnd, message, wParam, lParam))
        return true;

#endif

    switch (message)
    {
    case WM_COMMAND:
        {
            int wmId = LOWORD(wParam);
            // Parse the menu selections:
            switch (wmId)
            {
            case IDM_ABOUT:
                DialogBox(g_hInst, MAKEINTRESOURCE(IDD_ABOUTBOX), hWnd, About);
                break;
            case IDM_EXIT:
                DestroyWindow(hWnd);
                break;
            default:
                return DefWindowProc(hWnd, message, wParam, lParam);
            }
        }
        break;
    case WM_PAINT:
        {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hWnd, &ps);
            EndPaint(hWnd, &ps);
        }
        break;
    case WM_DESTROY:
        PostQuitMessage(0);
        break;
    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
}

// Message handler for about box.
INT_PTR CALLBACK About(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    UNREFERENCED_PARAMETER(lParam);
    switch (message)
    {
    case WM_INITDIALOG:
        return (INT_PTR)TRUE;

    case WM_COMMAND:
        if (LOWORD(wParam) == IDOK || LOWORD(wParam) == IDCANCEL)
        {
            EndDialog(hDlg, LOWORD(wParam));
            return (INT_PTR)TRUE;
        }
        break;
    }
    return (INT_PTR)FALSE;
}
