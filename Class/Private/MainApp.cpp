#include "MainApp.h"
#include "GameInstance.h"
#include "LevelLoading.h"

MainApp::MainApp()
    : gameInstance{ GameInstance::GetInstance() }
{
    SafeAddRef(gameInstance);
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

    if (FAILED(SetUp_StartLevel(LEVEL_TOOL)))
        return E_FAIL;

    gameInstance->SetSceneBlurEnabled(true);

    return S_OK;
}

void MainApp::Update(const _float& fTimeDelta)
{
    if (nullptr != gameInstance)
        gameInstance->UpdateEngine(fTimeDelta);
}

HRESULT MainApp::Render()
{
    if (nullptr == gameInstance)
        return E_FAIL;

    if (FAILED(gameInstance->BeginFrame()))
        return E_FAIL;

    gameInstance->Draw();

    if (FAILED(gameInstance->EndFrame()))
        return E_FAIL;

    return S_OK;
}

HRESULT MainApp::SetUp_StartLevel(const LEVELID eLevelID)
{
    if (FAILED(gameInstance->OpenLevel(Tool::LEVEL_LOADING, LevelLoading::Create(device, deviceContext, eLevelID))))
        return E_FAIL;
    return S_OK;
}

MainApp* MainApp::Create()
{
    MainApp* pInst = new MainApp();
    
    if (FAILED(pInst->Initialize()))
    {
        SHOW_ERROR_MESSAGE("Failed to Created : CMainApp");
        SafeRelease(pInst);
    }

    return pInst;
}

void MainApp::Free()
{

    // 부모 멤버를 먼저 정리한다.
    __super::Free();

    // 내 맴버를 정리한다.
    SafeRelease(gameInstance);
    SafeRelease(device);
    SafeRelease(deviceContext);
    
    GameInstance::ReleaseEngine();
}