#include "Layer.h"
#include "GameObject.h"
#include "ColBoundingBox.h"
#include "ContainerObject.h"
#include "Component.h"
#include "Collider.h"

Layer::Layer()
{
    gameObjects.clear();
}

HRESULT Layer::AddGameObject(const shared_ptr<GameObject>& pGameObject)
{
    if (nullptr == pGameObject)
        return E_FAIL;

    gameObjects.push_back(pGameObject);

    return S_OK;
}

void Layer::PriorityUpdate(const _float& fTimeDelta)
{
    for (auto& pGameObj : gameObjects)
        pGameObj->PriorityUpdate(fTimeDelta);
}

void Layer::Update(const _float& fTimeDelta)
{
    for (auto& pGameObj : gameObjects)
    {
        if (pGameObj)
            pGameObj->Update(fTimeDelta);
    }
}

void Layer::LateUpdate(const _float& fTimeDelta)
{
    for (auto& pGameObj : gameObjects)
        pGameObj->LateUpdate(fTimeDelta);
}

GameObject* Layer::GetGameObject(const string& strObjectTag)
{
    for (auto& pGameObj : gameObjects)
        if (false == strcmp(strObjectTag.c_str(), pGameObj->GetObjectTag().c_str()))
            return pGameObj.get();

    return nullptr;
}

GameObject* Layer::GetGameObjectBack()
{
    return gameObjects.empty() ? nullptr : gameObjects.back().get();
}

GameObject* Layer::GetPickedGameObject(_fvector vRayOrigin, _fvector vRayDir, _float& fDist, _float4& vPickingPos)
{
    for (auto& pGameObj : gameObjects)
    {
        Component* pComp = pGameObj->GetComponent(TEXT("Com_BoundingBox"));
        if (nullptr != pComp)
        {
            ColBoundingBox* pBB = dynamic_cast<ColBoundingBox*>(pComp);
            if (nullptr != pBB && pBB->Check_Picking(vRayOrigin, vRayDir, fDist, vPickingPos))
            {
                return pGameObj.get();
            }
        }
        else
        {
            Component* pColCom = pGameObj->GetComponent(TEXT("Com_Collider"));
            if (nullptr != pColCom)
            {
                Collider* pCol = static_cast<Collider*>(pColCom);
                // pCol->Intersect()
                fDist = 10000.f;
                if (pCol->Intersect(vRayOrigin, vRayDir, fDist, vPickingPos))
                {
                    return pGameObj.get();
                }
            }
                
        }
    }
    return nullptr;
}

Component* Layer::GetComponent(const _wstring& strComponentTag, _uint iObjectIndex)
{
    if (iObjectIndex >= gameObjects.size())
        return nullptr;

    auto iter = gameObjects.begin();

    for (_uint i = 0; i < iObjectIndex; ++i) 
        ++iter;

    return (*iter)->GetComponent(strComponentTag);
}

Component* Layer::GetComponent(_uint iPartObjectIndex, const _wstring& strPartComponentTag, _uint iObjectIndex)
{
    if (iObjectIndex >= gameObjects.size())
        return nullptr;

    auto iter = gameObjects.begin();

    for (_uint i = 0; i < iObjectIndex; ++i)
        ++iter;

    return static_cast<ContainerObject*>(iter->get())->GetComponent(iPartObjectIndex, strPartComponentTag);
}

_bool Layer::CheckIntersect(const Collider* pSrc)
{
    for (auto pObj : gameObjects)
        if (nullptr != pObj->GetComponent(TEXT("Com_Collider")))
            if (static_cast<Collider*>(pObj->GetComponent(TEXT("Com_Collider")))->Intersect(pSrc))
                return true;

    return false;
}

_bool Layer::CheckIntersect(const Collider* pSrcAABB, HIT_RESULT& HitResult)
{
    for (auto pObj : gameObjects)
    {
        if (nullptr != pObj->GetComponent(TEXT("Com_Collider")))
        {
            Collider* pOtherCol = static_cast<Collider*>(pObj->GetComponent(TEXT("Com_Collider")));
            if (pOtherCol->IsEndCollision())
                continue;
            if (false == pOtherCol->IsActiveCol())
                continue;
            if (pOtherCol->Intersect(pSrcAABB, HitResult))
                return true;
        }
    }

    return false;
}

// Projectile 객체만 아래 함수를 호출한다. 
// 상대방은 Wall, 또는 몬스터 이다.
_bool Layer::CheckIntersectOnlyProjectile(Collider* pProjectileCol, HIT_RESULT& HitResult)
{
    for (auto pObj : gameObjects)
    {
        if (nullptr != pObj->GetComponent(TEXT("Com_Collider")))
        {
            Collider* pOtherCol = static_cast<Collider*>(pObj->GetComponent(TEXT("Com_Collider")));
            if (pOtherCol->IsEndCollision())
                continue;
            if (false == pOtherCol->IsActiveCol())
                continue;
            if (pOtherCol->IntersectOnlyProjectile(pProjectileCol, HitResult))
                return true;
        }
    }

    return false;
}

_bool Layer::RemoveFromLayer(GameObject* pRemoveObject)
{
    auto iter = find_if(gameObjects.begin(), gameObjects.end(), [pRemoveObject](const shared_ptr<GameObject>& pObject) { return pRemoveObject == pObject.get(); });

    // 찾았다.
    if (iter != gameObjects.end())
    {
        gameObjects.erase(iter);
        return true;
    }

    return false;
}

void Layer::ActiveMonsters()
{
    for_each(gameObjects.begin(), gameObjects.end(), [](const shared_ptr<GameObject>& pGameObject)
    {
        if (false == pGameObject->GetActive()) 
            pGameObject->SetActive(true); 
    });
}

unique_ptr<Layer> Layer::Create()
{
    return make_unique<Layer>();
}

Layer::~Layer() = default;

list<GameObject*> Layer::GetGameObjectList()
{
    list<GameObject*> result;
    for (const auto& object : gameObjects) result.push_back(object.get());
    return result;
}

const list<shared_ptr<GameObject>>& Layer::GetObjects() const
{
    return gameObjects;
}
