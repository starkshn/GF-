#include "ColFloor.h"
#include "GameInstance.h"
#include "ColBoundingBox.h"
#include "Transform.h"

ColFloor::ColFloor(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    GameObject(pDevice, pContext)
{

}

ColFloor::ColFloor(const ColFloor& Prototype)
    :
    GameObject(Prototype)
{

}

HRESULT ColFloor::InitializePrototype()
{
    return S_OK;
}

HRESULT ColFloor::Initialize(void* pArg)
{
    if (__super::Initialize(pArg))
        return E_FAIL;

    if (FAILED(Ready_Components()))
        return E_FAIL;

    transformCom->SetTransformState(Transform::STATE_POS, _vector{ 0.f, 0.f, 0.f, 1.f });
    transformCom->Scaling(10.f, 0.5f, 10.f);

    return S_OK;
}

void ColFloor::PriorityUpdate(_float fTimeDelta)
{

}

void ColFloor::Update(_float fTimeDelta)
{
    boundingBox->Update_Bouding_Box(transformCom);
}

void ColFloor::LateUpdate(_float fTimeDelta)
{
    gameInstance->AddRenderObject(Renderer::RG_NONLIGHT, this);

    // m_pGameInst->AddDebugComponent(m_pBoundingBox);
}

HRESULT ColFloor::Render()
{
    _float4x4 viewMatrix = gameInstance->GetTransformMatrixFloat4x4(CameraMatrices::DTS::D3DTS_VIEW);
    _float4x4 projMatrix = gameInstance->GetTransformMatrixFloat4x4(CameraMatrices::DTS::D3DTS_PROJ);

    if (FAILED(boundingBox->Render_Bounding_Box(transformCom, XMLoadFloat4x4(&viewMatrix), XMLoadFloat4x4(&projMatrix))))
        return E_FAIL;

    return S_OK;
}

HRESULT ColFloor::Ready_Components()
{
    // Com_BoudingBox
    {
        if (FAILED(AddComponent(LEVEL_TOOL, TEXT("Prototype_Component_BoundingBox"), TEXT("Com_BoundingBox"), reinterpret_cast<Component**>(&boundingBox))))
            return E_FAIL;
    }

    return S_OK;
}

ColFloor* ColFloor::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
    ColFloor* pInst = new ColFloor(pDevice, pContext);

    if (FAILED(pInst->InitializePrototype()))
    {
        SHOW_ERROR_MESSAGE("Failed to Created : CColFloor");
        SafeRelease(pInst);
    }

    return pInst;
}

GameObject* ColFloor::Clone(void* pArg)
{
    ColFloor* pInst = new ColFloor(*this);

    if (FAILED(pInst->Initialize(pArg)))
    {
        SHOW_ERROR_MESSAGE("Failed to Cloned : CColFloor");
        SafeRelease(pInst);
    }

    return pInst;
}

void ColFloor::Free()
{
    __super::Free();

    SafeRelease(boundingBox);
}
