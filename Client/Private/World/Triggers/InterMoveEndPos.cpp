#include "pch.h"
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
    if (nullptr != pArg)
    {
        SPAWNER_DESC*  pDesc = static_cast<SPAWNER_DESC*>(pArg);
        initRotType = pDesc->iInitRotType;
    }

    if (__super::Initialize(pArg))
        return E_FAIL;

#ifdef _DEBUG
    if (ReadyComponents())
        return E_FAIL;
#endif

    return S_OK;
}

void InterMoveEndPos::PriorityUpdate(_float fTimeDelta)
{

}

void InterMoveEndPos::Update(_float fTimeDelta)
{
    if (colliderCom)
        colliderCom->Update(transformCom->GetWorldMatrix());
}

void InterMoveEndPos::LateUpdate(_float fTimeDelta)
{
    gameInstance->AddRenderObject(Renderer::RG_NONBLEND, this);
}

HRESULT InterMoveEndPos::Render()
{
    // m_pColliderCom->Render(_fvector{ 1.f, 0.f, 0.f, 1.f });

    return S_OK;
}

#ifdef _DEBUG

HRESULT InterMoveEndPos::ReadyComponents()
{
    // Com_Collider
    {
        BoundingAABB::BOUND_AABB_DESC		ColliderDesc{};
        ColliderDesc.vExtents = _float3(0.5f, 0.5f, 0.5f);
        ColliderDesc.vCenter = _float3(0.f, 0.f, 0.f);

        if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Collider_AABB"), TEXT("Com_Collider"), reinterpret_cast<Component**>(&colliderCom), &ColliderDesc)))
            return E_FAIL;
    }

    return S_OK;
}
#endif



shared_ptr<InterMoveEndPos> InterMoveEndPos::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
    auto pInstance = make_shared<InterMoveEndPos>(pDevice, pContext);

    if (FAILED(pInstance->InitializePrototype()))
    {
        SHOW_ERROR_MESSAGE("Failed to Created : CInterMoveEndPos");
        return nullptr;
    }

    return pInstance;
}

shared_ptr<GameObject> InterMoveEndPos::Clone(void* pArg)
{
    auto pInstance = make_shared<InterMoveEndPos>(*this);

    if (FAILED(pInstance->Initialize(pArg)))
    {
        SHOW_ERROR_MESSAGE("Failed to Cloned : CInterMoveEndPos");
        return nullptr;
    }

    return pInstance;
}

InterMoveEndPos::~InterMoveEndPos()
{

    colliderCom = nullptr;
}
