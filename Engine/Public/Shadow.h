#pragma once
#include "BaseObject.h"

namespace Engine
{

class Shadow final : public BaseObject
{
public:
	enum D3D_TRANSFORM_STATE { D3DTS_VIEW, D3DTS_PROJ, D3DTS_END, };


private:
	Shadow(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual ~Shadow() = default;

public:
	const _float4x4* GetShadowTransform(D3D_TRANSFORM_STATE eState)
	{ return &transformMatrices[eState]; }

public:
	void SetUpTransformMatrix(D3D_TRANSFORM_STATE eState, _fmatrix TransformMatrix)
	{ XMStoreFloat4x4(&transformMatrices[eState], TransformMatrix); }

public:
	HRESULT						Initialize();
	void						Update();

private:
	_float4x4					transformMatrices[D3DTS_END];
	_uint						width{}, height{};
	ID3D11Device*				device = nullptr;
	ID3D11DeviceContext*		deviceContext = nullptr;

public:
	static Shadow*				Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual void				Free() override;
};

}