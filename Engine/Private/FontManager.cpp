#include "FontManager.h"
#include "CustomFont.h"

FontManager::FontManager(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    device(pDevice),
    deviceContext(pContext)
{
    SafeAddRef(deviceContext);
    SafeAddRef(device);
}

HRESULT FontManager::AddFont(const _wstring& strFontTag, const _tchar* pFontFilePath)
{
    if (nullptr != FindFont(strFontTag))
        return E_FAIL;

    auto pFont = CustomFont::Create(device, deviceContext, pFontFilePath);
    if (nullptr == pFont)
        return E_FAIL;

    fonts.emplace(strFontTag, move(pFont));

    return S_OK;
}

HRESULT FontManager::RenderFont(const _wstring& strFontTag, const _tchar* pText, const _float2& vPosition, _fvector vColor, _float fRotation, const _float2& vOrigin)
{
    CustomFont* pFont = FindFont(strFontTag);
    if (nullptr == pFont)
        return E_FAIL;


    return pFont->Render(pText, vPosition, vColor, fRotation, vOrigin);
}

CustomFont* FontManager::FindFont(const _wstring& strFontTag)
{
    auto	iter = fonts.find(strFontTag);

    if (iter == fonts.end())
        return nullptr;

    return iter->second.get();
}

unique_ptr<FontManager> FontManager::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
    return make_unique<FontManager>(pDevice, pContext);
}

FontManager::~FontManager()
{

    for (auto& Pair : fonts)
        ResetRef(Pair.second);

    fonts.clear();

    SafeRelease(deviceContext);
    SafeRelease(device);
}
