#include "SpawnTrigger.h"
#include "BoundingAABB.h"
#include "GameInstance.h"

SpawnTrigger::SpawnTrigger(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    GameObject(pDevice, pContext)
{
}

SpawnTrigger::SpawnTrigger(const SpawnTrigger& Prototype)
    :
    GameObject(Prototype)
{

}

HRESULT SpawnTrigger::InitializePrototype()
{
    return S_OK;
}

HRESULT SpawnTrigger::Initialize(void* pArg)
{
    if (__super::Initialize(pArg))
        return E_FAIL;

    if (ReadyComponents())
        return E_FAIL;

    return S_OK;
}

void SpawnTrigger::PriorityUpdate(_float fTimeDelta)
{

}

void SpawnTrigger::Update(_float fTimeDelta)
{
    colliderCom->Update(transformCom->GetWorldMatrix());
}

void SpawnTrigger::LateUpdate(_float fTimeDelta)
{
    gameInstance->AddRenderObject(Renderer::RG_NONBLEND, this);
}

HRESULT SpawnTrigger::Render()
{
#ifdef _DEBUG
    colliderCom->Render();
#endif

    return S_OK;
}

HRESULT SpawnTrigger::ReadyComponents()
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

SpawnTrigger* SpawnTrigger::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
    SpawnTrigger* pInstance = new SpawnTrigger(pDevice, pContext);

    if (FAILED(pInstance->InitializePrototype()))
    {
        SHOW_ERROR_MESSAGE("Failed to Created : CSpawnTrigger");
        SafeRelease(pInstance);
    }

    return pInstance;
}

GameObject* SpawnTrigger::Clone(void* pArg)
{
    SpawnTrigger* pInstance = new SpawnTrigger(*this);

    if (FAILED(pInstance->Initialize(pArg)))
    {
        SHOW_ERROR_MESSAGE("Failed to Cloned : CSpawnTrigger");
        SafeRelease(pInstance);
    }

    return pInstance;
}

void SpawnTrigger::Free()
{
    __super::Free();

    SafeRelease(colliderCom);
}
