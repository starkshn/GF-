#include <cassert>
#include <cstdio>
#include "RenderTarget.h"
#include "RenderTargetManager.h"

using namespace Engine;

int main()
{
    ComPtr<ID3D11Device> device;
    ComPtr<ID3D11DeviceContext> context;
    D3D_FEATURE_LEVEL level;
    HRESULT result = D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_WARP, nullptr, 0, nullptr, 0,
        D3D11_SDK_VERSION, device.GetAddressOf(), &level, context.GetAddressOf());
    if (FAILED(result)) return 1;

    auto target = make_shared<RenderTarget>(device.Get(), context.Get());
    if (FAILED(target->Initialize(16, 16, DXGI_FORMAT_R8G8B8A8_UNORM, _float4(0,0,0,1)))) return 2;
    ComPtr<ID3D11Resource> writeResource;
    ComPtr<ID3D11Resource> readResource;
    target->GetRTV()->GetResource(writeResource.GetAddressOf());
    target->GetShaderResourceView()->GetResource(readResource.GetAddressOf());
    if (writeResource.Get() != readResource.Get()) return 3;

    weak_ptr<RenderTarget> observer = target;
    vector<shared_ptr<RenderTarget>> queue;
    queue.push_back(target);
    ResetRef(target);
    if (observer.expired()) return 4;
    queue.clear();
    if (!observer.expired()) return 5;
    ResetRef(writeResource);
    ResetRef(readResource);

    auto previous = RenderTarget::Create(device.Get(), context.Get(), 16, 16,
        DXGI_FORMAT_R8G8B8A8_UNORM, _float4(0,0,0,1));
    ID3D11RenderTargetView* previousView = previous->GetRTV();
    context->OMSetRenderTargets(1, &previousView, nullptr);

    for (int iteration=0; iteration<16; ++iteration)
    {
        auto manager = RenderTargetManager::Create(device.Get(), context.Get());
        if (!manager) return 6;
        if (FAILED(manager->CreateTexture(L"Color",16,16,DXGI_FORMAT_R8G8B8A8_UNORM,_float4(0,0,0,1)))) return 7;
        if (SUCCEEDED(manager->CreateTexture(L"Color",16,16,DXGI_FORMAT_R8G8B8A8_UNORM,_float4(0,0,0,1)))) return 8;
        if (SUCCEEDED(manager->AddRenderTargetToGroup(L"Pass",L"Missing"))) return 9;
        if (FAILED(manager->AddRenderTargetToGroup(L"Pass",L"Color"))) return 10;
        if (FAILED(manager->BeginRenderTargetGroup(L"Pass",nullptr,true))) return 11;
        ComPtr<ID3D11RenderTargetView> current;
        context->OMGetRenderTargets(1,current.GetAddressOf(),nullptr);
        if (current.Get()!=manager->FindRenderTarget(L"Color")->GetRTV()) return 12;
        if (FAILED(manager->EndRenderTargetGroup())) return 13;
        context->OMGetRenderTargets(1,current.ReleaseAndGetAddressOf(),nullptr);
        if (current.Get()!=previousView) return 14;
        auto group=manager->FindRenderTargetGroup(L"Pass");
        weak_ptr<RenderTarget> groupObserver=group->front();
        group->clear();
        if (groupObserver.expired()) return 15;
        ResetRef(manager);
        if (!groupObserver.expired()) return 16;
    }

    auto invalid = make_shared<RenderTarget>(device.Get(),context.Get());
    if (SUCCEEDED(invalid->Initialize(0,16,DXGI_FORMAT_R8G8B8A8_UNORM,_float4(0,0,0,1)))) return 17;
    ResetRef(invalid);
    context->ClearState();
    puts("PASS: resource identity, shared lifetime, group restoration, 16 create/destroy cycles, initialization failure");
    return 0;
}
