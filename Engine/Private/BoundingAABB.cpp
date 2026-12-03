#include "BoundingAABB.h"
#include "BoundingOBB.h"
#include "SphereBounds.h"

#include <DirectXCollision.h> // BoundingBox 정의
#include <DirectXMath.h>      // FXMVECTOR 및 XMVector 관련 함수

BoundingAABB::BoundingAABB(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: 
	Bounding(pDevice, pContext)
{
}

HRESULT BoundingAABB::Initialize(const BOUND_DESC* pBoundDesc)
{
	const BOUND_AABB_DESC* pDesc = static_cast<const BOUND_AABB_DESC*>(pBoundDesc);

	originBoundingBox = new BoundingBox(pDesc->vCenter, pDesc->vExtents);
	boundingBox = new BoundingBox(*originBoundingBox);

    return S_OK;
}

void BoundingAABB::Update(_fmatrix WorldMatrix)
{
	_matrix			TransformMatrix = WorldMatrix;

	TransformMatrix.r[0] = XMVectorSet(1.f, 0.f, 0.f, 0.f) * XMVector3Length(TransformMatrix.r[0]);
	TransformMatrix.r[1] = XMVectorSet(0.f, 1.f, 0.f, 0.f) * XMVector3Length(TransformMatrix.r[1]);
	TransformMatrix.r[2] = XMVectorSet(0.f, 0.f, 1.f, 0.f) * XMVector3Length(TransformMatrix.r[2]);

	originBoundingBox->Transform(*boundingBox, TransformMatrix);
}

void BoundingAABB::Render(PrimitiveBatch<VertexPositionColor>* pBatch)
{
	DX::Draw(pBatch, *boundingBox, isCollsionEnter == true ? XMVectorSet(1.f, 0.f, 0.f, 1.f) : XMVectorSet(0.f, 1.f, 0.f, 1.f));
}

_bool BoundingAABB::Intersect(Collider::COLLIDER_TYPE eType, Bounding* pOtherBounding)
{
	isCollsionEnter = false;

	switch (eType)
	{
	case Collider::TYPE_AABB:
		isCollsionEnter = boundingBox->Intersects(*static_cast<BoundingAABB*>(pOtherBounding)->GetBounding());
		// m_bIsCollsionEnter = IntersectToAABB(static_cast<CBoundingAABB*>(pOtherBounding)->GetBounding());
		break;

	case Collider::TYPE_OBB:
		isCollsionEnter = boundingBox->Intersects(*static_cast<BoundingOBB*>(pOtherBounding)->GetBounding());
		break;

	case Collider::TYPE_SPHERE:
		isCollsionEnter = boundingBox->Intersects(*static_cast<SphereBounds*>(pOtherBounding)->GetBounding());
		break;
	}

	return isCollsionEnter;
}

_bool BoundingAABB::Intersect(Collider::COLLIDER_TYPE eType, Bounding* pOtherBounding, HIT_RESULT& HitResult)
{
	isCollsionEnter = false;

	switch (eType)
	{
	case Collider::TYPE_AABB:
		isCollsionEnter = boundingBox->Intersects(*static_cast<BoundingAABB*>(pOtherBounding)->GetBounding());
		// m_bIsCollsionEnter = IntersectToAABB(static_cast<CBoundingAABB*>(pOtherBounding)->GetBounding());
		break;

	case Collider::TYPE_OBB:
		isCollsionEnter = boundingBox->Intersects(*static_cast<BoundingOBB*>(pOtherBounding)->GetBounding());
		break;

	case Collider::TYPE_SPHERE:
		isCollsionEnter = boundingBox->Intersects(*static_cast<SphereBounds*>(pOtherBounding)->GetBounding());
		break;
	}

	return isCollsionEnter;
}

_bool BoundingAABB::Intersect(_fvector vRayOrigin, _fvector vRayDir, _float& fDist, _float4& vPickingPos)
{
	// 방향 벡터 정규화 (필수)
	_vector vRayNorDir = XMVector3Normalize(vRayDir);	

	// Ray ray;
	if (boundingBox->Intersects(vRayOrigin, vRayNorDir, fDist))
		return true;
	return false;
}

_bool BoundingAABB::IntersectToAABB(BoundingAABB* pOther)
{
	_float3		vSrcMin, vSrcMax, vDstMin, vDstMax;

	vSrcMin = _float3(boundingBox->Center.x - boundingBox->Extents.x, boundingBox->Center.y - boundingBox->Extents.y, boundingBox->Center.z - boundingBox->Extents.z);
	vSrcMax = _float3(boundingBox->Center.x + boundingBox->Extents.x, boundingBox->Center.y + boundingBox->Extents.y, boundingBox->Center.z + boundingBox->Extents.z);

	vDstMin = _float3(pOther->boundingBox->Center.x - pOther->boundingBox->Extents.x, pOther->boundingBox->Center.y - pOther->boundingBox->Extents.y, pOther->boundingBox->Center.z - pOther->boundingBox->Extents.z);
	vDstMax = _float3(pOther->boundingBox->Center.x + pOther->boundingBox->Extents.x, pOther->boundingBox->Center.y = pOther->boundingBox->Extents.y, pOther->boundingBox->Center.z + pOther->boundingBox->Extents.z);

	// 너비가 곂치지 않았나?
	if (min(vSrcMax.x, vDstMax.x) < max(vSrcMin.x, vDstMin.x))
		return false;

	// 높이가 곂치지 않았나?
	if (min(vSrcMax.y, vDstMax.y) < max(vSrcMin.y, vDstMin.y))
		return false;

	// 깊이가 곂치지 않았나?
	if (min(vSrcMax.z, vDstMax.z) < max(vSrcMin.z, vDstMin.z))
		return false;

	return true;
}

BoundingAABB* BoundingAABB::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, const BOUND_DESC* pBoundDesc)
{
	BoundingAABB* pInstance = new BoundingAABB(pDevice, pContext);

	if (FAILED(pInstance->Initialize(pBoundDesc)))
	{
		SHOW_ERROR_MESSAGE("Failed to Created : CBoundingAABB");
		SafeRelease(pInstance);
	}
	return pInstance;
}

void BoundingAABB::Free()
{
    __super::Free();

    SafeDelete(originBoundingBox);
    SafeDelete(boundingBox);
}
