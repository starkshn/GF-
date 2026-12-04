#pragma once
#include "Component.h"


namespace Engine
{

class Shader;
class VIBufferColCube;
class Transform;

class ENGINE_API ColBoundingBox : public Component
{
private:
	ColBoundingBox(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	ColBoundingBox(const ColBoundingBox& Prototype);
	virtual ~ColBoundingBox() override = default;


public:
	virtual HRESULT						InitializePrototype(BaseObject* pShader, BaseObject* pVIBuffer);
	virtual HRESULT						Initialize(void* pArg) override;

public:
	void								Update_Bouding_Box(Transform* pTransform);
	HRESULT								Render_Bounding_Box(Transform* pTransform, _matrix viewMat, _matrix projMat);

public:
	_bool								Check_Picking(_fvector vRayOrigin, _fvector vRayDir, _float& fDist, _float4& vPickingPos);
	_bool								IsUsePicking() { return usePicking; }
	void								SetUsePicking(_bool bUse) { usePicking = bUse; }

	void								SetCurrentPick(_bool bPicked) { curPicked = bPicked; }

private:
	Shader*							shaderCom = nullptr;
	VIBufferColCube*					viBufferCom = nullptr;
	ID3D11RasterizerState*				defaultRasterizerState = nullptr;

private:
	DirectX::BoundingBox				boundingBox;

private:
	_bool								usePicking = true;
	_bool								curPicked = false;


public:
	static ColBoundingBox*				Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, BaseObject* pShader, BaseObject* pVIBuffer);
	virtual Component*					Clone(void* pArg) override;
	virtual void						Free() override;
};

}