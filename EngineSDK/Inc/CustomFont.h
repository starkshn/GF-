#pragma once

#pragma push_macro("new")
#undef new
#include "DirectXTK/SpriteFont.h"
#include "DirectXTK/SpriteBatch.h"
#pragma pop_macro("new")
#include "BaseObject.h"

namespace Engine
{

	class CustomFont final : public BaseObject
	{
	public:
		CustomFont(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		~CustomFont() override;
		static unique_ptr<CustomFont>	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, const _tchar* pFontFilePath);
		HRESULT							Initialize(const _tchar* pFontFilePath);
		HRESULT							Render(const _tchar* pText, const _float2& vPosition, _fvector vColor, _float fRotation = 0.f, const _float2& vOrigin = _float2(0.f, 0.f));

	private:
		ComPtr<ID3D11Device>			device;
		ComPtr<ID3D11DeviceContext>		deviceContext;
		unique_ptr<SpriteFont>			font;
		unique_ptr<SpriteBatch>			batch;
	};

}
