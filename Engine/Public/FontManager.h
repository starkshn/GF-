#pragma once
#include "BaseObject.h"

namespace Engine
{

class FontManager final : public BaseObject
{
private:
	FontManager(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual ~FontManager() = default;

public:
	HRESULT				AddFont(const _wstring& strFontTag, const _tchar* pFontFilePath);
	HRESULT				RenderFont(const _wstring& strFontTag, const _tchar* pText, const _float2& vPosition, _fvector vColor, _float fRotation = 0.f, const _float2& vOrigin = _float2(0.f, 0.f));

private:
	ID3D11Device*			device = { nullptr };
	ID3D11DeviceContext*	deviceContext = { nullptr };

	map<const _wstring, class CustomFont*>			fonts;


private:
	class CustomFont*		FindFont(const _wstring& strFontTag);



public:
	static FontManager*		Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual void			Free() override;

};

}