#pragma once
#include "BaseObject.h"

namespace Engine
{

class CustomFont final : public BaseObject
{
private:
	CustomFont(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual ~CustomFont() = default;

public:
	HRESULT					Initialize(const _tchar* pFontFilePath);
	HRESULT					Render(const _tchar* pText, const _float2& vPosition, _fvector vColor, _float fRotation = 0.f, const _float2& vOrigin = _float2(0.f, 0.f));

private:
	ID3D11Device*			device = nullptr;
	ID3D11DeviceContext*	deviceContext = nullptr;
	SpriteFont*				font = nullptr;
	SpriteBatch*			batch = nullptr;

public:

	static CustomFont*		Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, const _tchar* pFontFilePath);
	virtual void			Free() override;
};

}