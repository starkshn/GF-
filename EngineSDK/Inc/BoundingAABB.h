#pragma once
#include "Bounding.h"

namespace Engine
{

	class BoundingAABB final : public Bounding
	{
	public:
		typedef struct bound_aabb_desc : public Bounding::BOUND_DESC
		{
			_float3	vExtents;
		} BOUND_AABB_DESC;

	public:
		BoundingAABB(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);

	public:
		virtual HRESULT					Initialize(const BOUND_DESC* pBoundDesc);
		virtual void					Update(_fmatrix WorldMatrix) override;
		virtual void					Render(PrimitiveBatch<VertexPositionColor>* pBatch) override;
		virtual _bool					Intersect(Collider::COLLIDER_TYPE eType, Bounding* pOtherBounding) override;
		virtual _bool					Intersect(Collider::COLLIDER_TYPE eType, Bounding* pOtherBounding, HIT_RESULT& HitResult) override;
		virtual _bool					Intersect(_fvector vRayOrigin, _fvector vRayDir, _float& fDist, _float4& vPickingPos) override;


	public:
		const BoundingBox*				GetBounding() const { return boundingBox.get(); }

	public:
		_float3							GetMin()  {  return _float3(boundingBox->Center.x - boundingBox->Extents.x, boundingBox->Center.y - boundingBox->Extents.y, boundingBox->Center.z - boundingBox->Extents.z );  }
		_float3							GetMax()  {  return _float3(boundingBox->Center.x + boundingBox->Extents.x, boundingBox->Center.y + boundingBox->Extents.y, boundingBox->Center.z + boundingBox->Extents.z );  }

	private:
		_bool							IntersectToAABB(BoundingAABB* pOther);

	private:
		unique_ptr<BoundingBox>			originBoundingBox;
		unique_ptr<BoundingBox>			boundingBox;

	public:
		static unique_ptr<BoundingAABB>	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, const BOUND_DESC* pBoundDesc);
		~BoundingAABB() override;
	};

}