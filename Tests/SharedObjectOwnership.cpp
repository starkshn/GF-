#include <cstdio>
#include "GameInstance.h"
#include "ContainerObject.h"
#include "Layer.h"
#include "Renderer.h"
#include "PrototypeManager.h"
#include "UIParent.h"

using namespace Engine;

class ProbeObject final : public ContainerObject
{
public:
    ProbeObject(ID3D11Device* device, ID3D11DeviceContext* context, int& destroyed)
        : ContainerObject(device, context), destroyed(destroyed) {}
    ProbeObject(const ProbeObject& source) : ContainerObject(source), destroyed(source.destroyed) {}
    ~ProbeObject() override { ++destroyed; }
    shared_ptr<GameObject> Clone(void* arg) override
    {
        auto object = make_shared<ProbeObject>(*this);
        if (arg || FAILED(object->Initialize(nullptr))) return nullptr;
        return object;
    }
    void AddPart(const shared_ptr<GameObject>& part)
    {
        partObjects.push_back(part);
        part->SetParentObject(shared_from_this());
    }
    HRESULT Render() override { return failRender ? E_FAIL : S_OK; }
    bool failRender = false;
    int& destroyed;
};

class ProbeUI final : public UIParent
{
public:
    ProbeUI(ID3D11Device* device, ID3D11DeviceContext* context) : UIParent(device, context) {}
    shared_ptr<GameObject> Clone(void*) override { return nullptr; }
};

#define CHECK(value) do { if (!(value)) { printf("FAIL line %d: %s\n", __LINE__, #value); return 1; } } while (false)

int main()
{
    ComPtr<ID3D11Device> device;
    ComPtr<ID3D11DeviceContext> context;
    CHECK(SUCCEEDED(D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_WARP, nullptr, 0, nullptr, 0, D3D11_SDK_VERSION, device.GetAddressOf(), nullptr, context.GetAddressOf())));
    auto renderer = make_unique<Renderer>(device.Get(), context.Get());
    int destroyed = 0;
    for (int i = 0; i < 32; ++i)
    {
        auto layer = Layer::Create();
        auto object = make_shared<ProbeObject>(device.Get(), context.Get(), destroyed);
        auto raw = object.get();
        weak_ptr<GameObject> observed = object;
        CHECK(SUCCEEDED(layer->AddGameObject(object)));
        CHECK(SUCCEEDED(renderer->AddRenderObject(Renderer::RG_NONBLEND, object)));
        CHECK(SUCCEEDED(renderer->AddRenderObject(Renderer::RG_SHADOW, object)));
        ResetRef(object);
        CHECK(layer->RemoveFromLayer(raw));
        CHECK(!observed.expired() && destroyed == i);
        renderer->ClearRenderObjects();
        CHECK(observed.expired() && destroyed == i + 1);
        ResetRef(layer);
    }
    {
        auto parent = make_shared<ProbeObject>(device.Get(), context.Get(), destroyed);
        auto part = make_shared<ProbeObject>(device.Get(), context.Get(), destroyed);
        weak_ptr<GameObject> parentWatch = parent, partWatch = part;
        parent->AddPart(part);
        CHECK(SUCCEEDED(renderer->AddRenderObject(Renderer::RG_NONBLEND, part)));
        ResetRef(parent);
        ResetRef(part);
        CHECK(!parentWatch.expired() && !partWatch.expired());
        renderer->ClearRenderObjects();
        CHECK(parentWatch.expired() && partWatch.expired() && destroyed == 34);
    }
    {
        auto parent = make_shared<ProbeObject>(device.Get(), context.Get(), destroyed);
        auto part = make_shared<ProbeObject>(device.Get(), context.Get(), destroyed);
        parent->AddPart(part);
        ResetRef(parent);
        CHECK(FAILED(renderer->AddRenderObject(Renderer::RG_NONBLEND, part)));
    }
    {
        auto prototypes = PrototypeManager::Create(2);
        auto prototype = make_shared<ProbeObject>(device.Get(), context.Get(), destroyed);
        CHECK(SUCCEEDED(prototypes->AddPrototype(0, L"Probe", prototype)));
        CHECK(FAILED(prototypes->AddPrototype(0, L"Probe", prototype)));
        CHECK(!prototypes->CloneGameObject(2, L"Probe", nullptr));
        CHECK(!prototypes->CloneGameObject(0, L"Missing", nullptr));
        auto first = prototypes->CloneGameObject(0, L"Probe", nullptr);
        auto second = prototypes->CloneGameObject(0, L"Probe", nullptr);
        CHECK(first && second && first != second);
        auto firstTransform = static_cast<Transform*>(first->GetComponent(L"Com_Transform"));
        auto secondTransform = static_cast<Transform*>(second->GetComponent(L"Com_Transform"));
        firstTransform->SetTransformState(Transform::STATE_POS, XMVectorSet(9, 0, 0, 1));
        CHECK(XMVectorGetX(secondTransform->GetTransformState(Transform::STATE_POS)) == 0);
        int before = destroyed;
        CHECK(!prototypes->CloneGameObject(0, L"Probe", &before));
        CHECK(destroyed == before + 1);
        prototypes->Clear(0);
        CHECK(first->GetComponent(L"Com_Transform"));
        ResetRef(prototypes);
    }
#ifdef _DEBUG
    {
        auto object = make_shared<ProbeObject>(device.Get(), context.Get(), destroyed);
        CHECK(SUCCEEDED(object->Initialize(nullptr)));
        weak_ptr<GameObject> observed = object;
        CHECK(SUCCEEDED(renderer->AddDebugComponent(object->GetComponent(L"Com_Transform"))));
        ResetRef(object);
        CHECK(!observed.expired());
        renderer->ClearRenderObjects();
        CHECK(observed.expired());
    }
#endif
    {
        ProbeObject unowned(device.Get(), context.Get(), destroyed);
        CHECK(FAILED(renderer->AddRenderObject(Renderer::RG_NONBLEND, unowned.weak_from_this().lock())));
        CHECK(FAILED(renderer->AddRenderObject(Renderer::RG_END, unowned.weak_from_this().lock())));
    }
    {
        auto parent = make_shared<ProbeObject>(device.Get(), context.Get(), destroyed);
        auto part = make_shared<ProbeObject>(device.Get(), context.Get(), destroyed);
        parent->AddPart(part);
        part->failRender = true;
        weak_ptr<GameObject> parentWatch = parent, partWatch = part;
        CHECK(SUCCEEDED(renderer->AddRenderObject(Renderer::RG_PRIORITY, part)));
        ResetRef(parent);
        ResetRef(part);
        CHECK(FAILED(renderer->RenderFrame()));
        CHECK(parentWatch.expired() && partWatch.expired());
    }
    {
        auto ui = make_shared<ProbeUI>(device.Get(), context.Get());
        auto target = make_shared<ProbeObject>(device.Get(), context.Get(), destroyed);
        ui->SetUIOwner(target.get());
        CHECK(ui->GetUIOwner() == target);
        ResetRef(target);
        CHECK(!ui->GetUIOwner());
        CHECK(!ui->GetPerpectiveUIOwnerIsInFrustum());
    }
    ResetRef(renderer);
    GameInstance::ReleaseEngine();
    puts("PASS: 32 layer/render lifetimes, parent/part lifetime without cycles, expired owner rejection, clone independence/failure, debug component owner");
}
