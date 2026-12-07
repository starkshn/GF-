#pragma once
#include "BaseObject.h"

namespace Engine
{

	class GameInstance;

	class Height final : public BaseObject
	{
	public:
		// ºä, Á÷±³
		enum D3D_TRANSFORM_STATE { D3DTS_VIEW, D3DTS_PROJ, D3DTS_END,};

	public:
		Height(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);

	public:
		const _float4x4*			GetHeightTransform(D3D_TRANSFORM_STATE eState) { return &transformMatrices[eState]; }
		void						SetUpTransformMatrix(D3D_TRANSFORM_STATE eState, _fmatrix TransformMatrix)  { XMStoreFloat4x4(&transformMatrices[eState], TransformMatrix); }

	public:
		HRESULT						Initialize();
		void						Update();

	public:
		_float						ComputeHeight(_fvector vWorldPos);

	private:
		_float4x4					transformMatrices[D3DTS_END];
		_uint						width{}, height{};
		ComPtr<ID3D11Device>		device;
		ComPtr<ID3D11DeviceContext>	deviceContext;
		ComPtr<ID3D11Texture2D>		texture;
		GameInstance*				gameInstance = nullptr;
		vector<_float>				heights;

	public:
		static unique_ptr<Height>	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		~Height() override;
	};

}