#pragma once
#include "Bounding.h"


namespace Engine
{

	class BoundingOBB final : public Bounding
	{
	public:
		typedef struct bound_obb_desc : public Bounding::BOUND_DESC
		{
			_float3	vExtents;
			_float3	vRotation;
		}BOUND_OBB_DESC;

		typedef struct obbdesc
		{
			_float3	vCenter;
			_float3	vExtentDir[3];
			_float3	vAlignDir[3];

		}OBBDESC;

	public:
		BoundingOBB(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);


	public:
		virtual HRESULT					Initialize(const BOUND_DESC* pBoundDesc);
		virtual void					Update(_fmatrix WorldMatrix) override;
		virtual void					Render(PrimitiveBatch<VertexPositionColor>* pBatch) override;
		virtual _bool					Intersect(Collider::COLLIDER_TYPE eType, Bounding* pOtherBounding) override;
		virtual _bool					Intersect(Collider::COLLIDER_TYPE eType, Bounding* pOtherBounding, HIT_RESULT& HitResult) override;
		virtual _bool					Intersect(_fvector vRayOrigin, _fvector vRayDir, _float& fDist, _float4& vPickingPos) override;


	public:
		const BoundingOrientedBox*		GetBounding() const { return boundingBox.get(); }

	private:
		unique_ptr<BoundingOrientedBox>	originBoundingBox;
		unique_ptr<BoundingOrientedBox>	boundingBox;


	private:
		_bool							IntersectToOBB(BoundingOBB* pTarget);
		OBBDESC							ComputeOBB();

	public:
		static unique_ptr<BoundingOBB>	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, const BOUND_DESC* pBoundDesc);
		~BoundingOBB() override;
	};

}