#include "pch.h"
#include "BoundingAABB.h"
#include "StateObjectContainer.h"
#include "GameInstance.h"
#include "Collider.h"
#include "Navigation.h"

StateObjectContainer::StateObjectContainer(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    ContainerObject(pDevice, pContext)
{
}

StateObjectContainer::StateObjectContainer(const StateObjectContainer& Prototype)
    :
    ContainerObject(Prototype)
{
}

HRESULT StateObjectContainer::InitializePrototype()
{
    return S_OK;
}

HRESULT StateObjectContainer::Initialize(void* pArg)
{
    if (FAILED(__super::Initialize(pArg)))
        return E_FAIL;


   

    return S_OK;
}

void StateObjectContainer::PriorityUpdate(_float fTimeDelta)
{
    __super::PriorityUpdate(fTimeDelta);
}

void StateObjectContainer::Update(_float fTimeDelta)
{
    __super::Update(fTimeDelta);
}

void StateObjectContainer::LateUpdate(_float fTimeDelta)
{
    __super::LateUpdate(fTimeDelta);
}

HRESULT StateObjectContainer::Render()
{
    return S_OK;
}

Model* StateObjectContainer::GetModelByModelName(string strName)
{
    return static_cast<StateObjectBody*>(partObjects[PART_BODY].get())->GetModelByName(strName);
}

const StateObjectContainer::OBJECT_STATE StateObjectContainer::GetState(_uint iState)
{
    if (OBJECT_STATE::STATE_IDLE & iState) return OBJECT_STATE::STATE_IDLE;
    else if (OBJECT_STATE::STATE_WALK & iState) return OBJECT_STATE::STATE_WALK;
    else if (OBJECT_STATE::STATE_JUMP & iState) return OBJECT_STATE::STATE_JUMP;
    else if (OBJECT_STATE::STATE_FIRE & iState) return OBJECT_STATE::STATE_FIRE;
    else if (OBJECT_STATE::STATE_RELOAD & iState) return OBJECT_STATE::STATE_RELOAD;
    else if (OBJECT_STATE::STATE_PUT & iState) return OBJECT_STATE::STATE_PUT;
    else if (OBJECT_STATE::STATE_DRAW & iState) return OBJECT_STATE::STATE_DRAW;


    return OBJECT_STATE::STATE_IDLE;
}

void StateObjectContainer::SetNavMeshIdx(_int iIdx)
{
    navMeshIdx = iIdx;
    

    Navigation::NAVIGATION_DESC		NaviDesc{};
    NaviDesc.iStartIndex = -1;
    XMStoreFloat3(&NaviDesc.vWorldPos, transformCom->GetTransformState(Transform::STATE_POS));


    if (0 == navMeshIdx)
    {
        if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Navigation"), TEXT("Com_Navigation"), reinterpret_cast<Component**>(&navigationComs[NAVMESH_IDX::S1]), &NaviDesc)))
            return;
    }
    else if (1 == navMeshIdx)
    {

        if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Navigation_S2"), TEXT("Com_Navigation_S2"), reinterpret_cast<Component**>(&navigationComs[NAVMESH_IDX::S2]), &NaviDesc)))
            return;
    }
    else if (2 == navMeshIdx)
    {
        if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Navigation_S3"), TEXT("Com_Navigation_S3"), reinterpret_cast<Component**>(&navigationComs[NAVMESH_IDX::S3]), &NaviDesc)))
            return;
    }
    else if (3 == navMeshIdx)
    {
        if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Navigation_Boss"), TEXT("Com_Navigation_BOSS"), reinterpret_cast<Component**>(&navigationComs[NAVMESH_IDX::S_BOSS]), &NaviDesc)))
            return;
    }

}

void StateObjectContainer::CalNotAccuarteHitPosAndNormal(_fvector vDstPos, _fvector vNotAccuarteFromPos, _fvector vFromDir, _float3& vOutPos, _float3& vOutNormal)
{
    _vector vDir = vNotAccuarteFromPos - vDstPos;
    vDir = XMVector3Normalize(vDir);

    BoundingAABB* pAABB = static_cast<BoundingAABB*>(colliderCom->GetBoundingRaw());
    if (nullptr == pAABB)
        return;

    _float fDist = 0.f;
    _vector vHitPos = {0.f, 0.f, 0.f, 0.f};
    if (pAABB->GetBounding()->Intersects(vDstPos, vDir, fDist))
    {
        vHitPos = vDstPos + vDir * fDist;
        XMStoreFloat3(&vOutPos, vHitPos);
    }

    _float3 vCenter = const_cast<BoundingAABB*>(pAABB)->GetBounding()->Center;
    _float3 vExtents = const_cast<BoundingAABB*>(pAABB)->GetBounding()->Extents;
    _float3 vMin = const_cast<BoundingAABB*>(pAABB)->GetMin();
    _float3 vMax = const_cast<BoundingAABB*>(pAABB)->GetMax();

    // 충돌 지점과 AABB 중심의 상대 위치 계산
    _float3 vTempHitPos;
    XMStoreFloat3(&vTempHitPos, vHitPos);
    _float3 vRelativePos = { vTempHitPos.x - vCenter.x, vTempHitPos.y - vCenter.y, vTempHitPos.z - vCenter.z };

    // 노말 벡터 초기화
    _float3 vNormal = { 0.0f, 0.0f, 0.0f };

    // 충돌 방향을 기준으로 가장 가까운 축 계산
    if (abs(vRelativePos.x) / vExtents.x > abs(vRelativePos.y) / vExtents.y && abs(vRelativePos.x) / vExtents.x > abs(vRelativePos.z) / vExtents.z)
    {
        // X축 방향
        vNormal = (vRelativePos.x > 0) ? _float3(1, 0, 0) : _float3(-1, 0, 0);
    }
    else if (abs(vRelativePos.y) / vExtents.y > abs(vRelativePos.z) / vExtents.z)
    {
        // Y축 방향
        vNormal = (vRelativePos.y > 0) ? _float3(0, 1, 0) : _float3(0, -1, 0);
    }
    else
    {
        // Z축 방향
        vNormal = (vRelativePos.z > 0) ? _float3(0, 0, 1) : _float3(0, 0, -1);
    }

    vOutNormal = vNormal;
}

void StateObjectContainer::SetDamage(_int iDamage)
{
    hp -= iDamage;
    if (hp <= 0)
    {
        dead = true;
    }
}

HRESULT StateObjectContainer::ReadyComponents()
{
    return S_OK;
}

HRESULT StateObjectContainer::ReadyPartObjects()
{
    return S_OK;
}

HRESULT StateObjectContainer::ReadyNavMesh()
{
    _int eType = (_int)GetNavMeshIdx();

    Navigation::NAVIGATION_DESC		NaviDesc{};
    NaviDesc.iStartIndex = -1;
    XMStoreFloat3(&NaviDesc.vWorldPos, transformCom->GetTransformState(Transform::STATE_POS));

    switch (eType)
    {
    case Client::StateObjectContainer::S1:
    {
        if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Navigation"), TEXT("Com_Navigation"), reinterpret_cast<Component**>(&navigationComs[StateObjectContainer::NAVMESH_IDX::S1]), &NaviDesc)))
            return E_FAIL;
    }
        break;
    case Client::StateObjectContainer::S2:
    {
        if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Navigation_S2"), TEXT("Com_Navigation_S2"), reinterpret_cast<Component**>(&navigationComs[StateObjectContainer::NAVMESH_IDX::S2]), &NaviDesc)))
            return E_FAIL;

    }
        break;
    case Client::StateObjectContainer::S3:
    {
        if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Navigation_S3"), TEXT("Com_Navigation_S3"), reinterpret_cast<Component**>(&navigationComs[StateObjectContainer::NAVMESH_IDX::S3]), &NaviDesc)))
            return E_FAIL;
    }
        break;
    case Client::StateObjectContainer::S_BOSS:
    {
        if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Navigation_Boss"), TEXT("Com_Navigation"), reinterpret_cast<Component**>(&navigationComs[StateObjectContainer::NAVMESH_IDX::S_BOSS]), &NaviDesc)))
            return E_FAIL;
    }
        break;
    case Client::StateObjectContainer::S_END:
        break;
    default:
        break;
    }
    
    return S_OK;
}

shared_ptr<GameObject> StateObjectContainer::Clone(void* pArg)
{
    auto pInstance = make_shared<StateObjectContainer>(*this);

    if (FAILED(pInstance->Initialize(pArg)))
    {
        SHOW_ERROR_MESSAGE("Failed to Cloned : CStateObjectContainer");
        return nullptr;
    }

    return pInstance;
}

StateObjectContainer::~StateObjectContainer() = default;


#ifdef _DEBUG



string StateObjectContainer::GetStateDebug()
{
    if (OBJECT_STATE::STATE_IDLE & state) return "IDLE";
    else if (OBJECT_STATE::STATE_WALK & state) return "WALK";
    else if (OBJECT_STATE::STATE_JUMP & state) return "JUMP";
    else if (OBJECT_STATE::STATE_FIRE & state) return "FIRE";
    else if (OBJECT_STATE::STATE_RELOAD & state) return "RELOAD";
    else if (OBJECT_STATE::STATE_PUT & state) return "PUT";
    else if (OBJECT_STATE::STATE_DRAW & state) return "DRAW";

    return "NONE";
}

string StateObjectContainer::GetPrevStateDebug()
{
    if (OBJECT_STATE::STATE_IDLE & prevState) return "IDLE";
    else if (OBJECT_STATE::STATE_WALK & prevState) return "WALK";
    else if (OBJECT_STATE::STATE_JUMP & prevState) return "JUMP";
    else if (OBJECT_STATE::STATE_FIRE & prevState) return "FIRE";
    else if (OBJECT_STATE::STATE_RELOAD & prevState) return "RELOAD";
    else if (OBJECT_STATE::STATE_PUT & prevState) return "PUT";
    else if (OBJECT_STATE::STATE_DRAW & prevState) return "DRAW";


    return "NONE";
}

#endif 
