#include "AlphaObject.h"
#include "Transform.h"
#include "GameInstance.h"

AlphaObject::AlphaObject(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    GameObject(pDevice, pContext)
{

}

AlphaObject::AlphaObject(const AlphaObject& Prototype)
    :
    GameObject(Prototype)
{

}

HRESULT AlphaObject::InitializePrototype()
{
    return S_OK;
}

HRESULT AlphaObject::Initialize(void* pArg)
{
    if (FAILED(__super::Initialize(pArg)))
        return E_FAIL;

    return S_OK;
}

void AlphaObject::PriorityUpdate(_float fTimeDelta)
{
}

void AlphaObject::Update(_float fTimeDelta)
{
}

void AlphaObject::LateUpdate(_float fTimeDelta)
{
}

HRESULT AlphaObject::Render()
{
    return S_OK;
}

void AlphaObject::ComputeViewZ()
{
    _vector vPos = transformCom->GetTransformState(Transform::STATE_POS);

    // 현재 월드 위치에 뷰 행렬을 곱하여 Z성분을 가져온다. 
    // - 뷰 스페이스상에서 카메라 기준 Z값을 담게 된다.
    vPos = XMVector3TransformCoord(vPos, gameInstance->GetTransformMatrix(CameraMatrices::D3DTS_VIEW));
    viewZ = XMVectorGetZ(vPos);
}

void AlphaObject::Free()
{
    __super::Free();
}
