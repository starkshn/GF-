#include "GameObject.h"
#include "GameInstance.h"

GameObject::GameObject(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    device(pDevice), 
    deviceContext(pContext),
    gameInstance(GameInstance::GetInstance())
{
    SafeAddRef(device);
    SafeAddRef(deviceContext);
    SafeAddRef(gameInstance);
}

GameObject::GameObject(const GameObject& ProtoType)
    :
    device(ProtoType.device),
    deviceContext(ProtoType.deviceContext),
    gameInstance(ProtoType.gameInstance),
    objectTag(ProtoType.objectTag)
{
    SafeAddRef(device);
    SafeAddRef(deviceContext);
    SafeAddRef(gameInstance);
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
    if (transformOwner)
        return E_FAIL;

    transformOwner = CreateComponent<Transform>(device, deviceContext);
    transformCom = transformOwner.get();
    if (FAILED(transformCom->InitializePrototype()))
        return E_FAIL;

    components.emplace(TEXT("Com_Transform"), transformCom);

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

// Add_Comp함수를 통해 원본 컴포넌트 객체를 찾아서 사본을 만들어서 return해주고, 리턴받은 사본객체를 CGameObject 멤버 변수인 map 컨테이너에 추가를 해준다.
// - 이렇게 한 이유는 다른 객체의 컴포넌트를 참조하는 일이 발생할 수 있기 때문이다. 예를 들어 상대방의 위치를 알고싶다거나 하는 경우 CTransformCom에 접근하여 3행의 정보를 얻어와야 하는데 이를 CGameObject나 특정 객체에 컴포넌트를 리턴하는 기능을 만들어 버리면 컴포넌트 개수가 많아질 수록 컴포넌트 객체를 리턴하는 함수도 따라서 증가해야한다.
// - ppOut을 포인터롤 받아주고 있는데 해당 함수의 의도는 매개 변수로 들어온 iPrototypeLevelIdx, strPrototypeTag, strComponentTag로 부터 원형을 찾아 사본을 만들어서 이를 std::map에 저장하여 다른 객체들이 현재 객체의 컴포넌트를 이용하고 싶을 때 빠르고 쉽게 참조를 할 수 있게 하기 위함의 의도를 둔 함수이다.
HRESULT GameObject::AddComponent(_uint iPrototypeLevelIdx, const _wstring& strPrototypeTag, const _wstring& strComponentTag, Component** ppOut, void* pArg)
{
    if (nullptr != GetComponent(strComponentTag))
        return E_FAIL;

    // 이미 CComponent를 상속받는 것을 알기 때문에 static_cast를 한다(다이나믹도 노상관)
    Component* pComp = static_cast<Component*>(gameInstance->ClonePrototype(PROTOTYPE::PROTO_COMPONENT, iPrototypeLevelIdx, strPrototypeTag, pArg));
    if (nullptr == pComp)
        return E_FAIL;

    // 컨테이너에 추가 해준다.
    components.emplace(strComponentTag, pComp);

    // 이중 포인터이기 때문에 *ppOut으로 이중 포인터의 주소에다가 pComp(일중 포인터) 대입.
    *ppOut = pComp;
    
    // 참조하는 카운트가 ppOut에 늘어났으므로 ref cnt증가 시킨다.
    SafeAddRef(pComp);

    return S_OK;
}

Component* GameObject::GetComponent(const _wstring& strCompTag)
{
    auto iter = components.find(strCompTag);

    if (iter != components.end())
        return iter->second;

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


void GameObject::Free()
{
    __super::Free();

    SafeRelease(device);
    SafeRelease(deviceContext);
    SafeRelease(gameInstance);
    for (auto& Pair : components)
        if (Pair.second != transformOwner.get())
            SafeRelease(Pair.second);

    transformCom = nullptr;

    components.clear();
}
