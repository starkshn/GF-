#pragma once
#include "Bounding.h"

namespace Engine
{

	class SphereBounds final : public Bounding
	{
	public:
		typedef struct bound_sphere_desc : public Bounding::BOUND_DESC
		{
			_float	fRadius;
		}BOUND_SPHERE_DESC;

	public:
		SphereBounds(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);

	public:
		virtual HRESULT					Initialize(const BOUND_DESC* pBoundDesc);
		virtual void					Update(_fmatrix WorldMatrix) override;
		virtual void					Render(PrimitiveBatch<VertexPositionColor>* pBatch) override;
		virtual _bool					Intersect(Collider::COLLIDER_TYPE eType, Bounding* pOtherBounding) override;
		virtual _bool					Intersect(Collider::COLLIDER_TYPE eType, Bounding* pOtherBounding, HIT_RESULT& HitResult) override;
		virtual _bool					Intersect(_fvector vRayOrigin, _fvector vRayDir, _float& fDist, _float4& vPickingPos) override;



	public:
		const BoundingSphere*			GetBounding() const { return boundingBox.get(); }

	private:
		unique_ptr<BoundingSphere>		originBoundingBox;
		unique_ptr<BoundingSphere>		boundingBox;

	public:
		static unique_ptr<SphereBounds>	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, const BOUND_DESC* pBoundDesc);
		~SphereBounds() override;
	};

}