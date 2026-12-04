#include "CustomFont.h"

CustomFont::CustomFont(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    device(pDevice),
    deviceContext(pContext)
{
    SafeAddRef(device);
    SafeAddRef(deviceContext);
}

HRESULT CustomFont::Initialize(const _tchar* pFontFilePath)
{
    font = new SpriteFont(device, pFontFilePath);

    batch = new SpriteBatch(deviceContext);

    return S_OK;
}

HRESULT CustomFont::Render(const _tchar* pText, const _float2& vPosition, _fvector vColor, _float fRotation, const _float2& vOrigin)
{
    // 241115 기준으로 POINT INSTANCE에서 GS를 사용중이기 때문에 내가 직접만든 쉐이더를 통해서 Font는 렌더하지 않아 GS를 쓰지 않겠다고 명시함
    deviceContext->GSSetShader(nullptr, nullptr, 0);

    batch->Begin();

    font->DrawString(batch, pText, vPosition, vColor, fRotation, vOrigin);

    batch->End();

    return S_OK;
}

unique_ptr<CustomFont> CustomFont::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, const _tchar* pFontFilePath)
{
    auto pInstance = make_unique<CustomFont>(pDevice, pContext);

    if (FAILED(pInstance->Initialize(pFontFilePath)))
    {
        SHOW_ERROR_MESSAGE("Failed to Created : CCustomFont");
        return nullptr;
    }

    return pInstance;
}

CustomFont::~CustomFont()
{

    SafeRelease(deviceContext);
    SafeRelease(device);

    SafeDelete(font);
    SafeDelete(batch);
}
