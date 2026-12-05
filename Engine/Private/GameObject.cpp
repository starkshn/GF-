#include "GameObject.h"
#include "GameInstance.h"

GameObject::GameObject(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    device(pDevice), 
    deviceContext(pContext),
    gameInstance(GameInstance::GetInstance())
{
}

GameObject::GameObject(const GameObject& ProtoType)
    :
    device(ProtoType.device.Get()),
    deviceContext(ProtoType.deviceContext.Get()),
    gameInstance(ProtoType.gameInstance),
    objectTag(ProtoType.objectTag)
{
}

HRESULT GameObject::InitializePrototype()
{
    return S_OK;
}

// 게임 내에서 직접 사용되기 위한 사본 객체가 생성된다.
// 원본 객체는 Loader가 원본들을 로드함.
HRESULT GameObject::Initialize(void* pArg)
{
    // transform com의 경우 프로토 타입 안 만들고 그냥 바로 생성한다.
   // 원형 초기화 함수 호출인 Initialize_Prototype를 안거치고 Initialize를 거치게 한다.
    if (GetComponent(TEXT("Com_Transform")))
        return E_FAIL;

    auto transformOwner = CreateComponent<Transform>(device.Get(), deviceContext.Get());
    transformCom = transformOwner.get();
    if (FAILED(transformCom->InitializePrototype()))
        return E_FAIL;

    transformCom->SetComponentOwner(weak_from_this().lock());
    components.emplace(TEXT("Com_Transform"), move(transformOwner));

    // 임시 코드
    if (nullptr != pArg)
    {
        GAMEOBJECT_DESC* pDesc = static_cast<GAMEOBJECT_DESC*>(pArg);
        objectTag = pDesc->strObjectTag;

        // SpawnPos 사용한다면 아래 조건문 실행한다.
        if (pDesc->bUseSpawnPos)
        {
            spawnPos = pDesc->vSpawnPos;
            transformCom->SetTransformState(Transform::STATE_POS, XMVectorSetW(XMLoadFloat3(&spawnPos), 1.f));
        }

        levelIndex = pDesc->iLevelIndex;
    }

    if (FAILED(transformCom->Initialize(pArg)))
        return E_FAIL;

    return S_OK;
}

void GameObject::PriorityUpdate(_float fTimeDelta)
{
    // TODO
}

void GameObject::Update(_float fTimeDelta)
{
    
}

void GameObject::LateUpdate(_float fTimeDelta)
{
    // TODO
}

HRESULT GameObject::Render()
{
    return S_OK;
}

// 원형을 복제해 components가 소유하고, ppOut에는 빌려 쓰는 포인터를 전달한다.
HRESULT GameObject::AddComponent(_uint iPrototypeLevelIdx, const _wstring& strPrototypeTag, const _wstring& strComponentTag, Component** ppOut, void* pArg)
{
    if (nullptr == ppOut || nullptr != GetComponent(strComponentTag))
        return E_FAIL;

    auto component = gameInstance->CloneComponent(iPrototypeLevelIdx, strPrototypeTag, pArg);
    Component* pComp = component.get();
    if (nullptr == pComp)
        return E_FAIL;

    // 컨테이너에 추가 해준다.
    pComp->SetComponentOwner(weak_from_this().lock());
    components.emplace(strComponentTag, move(component));

    // 이중 포인터이기 때문에 *ppOut으로 이중 포인터의 주소에다가 pComp(일중 포인터) 대입.
    *ppOut = pComp;
    
    // ppOut observes the component owned by this object.

    return S_OK;
}

Component* GameObject::GetComponent(const _wstring& strCompTag)
{
    auto iter = components.find(strCompTag);

    if (iter != components.end())
        return iter->second.get();

    return nullptr;
}

_bool GameObject::IsObjInCam(_uint iGlobal)
{
    if (!gameInstance)
        return false;

    _uint iLevel = gameInstance->GetCurrentLevelIndex();

    auto pPlayer = gameInstance->FindLastObjectInLayer(iGlobal, iLevel, TEXT("A"));
    if (!pPlayer)
        return false;

    Transform* pCom = static_cast<Transform*>(pPlayer->GetComponent(TEXT("Com_Transform")));
    if (!pCom)
        return false;

    _vector vPlayerPos = pCom->GetTransformState(Transform::STATE_POS);
    _vector vPlayerLook = XMVector3Normalize(pCom->GetTransformState(Transform::STATE_LOOK));

    _vector vUIWorldPos = transformCom->GetTransformState(Transform::STATE_POS);

    _vector vMontoPlayerDir = -XMVector3Normalize(vPlayerPos - vUIWorldPos);
    _float fDot = XMVectorGetX(XMVector3Dot(vPlayerLook, vMontoPlayerDir));

    if (fDot >= 0.f)
        return true;
    else
        return false;
}


GameObject::~GameObject()
{
    // Destroy components while the owner's other members still exist.
    components.clear();
}
