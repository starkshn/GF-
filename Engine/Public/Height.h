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
	
private:
	Height(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual ~Height() = default;

public:
	const _float4x4*		GetHeightTransform(D3D_TRANSFORM_STATE eState) { return &transformMatrices[eState]; }
	void					SetUpTransformMatrix(D3D_TRANSFORM_STATE eState, _fmatrix TransformMatrix)  { XMStoreFloat4x4(&transformMatrices[eState], TransformMatrix); }

public:
	HRESULT					Initialize();
	void					Update();

public:
	_float					ComputeHeight(_fvector vWorldPos);

private:
	_float4x4				transformMatrices[D3DTS_END];
	_uint					width{}, height{};
	ID3D11Device*			device = nullptr;
	ID3D11DeviceContext*	deviceContext = nullptr;
	ID3D11Texture2D*		texture = nullptr;
	GameInstance*			gameInstance = nullptr;
	_float*					heights = nullptr;

public:
	static Height*			Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual void			Free() override;
};

}