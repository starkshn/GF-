#include "InterMoveEndPos.h"
#include "BoundingAABB.h"
#include "GameInstance.h"

InterMoveEndPos::InterMoveEndPos(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    GameObject(pDevice, pContext)
{
}

InterMoveEndPos::InterMoveEndPos(const InterMoveEndPos& Prototype)
    :
    GameObject(Prototype)
{

}

HRESULT InterMoveEndPos::InitializePrototype()
{
    return S_OK;
}

HRESULT InterMoveEndPos::Initialize(void* pArg)
{
    if (__super::Initialize(pArg))
        return E_FAIL;

    if (ReadyComponents())
        return E_FAIL;

    return S_OK;
}

void InterMoveEndPos::PriorityUpdate(_float fTimeDelta)
{

}

void InterMoveEndPos::Update(_float fTimeDelta)
{
    colliderCom->Update(transformCom->GetWorldMatrix());
}

void InterMoveEndPos::LateUpdate(_float fTimeDelta)
{
    gameInstance->AddRenderObject(Renderer::RG_NONBLEND, this);
}

HRESULT InterMoveEndPos::Render()
{
#ifdef _DEBUG
    colliderCom->Render(_fvector{1.f, 0.f, 0.f, 1.f});
#endif

    return S_OK;
}

HRESULT InterMoveEndPos::ReadyComponents()
{
    // Com_Collider
    {
        BoundingAABB::BOUND_AABB_DESC		ColliderDesc{};
        ColliderDesc.vExtents = _float3(0.5f, 0.5f, 0.5f);
        ColliderDesc.vCenter = _float3(0.f, 0.f, 0.f);

        if (FAILED(AddComponent(LEVEL_TOOL, TEXT("Prototype_Component_Collider_AABB"), TEXT("Com_Collider"), reinterpret_cast<Component**>(&colliderCom), &ColliderDesc)))
            return E_FAIL;
    }

    return S_OK;
}

InterMoveEndPos* InterMoveEndPos::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
    InterMoveEndPos* pInstance = new InterMoveEndPos(pDevice, pContext);

    if (FAILED(pInstance->InitializePrototype()))
    {
        SHOW_ERROR_MESSAGE("Failed to Created : CInterMoveEndPos");
        SafeRelease(pInstance);
    }

    return pInstance;
}

GameObject* InterMoveEndPos::Clone(void* pArg)
{
    InterMoveEndPos* pInstance = new InterMoveEndPos(*this);

    if (FAILED(pInstance->Initialize(pArg)))
    {
        SHOW_ERROR_MESSAGE("Failed to Cloned : CInterMoveEndPos");
        SafeRelease(pInstance);
    }

    return pInstance;
}

void InterMoveEndPos::Free()
{
    __super::Free();

    SafeRelease(colliderCom);
}
