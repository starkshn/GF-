#include "ObjectManager.h"

#include "GameInstance.h"
#include "GameObject.h"
#include "Layer.h"

ObjectManager::ObjectManager()
    :
    gameInstance(GameInstance::GetInstance())
{
    SafeAddRef(gameInstance);
}


HRESULT ObjectManager::Initialize(_uint iNumLevels)
{
    if (nullptr != layers)
        return E_FAIL;

    // 동적 배열이기 때문에 전달 받은 인자 수 == 레벨 수 만큼 동적 할당 해준다.
    layers = new LAYERS[iNumLevels];

    numLevel = iNumLevels;

    return S_OK;
}

HRESULT ObjectManager::AddGameObjectToLayer(_uint iPrototypeLevelIdx, const _wstring& strPrototypeTag, _uint iLevelIdx, const _wstring& strLayerTag, void* pArg)
{
    // 실제 게임 오브젝트를 추가할 때 프로토 매니져로 부터 클론한 객체를 Layer에 담아준다.
    GameObject* pGameObj = dynamic_cast<GameObject*>(gameInstance->ClonePrototype(PROTOTYPE::PROTO_GAMEOBJ, iPrototypeLevelIdx, strPrototypeTag, pArg));
    
    if (nullptr == pGameObj)
        return E_FAIL;

    // Layer를 찾아 해당하는 Layer에 클론한 객체를 넣어준다.
    // LevelIdx, tag를 넘겨주어 해당하는 Layer를 찾아낸다.
    Layer* pLayer = FindLayer(iLevelIdx, strLayerTag);

    // layer가 없는 경우 바로 return 하는게 아니라 레이어를 생성하고 추가를 해주어야한다.
    if (nullptr == pLayer)
    {
        pLayer = Layer::Create();

        pLayer->AddGameObject(pGameObj);

        // Layer를 넘겨주어야 한다. (GameObject가 아니라)
        layers[iLevelIdx].emplace(strLayerTag, pLayer);
    }
    // Layer가 있는 경우 해당 레이어 바로 오브젝트 추가 해준다.
    else pLayer->AddGameObject(pGameObj);

    return S_OK;
}

void ObjectManager::PriorityUpdate(const _float& fTimeDelta)
{
    // 레벨 수 만큼 for문 돈다.
    for (_uint i = 0; i < numLevel; ++i)
        for (const auto& pair : layers[i])
            pair.second->PriorityUpdate(fTimeDelta);
}

void ObjectManager::Update(const _float& fTimeDelta)
{
    for (_uint i = 0; i < numLevel; ++i)
        for (const auto& pair : layers[i])
            pair.second->Update(fTimeDelta);
}

void ObjectManager::LateUpdate(const _float& fTimeDelta)
{
    for (_uint i = 0; i < numLevel; ++i)
        for (const auto& pair : layers[i])
            pair.second->LateUpdate(fTimeDelta);
}

void ObjectManager::Clear(_uint iLevelIdx)
{
    if (iLevelIdx >= numLevel)
        return;

    for (auto& pair : layers[iLevelIdx])
    {
        if (nullptr != pair.second)
            SafeRelease(pair.second);
    }

    layers[iLevelIdx].clear();
}

GameObject* ObjectManager::GetGameObjectInLayer(_uint iPrototypeLevelIdx, _uint iLevelIdx, const _wstring& strLayerTag, const string& strObjectTag)
{
    if (iLevelIdx >= numLevel)
        return nullptr;

    Layer* pLayer = FindLayer(iLevelIdx, strLayerTag);
    if (nullptr == pLayer)
        return nullptr;

    GameObject* pGameObject = pLayer->GetGameObject(strObjectTag);
    if (nullptr == pGameObject)
        return nullptr;

    return pGameObject;
}

GameObject* ObjectManager::GetGameObjectInLayerBack(_uint iPrototypeLevelIdx, _uint iLevelIdx, const _wstring& strLayerTag)
{
    if (iLevelIdx >= numLevel)
        return nullptr;

    Layer* pLayer = FindLayer(iLevelIdx, strLayerTag);
    if (nullptr == pLayer)
        return nullptr;

    GameObject* pGameObject = pLayer->GetGameObjectBack();

    if (nullptr == pGameObject)
        return nullptr;
    else 
        return pGameObject;
}

Component* ObjectManager::GetComponent(_uint iLevelIndex, const _wstring& strLayerTag, const _wstring& strComponentTag, _uint iObjectIndex)
{
    auto pLayer = FindLayer(iLevelIndex, strLayerTag);
    
    if (nullptr == pLayer)
        return nullptr;

    return pLayer->GetComponent(strComponentTag, iObjectIndex);
}

Component* ObjectManager::GetComponent(_uint iLevelIndex, const _wstring& strLayerTag, _uint iPartObjectIndex, const _wstring& strPartComponentTag, _uint iObjectIndex)
{
    // 컨테이너 오브젝트에 해당하는 객체가 포함되어 있는 레이어를 찾고 찾는 컨테이너 오브젝트의 파트 오브젝트의 컴포넌트를 리턴한다.
    auto pLayer = FindLayer(iLevelIndex, strLayerTag);

    if (nullptr == pLayer)
        return nullptr;

    return pLayer->GetComponent(iPartObjectIndex, strPartComponentTag, iObjectIndex);
}

