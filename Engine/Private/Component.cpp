#include "Component.h"
#include "GameInstance.h"

Component::Component(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    device(pDevice),
    deviceContext(pContext),
    gameInstance(GameInstance::GetInstance()),
    isCloned(false)
{
    SafeAddRef(device);
    SafeAddRef(deviceContext);
    SafeAddRef(gameInstance);
}

Component::Component(const Component& Prototype)
    :
    device(Prototype.device),
    deviceContext(Prototype.deviceContext),
    gameInstance(GameInstance::GetInstance()),
    isCloned(true)
{
    SafeAddRef(device);
    SafeAddRef(deviceContext);
    SafeAddRef(gameInstance);
}

HRESULT Component::InitializePrototype()
{
    return S_OK;
}

HRESULT Component::Initialize(void* pArg)
{

    return S_OK;
}

void Component::Free()
{
    __super::Free();

    SafeRelease(device);
    SafeRelease(deviceContext);
    SafeRelease(gameInstance);
}
