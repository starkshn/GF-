#include "pch.h"
#include "LevelLogo.h"
#include "GameInstance.h"
#include "LevelLoading.h"
#include "BackGround.h"


LevelLogo::LevelLogo(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    : Level{ pDevice, pContext }
{

}

HRESULT LevelLogo::Initialize()
{
    if (FAILED(ReadyLayerBackGround(TEXT("Layer_BackGround"))))
        return E_FAIL;

    return S_OK;
}

void LevelLogo::Update(const _float& fTimeDelta)
{
    if (GetKeyState(VK_RETURN) & 0x8000)
    {
        {
            auto pObj = static_cast<UIObject*>(gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, LEVEL_GLOBAL, TEXT("Layer_LoadingBar")));
            pObj->SetActive(true);
        }

        {
            auto pObj = static_cast<UIObject*>(gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, LEVEL_GLOBAL, TEXT("Layer_LoadingColor")));
            pObj->SetActive(true);
        }

        gameInstance->OpenLevel(LEVEL_LOADING, LevelLoading::Create(device.Get(), deviceContext.Get(), LEVEL_GAMEPLAY));
    }
}

HRESULT LevelLogo::Render()
{
#ifdef _DEBUG
    SetWindowText(g_hWnd, TEXT("로고레벨입니다."));
#endif

    return S_OK;
}

HRESULT LevelLogo::ReadyLayerBackGround(const _wstring& strLayerTag)
{

    // CBackGround::BACKGROUND_DESC Desc{};

    // 마지막 인자 pArg는 default 로 nullptr이다.
    // 넣을게 있다면 DESC같은거 넣어준다.
    //if (FAILED(m_pGameInstance->AddGameObjectToLayer(_uint(LEVEL_GLOBAL), TEXT("Prototype_GameObject_BackGround"), _uint(LEVEL_LOGO), strLayerTag, &Desc)))
    //    return E_FAIL;S

    return S_OK;
}

unique_ptr<LevelLogo> LevelLogo::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
    auto pInst = make_unique<LevelLogo>(pDevice, pContext);

    if (FAILED(pInst->Initialize()))
    {
        SHOW_ERROR_MESSAGE("Failed to Created : CLevel_Logo");
        return nullptr;
    }

    return pInst;
}

LevelLogo::~LevelLogo() = default;
