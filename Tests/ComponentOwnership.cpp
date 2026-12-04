#include <cstdio>
#include "GameInstance.h"
#include "GameObject.h"
#include "Transform.h"

using namespace Engine;

class ProbeComponent final : public Component
{
public:
    ProbeComponent(ID3D11Device* device, ID3D11DeviceContext* context, int& destroyed)
        : Component(device, context), destroyed(destroyed) {}
    ~ProbeComponent() override { ++destroyed; }
    HRESULT Initialize(void*) override { return E_FAIL; }
    unique_ptr<Component> Clone(void*) override { return nullptr; }
private:
    int& destroyed;
};

class ProbeObject final : public GameObject
{
public:
    ProbeObject(ID3D11Device* device, ID3D11DeviceContext* context) : GameObject(device, context) {}
    ~ProbeObject() override = default;
    GameObject* Clone(void*) override { return nullptr; }
    void Own(unique_ptr<Component> component) { components.emplace(L"Probe", move(component)); }
};

int main()
{
    ComPtr<ID3D11Device> device;
    ComPtr<ID3D11DeviceContext> context;
    if (FAILED(D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_WARP, nullptr, 0, nullptr, 0, D3D11_SDK_VERSION, device.GetAddressOf(), nullptr, context.GetAddressOf()))) return 1;
    int destroyed = 0;
    {
        auto component = CreateComponent<ProbeComponent>(device.Get(), context.Get(), destroyed);
        if (SUCCEEDED(component->Initialize(nullptr))) return 2;
    }
    if (destroyed != 1) return 3;
    {
        auto component = CreateComponent<ProbeComponent>(device.Get(), context.Get(), destroyed);
        // Exercise the remaining legacy Release path, with exactly one owner.
        auto legacy = component.release();
        SafeRelease(legacy);
        if (legacy || destroyed != 2) return 4;
    }
    auto a = CreateComponent<Transform>(device.Get(), context.Get());
    auto b = CreateComponent<Transform>(device.Get(), context.Get());
    if (FAILED(a->InitializePrototype()) || FAILED(b->InitializePrototype())) return 5;
    a->SetTransformState(Transform::STATE_POS, XMVectorSet(10, 0, 0, 1));
    if (XMVectorGetX(b->GetTransformState(Transform::STATE_POS)) != 0) return 6;
    ResetRef(a);
    ResetRef(b);
    for (int i = 0; i < 32; ++i)
    {
        auto object = make_unique<ProbeObject>(device.Get(), context.Get());
        // GameObject itself still has legacy ownership; hand off before Initialize.
        auto legacy = object.release();
        HRESULT result = legacy->Initialize(nullptr);
        auto transform = legacy->GetComponent(L"Com_Transform");
        bool duplicateRejected = FAILED(legacy->Initialize(nullptr));
        SafeRelease(legacy);
        if (FAILED(result) || !transform || !duplicateRejected || legacy) return 7;
    }
    for (int i = 0; i < 32; ++i)
    {
        auto object = make_unique<ProbeObject>(device.Get(), context.Get());
        if (FAILED(object->Initialize(nullptr))) return 8;
        object->Own(CreateComponent<ProbeComponent>(device.Get(), context.Get(), destroyed));
        if (!object->GetComponent(L"Probe")) return 9;
        ResetRef(object);
        if (destroyed != i + 3) return 10;
    }
    for (int i = 0; i < 8; ++i)
    {
        auto engine = GameInstance::GetInstance();
        if (!engine) return 11;
        GameInstance::ReleaseEngine();
        GameInstance::ReleaseEngine();
    }
    puts("PASS: constructor forwarding, failed initialization cleanup, legacy Release, independent transforms, 32 GameObject create/destroy cycles");
    return 0;
}
