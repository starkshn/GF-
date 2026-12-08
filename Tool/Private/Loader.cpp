#include "Loader.h"
#include "GameInstance.h"
#include "VIBufferTempWater.h"
#include "TempWater.h"
#include "ToolCamera.h"
#include "VIBufferTerrain.h"
#include "ToolTerrain.h"
#include "ToolMainCamera.h"

Loader::Loader(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    : device{ pDevice }
    , deviceContext{ pContext }
    , gameInstance{ GameInstance::GetInstance() }
{
}


_uint APIENTRY LoadingMain(void* pArg)
{
    Loader* pLoader = static_cast<Loader*>(pArg);

    // 비정상 종료 일때 return 1을 해준다.
    if (FAILED(pLoader->Loading()))
        return 1;

    return 0;
}

HRESULT Loader::Initialize(LEVELID eNextLevelID)
{
    nextLevelID = eNextLevelID;

    InitializeCriticalSection(&criticalSection);

    hThread = (HANDLE)_beginthreadex(nullptr, 0, LoadingMain, this, 0, nullptr);

    if (0 == hThread)
        return E_FAIL;

    return S_OK;
}

#ifdef _DEBUG

void Loader::Show_Debug()
{
    SetWindowText(g_hWnd, loadingText);
}

#endif

HRESULT Loader::Loading()
{
    EnterCriticalSection(&criticalSection);

    CoInitializeEx(nullptr, 0);

    HRESULT hr = {};

    switch (nextLevelID)
    {
    case Tool::LEVEL_TOOL:
        hr = Loading_Level_Tool();
        break;
    case Tool::LEVEL_END:
        break;
    default:
        break;
    }

    LeaveCriticalSection(&criticalSection);

    return S_OK;
}

HRESULT Loader::Loading_Level_Tool()
{
    lstrcpy(loadingText, TEXT("텍스쳐를 로딩중입니다."));

    /* For.Prototype_Component_Texture_Logo */
    {
        // TempWater Tex
        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_TOOL, TEXT("Prototype_Component_Texture_Water"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/resources/Textures/water.jpg")))))
            return E_FAIL;

        // Terrain Tex
        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_TOOL, TEXT("Prototype_Component_Texture_Terrain"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/resources/Textures/Terrain/Tile0.jpg")))))
            return E_FAIL;
    }

    lstrcpy(loadingText, TEXT("사운드를 로딩중입니다."));

    lstrcpy(loadingText, TEXT("쉐이더를 로딩중입니다."));

    // Shader 로드
    {
        // 실제 Shader 로드 코드
        {
            if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_TOOL, TEXT("Prototype_Component_Shader_VtxNorTex_TempWater"), Shader::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/ShaderFiles/ShaderVtxNorTexTempWater.hlsl"), VTX_NORTEX::Elements, VTX_NORTEX::iNumElements))))
                return E_FAIL;


            if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_TOOL, TEXT("Prototype_Component_Shader_VtxNorTex"), Shader::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/ShaderFiles/TexturedSurface.hlsl"), VTX_NORTEX::Elements, VTX_NORTEX::iNumElements))))
                return E_FAIL;
        }
    }

    lstrcpy(loadingText, TEXT("모델(을)를 로딩중입니다."));


    // 컴포넌트로 들어갈 VIBuffer_Rect 로드
    {
        // For. Prototype_Component_VIBuffer_TempWater
        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_TOOL, TEXT("Prototype_Component_VIBuffer_TempWater"), VIBufferTempWater::Create(device.Get(), deviceContext.Get()))))
            return E_FAIL;

        // For. Prototype_Component_VIBuffer_Terrain
        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_TOOL, TEXT("Prototype_Component_VIBuffer_Terrain"), VIBufferTerrain::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/resources/Textures/Terrain/Height.bmp")))))
            return E_FAIL;
    }

    lstrcpy(loadingText, TEXT("객체원형(을)를 로딩중입니다."));


    // 실제 객체 원형 로드
    {

        // Test Camera
        // if (FAILED(m_pGameInst->Add_Prototype(LEVEL_TOOL, TEXT("Prototype_GameObject_Camera"), CTool_Camera::Create(m_pDevice, m_pContext))))
        //     return E_FAIL;

        // Main Camera



        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_TOOL, TEXT("Prototype_GameObject_Camera"), ToolMainCamera::Create(device.Get(), deviceContext.Get()))))
            return E_FAIL;


        // Water
        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_TOOL, TEXT("Prototype_GameObject_TempWater"), TempWater::Create(device.Get(), deviceContext.Get()))))
            return E_FAIL;



        // Terrain
        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_TOOL, TEXT("Prototype_GameObject_Terrain"), ToolTerrain::Create(device.Get(), deviceContext.Get()))))
            return E_FAIL;
    }

    lstrcpy(loadingText, TEXT("로딩이 완료되었습니다."));

    isFinished = true;

    return S_OK;
}



unique_ptr<Loader> Loader::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, LEVELID eNextLevelID)
{
    auto pInst = make_unique<Loader>(pDevice, pContext);

    if (FAILED(pInst->Initialize(eNextLevelID)))
    {
        SHOW_ERROR_MESSAGE("Failed to Created : CLoader");
        return nullptr;
    }

    return pInst;
}

Loader::~Loader()
{

    WaitForSingleObject(hThread, INFINITE);

    CloseHandle(hThread);
    // _endthread();

    // 끝으로 초기화 함수가 호출 되는 과정에서 할당된 리소스들이 존재하는데, 다음 함수를 사용해서 이를 반환 해야한다.
    DeleteCriticalSection(&criticalSection);

    ResetRef(device);
    ResetRef(deviceContext);
    gameInstance = nullptr;
}
