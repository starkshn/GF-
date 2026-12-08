#include "SphereBounds.h"
#include "BoundingAABB.h"
#include "BoundingOBB.h"
#include <algorithm>

SphereBounds::SphereBounds(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    Bounding{ pDevice, pContext }

{
}

HRESULT SphereBounds::Initialize(const BOUND_DESC* pBoundDesc)
{
    const BOUND_SPHERE_DESC* pDesc = static_cast<const BOUND_SPHERE_DESC*>(pBoundDesc);

    originBoundingBox = make_unique<BoundingSphere>(pDesc->vCenter, pDesc->fRadius);
    boundingBox = make_unique<BoundingSphere>(*originBoundingBox);

    return S_OK;
}

void SphereBounds::Update(_fmatrix WorldMatrix)
{
    originBoundingBox->Transform(*boundingBox, WorldMatrix);
}

void SphereBounds::Render(PrimitiveBatch<VertexPositionColor>* pBatch)
{
    DX::Draw(pBatch, *boundingBox, isCollsionEnter == true ? XMVectorSet(1.f, 0.f, 0.f, 1.f) : XMVectorSet(0.f, 1.f, 0.f, 1.f));
}

_bool SphereBounds::Intersect(Collider::COLLIDER_TYPE eType, Bounding* pOtherBounding)
{
    isCollsionEnter = false;

    switch (eType)
    {
    case Collider::TYPE_AABB:
    {
        isCollsionEnter = boundingBox->Intersects(*static_cast<BoundingAABB*>(pOtherBounding)->GetBounding());
    }
        break;

    case Collider::TYPE_OBB:
        isCollsionEnter = boundingBox->Intersects(*static_cast<BoundingOBB*>(pOtherBounding)->GetBounding());
        break;

    case Collider::TYPE_SPHERE:
    {
        isCollsionEnter = boundingBox->Intersects(*static_cast<SphereBounds*>(pOtherBounding)->GetBounding());

    }
        break;
    }



    return isCollsionEnter;
}

_bool SphereBounds::Intersect(Collider::COLLIDER_TYPE eType, Bounding* pOtherBounding, HIT_RESULT& HitResult)
{
    isCollsionEnter = false;

    switch (eType)
    {
    case Collider::TYPE_AABB:
    {
        isCollsionEnter = boundingBox->Intersects(*static_cast<BoundingAABB*>(pOtherBounding)->GetBounding());

        // 충돌 했다면
        if (isCollsionEnter)
        {
            FillHitResult(Collider::TYPE_SPHERE, Collider::TYPE_AABB, this, pOtherBounding, HitResult);
        }
    }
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

_bool SphereBounds::Intersect(_fvector vRayOrigin, _fvector vRayDir, _float& fDist, _float4& vPickingPos)
{
    return _bool();
}

unique_ptr<SphereBounds> SphereBounds::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, const BOUND_DESC* pBoundDesc)
{
    auto pInstance = make_unique<SphereBounds>(pDevice, pContext);

    if (FAILED(pInstance->Initialize(pBoundDesc)))
    {
        SHOW_ERROR_MESSAGE("Failed to Created : CBoundingSphere");
        return nullptr;
    }
    return pInstance;
}

SphereBounds::~SphereBounds() = default;