HRESULT ObjectManager::SpawnObjectAtPickingPos(_uint iPrototypeLevelIdx, const _wstring& strPrototypeTag, _uint iLevelIdx, const _wstring& strLayerTag, _float3 vSpawnPos, string strName, void* pArg)
{
    if (iLevelIdx >= numLevel)
        return E_FAIL;

    GameObject::GAMEOBJECT_DESC Desc;
    Desc.strObjectTag = strName;
    Desc.bUseSpawnPos = true;
    Desc.vSpawnPos = vSpawnPos;

    // 실제 게임 오브젝트를 추가할 때 프로토 매니져로 부터 클론한 객체를 Layer에 담아준다.
    GameObject* pGameObj = dynamic_cast<GameObject*>(gameInstance->ClonePrototype(PROTOTYPE::PROTO_GAMEOBJ, iPrototypeLevelIdx, strPrototypeTag, &Desc));

    if (nullptr == pGameObj)
        return E_FAIL;

    Layer* pLayer = FindLayer(iLevelIdx, strLayerTag);

    if (nullptr == pLayer)
    {
        pLayer = Layer::Create();

        pLayer->AddGameObject(pGameObj);

        // Layer를 넘겨주어야 한다. (GameObject가 아니라)
        layers[iLevelIdx].emplace(strLayerTag, pLayer);
    }
    // Layer가 있는 경우 해당 레이어 바로 오브젝트 추가 해준다.
    else 
        pLayer->AddGameObject(pGameObj);

    return S_OK;
}

HRESULT ObjectManager::SpawnObject(_uint iPrototypeLevelIdx, const _wstring& strPrototypeTag, _uint iLevelIdx, const _wstring& strLayerTag, void* pArg)
{
    if (iLevelIdx >= numLevel)
        return E_FAIL;

    // 실제 게임 오브젝트를 추가할 때 프로토 매니져로 부터 클론한 객체를 Layer에 담아준다.
    GameObject* pGameObj = dynamic_cast<GameObject*>(gameInstance->ClonePrototype(PROTOTYPE::PROTO_GAMEOBJ, iPrototypeLevelIdx, strPrototypeTag, pArg));

    if (nullptr == pGameObj)
        return E_FAIL;

    Layer* pLayer = FindLayer(iLevelIdx, strLayerTag);

    if (nullptr == pLayer)
    {
        pLayer = Layer::Create();

        pLayer->AddGameObject(pGameObj);

        // Layer를 넘겨주어야 한다. (GameObject가 아니라)
        layers[iLevelIdx].emplace(strLayerTag, pLayer);
    }
    // Layer가 있는 경우 해당 레이어 바로 오브젝트 추가 해준다.
    else
        pLayer->AddGameObject(pGameObj);

    return S_OK;
}

Layer* ObjectManager::FindLayer(_uint iLevelIdx, const _wstring& strLayerTag)
{
    if (iLevelIdx >= numLevel)
        return nullptr;

    // 유쌤 현재 키값이 wstring인데 멀티 스레드 || 멀티 프로세스 일 때 find가 제대로 동작 안할 수도 있다는데 
    // 무슨 말인지 질문하기
    auto iter = layers[iLevelIdx].find(strLayerTag);
    if (iter == layers[iLevelIdx].end())
        return nullptr;

    return iter->second;
}

GameObject* ObjectManager::GetPickedGameObject(_uint iLevelID, _fvector vRayOrigin, _fvector vRayDir, _float& fDist, _float4& vPickingPos)
{
    for (auto& pair : layers[iLevelID])
    {
        if (GameObject* pGameObject = pair.second->GetPickedGameObject(vRayOrigin, vRayDir, fDist, vPickingPos))
        {
            return pGameObject;
        }
    }

    return nullptr;
}

_bool ObjectManager::RemoveObject(_uint iLevelID, GameObject* pRemoveObject)
{
    for (auto Pair : layers[iLevelID])
    {
        if (Pair.second->RemoveFromLayer(pRemoveObject))
            return true;
    }

    return false;
}

ObjectManager* ObjectManager::Create(_uint iNumLevels)
{
    ObjectManager* pInst = new ObjectManager{};

    if (FAILED(pInst->Initialize(iNumLevels)))
    {
        SHOW_ERROR_MESSAGE("Failed to Created : CObject_Manager");
        SafeRelease(pInst);
    }

    return pInst;
}

void ObjectManager::Free()
{
    __super::Free();

    for (_uint i = 0; i < numLevel; ++i)
    {
        // Layer Release 작업 진행한다.
        for (auto& pair : layers[i])
            SafeRelease(pair.second);

         layers[i].clear();
    }
    SafeDeleteArray(layers);

    SafeRelease(gameInstance);
}