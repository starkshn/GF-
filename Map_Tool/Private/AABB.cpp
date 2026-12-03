#include "AABB.h"
#include "BoundingAABB.h"
#include "GameInstance.h"

AABB::AABB(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    GameObject(pDevice, pContext)
{
}

AABB::AABB(const AABB& Prototype)
    :
    GameObject(Prototype)
{
    
}

HRESULT AABB::InitializePrototype()
{
    return S_OK;
}

HRESULT AABB::Initialize(void* pArg)
{
    if (__super::Initialize(pArg))
        return E_FAIL;

    if (ReadyComponents())
        return E_FAIL;


    return S_OK;
}

void AABB::PriorityUpdate(_float fTimeDelta)
{

}

void AABB::Update(_float fTimeDelta)
{
    colliderCom->Update(transformCom->GetWorldMatrix());
}

void AABB::LateUpdate(_float fTimeDelta)
{
    gameInstance->AddRenderObject(Renderer::RG_NONLIGHT, this);
}

HRESULT AABB::Render()
{
#ifdef _DEBUG
    colliderCom->Render();
#endif

    return S_OK;
}

HRESULT AABB::ReadyComponents()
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

AABB* AABB::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
    AABB* pInstance = new AABB(pDevice, pContext);

    if (FAILED(pInstance->InitializePrototype()))
    {
        SHOW_ERROR_MESSAGE("Failed to Created : CAABB");
        SafeRelease(pInstance);
    }

    return pInstance;
}

GameObject* AABB::Clone(void* pArg)
{
    AABB* pInstance = new AABB(*this);

    if (FAILED(pInstance->Initialize(pArg)))
    {
        SHOW_ERROR_MESSAGE("Failed to Cloned : CAABB");
        SafeRelease(pInstance);
    }

    return pInstance;
}

void AABB::Free()
{
    __super::Free();

    SafeRelease(colliderCom);
}
