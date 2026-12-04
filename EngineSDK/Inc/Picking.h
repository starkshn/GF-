#pragma once
#include "BaseObject.h"

namespace Engine
{

class GameInstance;

class Picking final : public BaseObject
{
private:
	Picking(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual ~Picking() = default;

public:
	HRESULT					Initialize(HWND hWnd);
	void					Update();

public:
	_bool					IsPicked(_Inout_ _float4* pWorldPos);

	D3D11_VIEWPORT			GetViewPortDesc();
private:
	HWND					windowHandle = {};
	_uint					width;
	_uint					height;
	ID3D11Device*			device = nullptr;
	ID3D11DeviceContext*	deviceContext = nullptr;
	ID3D11Texture2D*		pickingTexture = nullptr;
	GameInstance*			gameInstance = nullptr;

public:
	static Picking*		Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, HWND hwnd);
	virtual void			Free() override;
};

}