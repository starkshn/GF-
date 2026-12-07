#pragma once
#include "BaseObject.h"

namespace Engine
{

	class Shadow final : public BaseObject
	{
	public:
		enum D3D_TRANSFORM_STATE { D3DTS_VIEW, D3DTS_PROJ, D3DTS_END, };


	public:
		Shadow(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);

	public:
		const _float4x4*			GetShadowTransform(D3D_TRANSFORM_STATE eState)
		{ return &transformMatrices[eState]; }

	public:
		void						SetUpTransformMatrix(D3D_TRANSFORM_STATE eState, _fmatrix TransformMatrix)
		{ XMStoreFloat4x4(&transformMatrices[eState], TransformMatrix); }

	public:
		HRESULT						Initialize();
		void						Update();

	private:
		_float4x4					transformMatrices[D3DTS_END];
		_uint						width{}, height{};
		ComPtr<ID3D11Device>		device;
		ComPtr<ID3D11DeviceContext>	deviceContext;

	public:
		static unique_ptr<Shadow>	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		~Shadow() override;
	};

}