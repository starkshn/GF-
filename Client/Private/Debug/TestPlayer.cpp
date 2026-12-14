#include "pch.h"
#include "TestPlayer.h"

#include "GameInstance.h"
#include "TestPlayerBody.h"
#include "TestPlayerWeapon.h"

TestPlayer::TestPlayer(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    ContainerObject(pDevice, pContext)
{
}

TestPlayer::TestPlayer(const TestPlayer& Prototype)
    :
    ContainerObject(Prototype)
{
}

HRESULT TestPlayer::InitializePrototype()
{
    return S_OK;
}

HRESULT TestPlayer::Initialize(void* pArg)
{
    CONTAINER_OBJECT_DESC Desc = {};
    Desc.iNumPartObjects = PART_END;
    Desc.fSpeedPerSec = 10.f;
    Desc.fRotSpeedPerSec = XMConvertToRadians(90.f);

    if (FAILED(__super::Initialize(&Desc)))
        return E_FAIL;

    if (FAILED(CreateComponents()))
        return E_FAIL;

    if (FAILED(Ready_PartObjects()))
        return E_FAIL;

    return S_OK;
}

void TestPlayer::PriorityUpdate(_float fTimeDelta)
{
    __super::PriorityUpdate(fTimeDelta);
}

void TestPlayer::Update(_float fTimeDelta)
{
    if (gameInstance->KeyPressing(KEY::DOWN))
    {
        transformCom->GoBackward(fTimeDelta);
        state &= ~STATE_IDLE;
        state |= STATE_WALK;
    }
    // 땐 경우
    else if (gameInstance->KeyUp(KEY::DOWN))
    {
        if (state & STATE_WALK)
            state ^= STATE_WALK;

        state |= STATE_IDLE;
    }

    if (gameInstance->KeyPressing(KEY::UP))
    {
        transformCom->GoFoward(fTimeDelta);
        state &= ~STATE_IDLE;
        state |= STATE_WALK;
    }
    // 땐 경우
    else if (gameInstance->KeyUp(KEY::UP))
    {
        if (state & STATE_WALK)
            state ^= STATE_WALK;

        state |= STATE_IDLE;
    }

    if (gameInstance->KeyPressing(KEY::LEFT))
        transformCom->Turn(XMVectorSet(0.f, 1.f, 0.f, 0.f), fTimeDelta * -1.f);

    if (gameInstance->KeyPressing(KEY::RIGHT))
        transformCom->Turn(XMVectorSet(0.f, 1.f, 0.f, 0.f), fTimeDelta);

    __super::Update(fTimeDelta);
}

void TestPlayer::LateUpdate(_float fTimeDelta)
{
    __super::LateUpdate(fTimeDelta);
}

HRESULT TestPlayer::Render()
{
    return S_OK;
}

HRESULT TestPlayer::CreateComponents()
{
    // TOOD : 241024 일단 아무것도 안한다.
    return S_OK;
}

HRESULT TestPlayer::Ready_PartObjects()
{
    {
        TestPlayerBody::TESTPLAYERBODY_DESC Desc = {};
        Desc.pParentMatrix = transformCom->GetWorldMatrixPtr();
        Desc.pState = &state;

        partObjects[PART_BODY] = gameInstance->CloneGameObject(LEVEL_GAMEPLAY, TEXT("Prototype_GameObject_TestPlayerBody"), &Desc);
        if (partObjects[PART_BODY]) partObjects[PART_BODY]->SetParentObject(shared_from_this());
        if (nullptr == partObjects[PART_BODY]) return E_FAIL;
    }
    

    {
        TestPlayerWeapon::TESTWEAPON_DESC Desc = {};
        Desc.pParentMatrix = transformCom->GetWorldMatrixPtr();
        Desc.pState = &state;
        Desc.pSocketMatrix = static_cast<TestPlayerBody*>(partObjects[PART_BODY].get())->GetBoneCombiedMatrix("SWORD");

        partObjects[PART_WEAPON] = gameInstance->CloneGameObject(LEVEL_GAMEPLAY, TEXT("Prototype_GameObject_TestPlayerWeapon"), &Desc);
        if (partObjects[PART_WEAPON]) partObjects[PART_WEAPON]->SetParentObject(shared_from_this());
        if (nullptr == partObjects[PART_WEAPON]) return E_FAIL;
    }

    return S_OK;
}

shared_ptr<TestPlayer> TestPlayer::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
    auto pInstance = make_shared<TestPlayer>(pDevice, pContext);

    if (FAILED(pInstance->InitializePrototype()))
    {
        SHOW_ERROR_MESSAGE("Failed to Created : CTestPlayer");
        return nullptr;
    }

    return pInstance;
}

shared_ptr<GameObject> TestPlayer::Clone(void* pArg)
{
    auto pInstance = make_shared<TestPlayer>(*this);

    if (FAILED(pInstance->Initialize(pArg)))
    {
        SHOW_ERROR_MESSAGE("Failed to Cloned : CTestPlayer");
        return nullptr;
    }

    return pInstance;
}

TestPlayer::~TestPlayer() = default;
