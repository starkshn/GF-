#pragma once
#include "BaseObject.h"
#include "CustomFont.h"

namespace Engine
{

	class FontManager final : public BaseObject
	{
	public:
		FontManager(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);

	public:
		HRESULT										AddFont(const _wstring& strFontTag, const _tchar* pFontFilePath);
		HRESULT										RenderFont(const _wstring& strFontTag, const _tchar* pText, const _float2& vPosition, _fvector vColor, _float fRotation = 0.f, const _float2& vOrigin = _float2(0.f, 0.f));

	private:
		ComPtr<ID3D11Device>						device;
		ComPtr<ID3D11DeviceContext>					deviceContext;

		map<const _wstring, unique_ptr<CustomFont>>	fonts;


	private:
		class CustomFont*							FindFont(const _wstring& strFontTag);



	public:
		static unique_ptr<FontManager>				Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		~FontManager() override;

	};

}