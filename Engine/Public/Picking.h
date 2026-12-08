#pragma once
#include "BaseObject.h"

namespace Engine
{

	class GameInstance;

	class Picking final : public BaseObject
	{
	public:
		Picking(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		~Picking() override;
		static unique_ptr<Picking>	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, HWND hwnd);
		HRESULT						Initialize(HWND hWnd);
		void						Update();
		_bool						IsPicked(_Inout_ _float4* pWorldPos);
		D3D11_VIEWPORT				GetViewPortDesc();

	private:
		HWND						windowHandle = {};
		_uint						width;
		_uint						height;
		ComPtr<ID3D11Device>		device;
		ComPtr<ID3D11DeviceContext>	deviceContext;
		ComPtr<ID3D11Texture2D>		pickingTexture;
		GameInstance*				gameInstance = nullptr;
	};

}
