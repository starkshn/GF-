#include "BoundingOBB.h"
#include "BoundingAABB.h"
#include "SphereBounds.h"


BoundingOBB::BoundingOBB(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    : Bounding{ pDevice, pContext }
{
}

HRESULT BoundingOBB::Initialize(const BOUND_DESC* pBoundDesc)
{
	const BOUND_OBB_DESC* pDesc = static_cast<const BOUND_OBB_DESC*>(pBoundDesc);

	_float4		vRotation;
	XMStoreFloat4(&vRotation, XMQuaternionRotationRollPitchYaw(pDesc->vRotation.x, pDesc->vRotation.y, pDesc->vRotation.z));

	originBoundingBox = new BoundingOrientedBox(pDesc->vCenter, pDesc->vExtents, vRotation);
	boundingBox = new BoundingOrientedBox(*originBoundingBox);

	return S_OK;
}

void BoundingOBB::Update(_fmatrix WorldMatrix)
{
	originBoundingBox->Transform(*boundingBox, WorldMatrix);
}

void BoundingOBB::Render(PrimitiveBatch<VertexPositionColor>* pBatch)
{
	DX::Draw(pBatch, *boundingBox, isCollsionEnter == true ? XMVectorSet(1.f, 0.f, 0.f, 1.f) : XMVectorSet(0.f, 1.f, 0.f, 1.f));
}

_bool BoundingOBB::Intersect(Collider::COLLIDER_TYPE eType, Bounding* pOtherBounding)
{
	isCollsionEnter = false;

	switch (eType)
	{
	case Collider::TYPE_AABB:
		isCollsionEnter = boundingBox->Intersects(*static_cast<BoundingAABB*>(pOtherBounding)->GetBounding());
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

_bool BoundingOBB::Intersect(Collider::COLLIDER_TYPE eType, Bounding* pOtherBounding, HIT_RESULT& HitResult)
{
	isCollsionEnter = false;

	switch (eType)
	{
	case Collider::TYPE_AABB:
		isCollsionEnter = boundingBox->Intersects(*static_cast<BoundingAABB*>(pOtherBounding)->GetBounding());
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

_bool BoundingOBB::Intersect(_fvector vRayOrigin, _fvector vRayDir, _float& fDist, _float4& vPickingPos)
{
	return _bool();
}

_bool BoundingOBB::IntersectToOBB(BoundingOBB* pTarget)
{
	isCollsionEnter = false;

	OBBDESC		OBBDesc[2];

	OBBDesc[0] = ComputeOBB();
	OBBDesc[1] = pTarget->ComputeOBB();

	_float		fLength[3] = {};

	for (size_t i = 0; i < 2; i++)
	{
		for (size_t j = 0; j < 3; j++)
		{
			_vector	vCenterDir = XMLoadFloat3(&OBBDesc[1].vCenter) - XMLoadFloat3(&OBBDesc[0].vCenter);

			fLength[0] = fabs(XMVectorGetX(XMVector3Dot(vCenterDir, XMLoadFloat3(&OBBDesc[i].vAlignDir[j]))));

			fLength[1] = fabs(XMVectorGetX(XMVector3Dot(XMLoadFloat3(&OBBDesc[0].vExtentDir[0]), XMLoadFloat3(&OBBDesc[i].vAlignDir[j])))) +
				fabs(XMVectorGetX(XMVector3Dot(XMLoadFloat3(&OBBDesc[0].vExtentDir[1]), XMLoadFloat3(&OBBDesc[i].vAlignDir[j])))) +
				fabs(XMVectorGetX(XMVector3Dot(XMLoadFloat3(&OBBDesc[0].vExtentDir[2]), XMLoadFloat3(&OBBDesc[i].vAlignDir[j]))));

			fLength[2] = fabs(XMVectorGetX(XMVector3Dot(XMLoadFloat3(&OBBDesc[1].vExtentDir[0]), XMLoadFloat3(&OBBDesc[i].vAlignDir[j])))) +
				fabs(XMVectorGetX(XMVector3Dot(XMLoadFloat3(&OBBDesc[1].vExtentDir[1]), XMLoadFloat3(&OBBDesc[i].vAlignDir[j])))) +
				fabs(XMVectorGetX(XMVector3Dot(XMLoadFloat3(&OBBDesc[1].vExtentDir[2]), XMLoadFloat3(&OBBDesc[i].vAlignDir[j]))));

			if (fLength[0] > fLength[1] + fLength[2])
				return isCollsionEnter;
		}
	}

	return isCollsionEnter = true;
}

BoundingOBB::OBBDESC BoundingOBB::ComputeOBB()
{
	OBBDESC		OBBDesc{};

	_float3		vPoints[8];

	boundingBox->GetCorners(vPoints);

	OBBDesc.vCenter = boundingBox->Center;

	_float3		vAxis[3] = {};

	XMStoreFloat3(&vAxis[0], XMLoadFloat3(&vPoints[5]) - XMLoadFloat3(&vPoints[4]));
	XMStoreFloat3(&vAxis[1], XMLoadFloat3(&vPoints[7]) - XMLoadFloat3(&vPoints[4]));
	XMStoreFloat3(&vAxis[2], XMLoadFloat3(&vPoints[0]) - XMLoadFloat3(&vPoints[4]));

	for (size_t i = 0; i < 3; i++)
		XMStoreFloat3(&OBBDesc.vExtentDir[i], XMLoadFloat3(&vAxis[i]) * 0.5f);

	for (size_t i = 0; i < 3; i++)
		XMStoreFloat3(&OBBDesc.vAlignDir[i], XMVector3Normalize(XMLoadFloat3(&vAxis[i])));

	return OBBDesc;
}

BoundingOBB* BoundingOBB::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, const BOUND_DESC* pBoundDesc)
{
	BoundingOBB* pInstance = new BoundingOBB(pDevice, pContext);

	if (FAILED(pInstance->Initialize(pBoundDesc)))
	{
		SHOW_ERROR_MESSAGE("Failed to Created : CBoundingOBB");
		SafeRelease(pInstance);
	}
	return pInstance;
}

void BoundingOBB::Free()
{
	__super::Free();

	SafeDelete(originBoundingBox);
	SafeDelete(boundingBox);
}
