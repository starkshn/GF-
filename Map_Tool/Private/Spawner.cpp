#include "Spawner.h"
#include "BoundingAABB.h"
#include "GameInstance.h"

Spawner::Spawner(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    GameObject(pDevice, pContext)
{
}

Spawner::Spawner(const Spawner& Prototype)
    :
    GameObject(Prototype)
{

}

HRESULT Spawner::InitializePrototype()
{
    return S_OK;
}

HRESULT Spawner::Initialize(void* pArg)
{
    if (__super::Initialize(pArg))
        return E_FAIL;

    if (ReadyComponents())
        return E_FAIL;

    return S_OK;
}

void Spawner::PriorityUpdate(_float fTimeDelta)
{

}

void Spawner::Update(_float fTimeDelta)
{
    colliderCom->Update(transformCom->GetWorldMatrix());
}

void Spawner::LateUpdate(_float fTimeDelta)
{
    gameInstance->AddRenderObject(Renderer::RG_NONBLEND, this);
}

HRESULT Spawner::Render()
{
#ifdef _DEBUG
    colliderCom->Render(_fvector{1.f, 0.f, 0.f, 1.f});
#endif

    return S_OK;
}

HRESULT Spawner::ReadyComponents()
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

Spawner* Spawner::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
    Spawner* pInstance = new Spawner(pDevice, pContext);

    if (FAILED(pInstance->InitializePrototype()))
    {
        SHOW_ERROR_MESSAGE("Failed to Created : CSpawner");
        SafeRelease(pInstance);
    }

    return pInstance;
}

GameObject* Spawner::Clone(void* pArg)
{
    Spawner* pInstance = new Spawner(*this);

    if (FAILED(pInstance->Initialize(pArg)))
    {
        SHOW_ERROR_MESSAGE("Failed to Cloned : CSpawner");
        SafeRelease(pInstance);
    }

    return pInstance;
}

void Spawner::Free()
{
    __super::Free();

    SafeRelease(colliderCom);
}
