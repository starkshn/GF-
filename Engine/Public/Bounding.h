#pragma once
#include "BaseObject.h"
#include "DebugDraw.h"
#include "Collider.h"

//	1. 각 충돌체 클래스들의 부모 클래스다.
//	2. 원랜 구조체를 쓰면되는 구조체의 부모 구조체가 없더라.

namespace Engine
{

class Bounding abstract : public BaseObject
{
public:
	typedef struct bound_desc
	{

		_float3		vCenter;

	} BOUND_DESC;

protected:
	Bounding(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual ~Bounding() = default;

public:
	virtual HRESULT				Initialize();
	virtual void				Update(_fmatrix WorldMatrix) abstract;
	virtual void				Render(PrimitiveBatch<VertexPositionColor>* pBatchs) abstract;
	virtual _bool				Intersect(Collider::COLLIDER_TYPE eType, Bounding* pOtherBounding) abstract;
	virtual _bool				Intersect(Collider::COLLIDER_TYPE eType, Bounding* pOtherBounding, HIT_RESULT& HitResult) abstract;
	virtual _bool				Intersect(_fvector vRayOrigin, _fvector vRayDir, _float& fDist, _float4& vPickingPos) abstract;


protected:
	void						FillHitResult(Collider::COLLIDER_TYPE eTypeSrc, Collider::COLLIDER_TYPE eTypeDst, Bounding* pSrc, Bounding* pDst, HIT_RESULT& HitResult);

private:
	void						ComputeHitPointSphereAABB(Bounding* pSrc, Bounding* pDst, HIT_RESULT& HitResult);

protected:
	ID3D11Device*				device = nullptr;
	ID3D11DeviceContext*		deviceContext = nullptr;
	_bool						isCollsionEnter = false;

public:
	virtual void				Free() override;
};

}