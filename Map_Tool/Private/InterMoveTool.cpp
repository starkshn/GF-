#include "InterMoveTool.h"
#include "BoundingAABB.h"
#include "GameInstance.h"

InterMoveTool::InterMoveTool(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    GameObject(pDevice, pContext)
{
}

InterMoveTool::InterMoveTool(const InterMoveTool& Prototype)
    :
    GameObject(Prototype)
{

}

HRESULT InterMoveTool::InitializePrototype()
{
    return S_OK;
}

HRESULT InterMoveTool::Initialize(void* pArg)
{
    if (__super::Initialize(pArg))
        return E_FAIL;

    if (ReadyComponents())
        return E_FAIL;

    return S_OK;
}

void InterMoveTool::PriorityUpdate(_float fTimeDelta)
{

}

void InterMoveTool::Update(_float fTimeDelta)
{
    colliderCom->Update(transformCom->GetWorldMatrix());
}

void InterMoveTool::LateUpdate(_float fTimeDelta)
{
    gameInstance->AddRenderObject(Renderer::RG_NONBLEND, this);
}

HRESULT InterMoveTool::Render()
{
#ifdef _DEBUG
    colliderCom->Render();
#endif

    return S_OK;
}

HRESULT InterMoveTool::ReadyComponents()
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

InterMoveTool* InterMoveTool::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
    InterMoveTool* pInstance = new InterMoveTool(pDevice, pContext);

    if (FAILED(pInstance->InitializePrototype()))
    {
        SHOW_ERROR_MESSAGE("Failed to Created : CInterMoveTool");
        SafeRelease(pInstance);
    }

    return pInstance;
}

GameObject* InterMoveTool::Clone(void* pArg)
{
    InterMoveTool* pInstance = new InterMoveTool(*this);

    if (FAILED(pInstance->Initialize(pArg)))
    {
        SHOW_ERROR_MESSAGE("Failed to Cloned : CInterMoveTool");
        SafeRelease(pInstance);
    }

    return pInstance;
}

void InterMoveTool::Free()
{
    __super::Free();

    SafeRelease(colliderCom);
}
