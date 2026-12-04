#include "Component.h"
#include "GameInstance.h"

Component::Component(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    device(pDevice),
    deviceContext(pContext),
    gameInstance(GameInstance::GetInstance()),
    isCloned(false)
{
}

Component::Component(const Component& Prototype)
    :
    device(Prototype.device.Get()),
    deviceContext(Prototype.deviceContext.Get()),
    gameInstance(GameInstance::GetInstance()),
    isCloned(true)
{
}

HRESULT Component::InitializePrototype()
{
    return S_OK;
}

HRESULT Component::Initialize(void* pArg)
{

    return S_OK;
}

Component::~Component()
{

    gameInstance = nullptr;
}
