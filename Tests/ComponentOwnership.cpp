#include <cstdio>
#include <crtdbg.h>
#include "GameInstance.h"
#include "GameObject.h"
#include "Transform.h"
#include "Model.h"
#include "PrototypeManager.h"
#include "VIBufferRect.h"
#include "VIBufferParticlePoint.h"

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
    shared_ptr<GameObject> Clone(void*) override { return nullptr; }
    void Own(unique_ptr<Component> component) { components.emplace(L"Probe", move(component)); }
};

int main()
{
#ifdef _DEBUG
    _CrtSetReportMode(_CRT_ASSERT, _CRTDBG_MODE_FILE);
    _CrtSetReportFile(_CRT_ASSERT, _CRTDBG_FILE_STDERR);
#endif
    ComPtr<ID3D11Device> device;
    ComPtr<ID3D11DeviceContext> context;
    if (FAILED(D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_WARP, nullptr, 0, nullptr, 0, D3D11_SDK_VERSION, device.GetAddressOf(), nullptr, context.GetAddressOf()))) return 1;
    {
        vector<AI_NONANIM_VTX> vertices(4);
        vertices[0].vPosition = _float3(0, 0, 0);
        vertices[1].vPosition = _float3(1, 0, 0);
        vertices[2].vPosition = _float3(1, 1, 0);
        vertices[3].vPosition = _float3(0, 1, 0);
        vector<AI_NONANIM_INDEX> faces(2);
        faces[0] = { 0, 1, 2 };
        faces[1] = { 0, 2, 3 };
        char folder[MAX_PATH] = {}, path[MAX_PATH] = {};
        if (!GetTempPathA(MAX_PATH, folder) || !GetTempFileNameA(folder, "gfi", 0, path)) return 48;
        {
            ofstream file(path, ios::binary | ios::trunc);
            auto write = [&](const auto& value) { file.write(reinterpret_cast<const char*>(&value), sizeof(value)); };
            int one = 1, zero = 0, four = 4, two = 2;
            const char name[] = "IndexRegression";
            int length = sizeof(name);
            write(one); write(length); file.write(name, length);
            write(zero); write(four); write(two);
            for (const auto& vertex : vertices) write(vertex);
            for (const auto& face : faces) write(face);
            write(zero);
            if (!file) return 49;
        }
        vector<_int> excluded;
        auto mesh = Model::Create(device.Get(), context.Get(), Model::TYPE_NONANIM, path, XMMatrixIdentity(), excluded, false, true);
        DeleteFileA(path);
        if (!mesh || FAILED(mesh->Render(0))) return 41;
        ComPtr<ID3D11Buffer> indexBuffer, readback;
        DXGI_FORMAT format = {};
        UINT offset = 0;
        context->IAGetIndexBuffer(indexBuffer.GetAddressOf(), &format, &offset);
        if (!indexBuffer || format != DXGI_FORMAT_R32_UINT) return 42;
        D3D11_BUFFER_DESC desc = {};
        indexBuffer->GetDesc(&desc);
        desc.Usage = D3D11_USAGE_STAGING;
        desc.BindFlags = 0;
        desc.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
        if (FAILED(device->CreateBuffer(&desc, nullptr, readback.GetAddressOf()))) return 43;
        context->CopyResource(readback.Get(), indexBuffer.Get());
        D3D11_MAPPED_SUBRESOURCE mapped = {};
        if (FAILED(context->Map(readback.Get(), 0, D3D11_MAP_READ, 0, &mapped))) return 44;
        const unsigned expected[] = { 0, 1, 2, 0, 2, 3 };
        const bool match = memcmp(mapped.pData, expected, sizeof(expected)) == 0;
        context->Unmap(readback.Get(), 0);
        if (!match) return 45;
        auto firstHit = mesh->FindHitPos(XMVectorSet(0.75f, 0.25f, 1, 1), XMVectorSet(0, 0, -1, 0), 10, XMMatrixIdentity());
        auto lastHit = mesh->FindHitPos(XMVectorSet(0.25f, 0.75f, 1, 1), XMVectorSet(0, 0, -1, 0), 10, XMMatrixIdentity());
        if (fabs(XMVectorGetX(firstHit) - 0.75f) > 0.001f || fabs(XMVectorGetY(firstHit) - 0.25f) > 0.001f) return 46;
        if (fabs(XMVectorGetX(lastHit) - 0.25f) > 0.001f || fabs(XMVectorGetY(lastHit) - 0.75f) > 0.001f) return 47;
        context->ClearState();
    }


    int destroyed = 0;
    {
        auto component = CreateComponent<ProbeComponent>(device.Get(), context.Get(), destroyed);
        if (SUCCEEDED(component->Initialize(nullptr))) return 2;
    }
    if (destroyed != 1) return 3;
    {
        auto component = CreateComponent<ProbeComponent>(device.Get(), context.Get(), destroyed);
        ResetRef(component);
        if (component || destroyed != 2) return 4;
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
        auto object = make_shared<ProbeObject>(device.Get(), context.Get());
        HRESULT result = object->Initialize(nullptr);
        auto transform = object->GetComponent(L"Com_Transform");
        bool duplicateRejected = FAILED(object->Initialize(nullptr));
        ResetRef(object);
        if (FAILED(result) || !transform || !duplicateRejected || object) return 7;
    }
    for (int i = 0; i < 32; ++i)
    {
        auto object = make_shared<ProbeObject>(device.Get(), context.Get());
        if (FAILED(object->Initialize(nullptr))) return 8;
        object->Own(CreateComponent<ProbeComponent>(device.Get(), context.Get(), destroyed));
        if (!object->GetComponent(L"Probe")) return 9;
        ResetRef(object);
        if (destroyed != i + 3) return 10;
    }
    {
        auto prototypes = PrototypeManager::Create(1);
        if (!prototypes) return 20;
        auto original = VIBufferRect::Create(device.Get(), context.Get());
        if (!original || FAILED(prototypes->AddPrototype(0, L"Rect", move(original)))) return 21;
        auto clone = prototypes->CloneComponent(0, L"Rect", nullptr);
        prototypes->Clear(0);
        auto buffer = dynamic_cast<VIBufferRect*>(clone.get());
        if (!buffer || FAILED(buffer->BindBufferDesc())) return 22;
        ComPtr<ID3D11Buffer> vertexBuffer;
        UINT stride = 0, offset = 0;
        context->IAGetVertexBuffers(0, 1, vertexBuffer.GetAddressOf(), &stride, &offset);
        D3D11_BUFFER_DESC desc = {};
        if (!vertexBuffer) return 23;
        vertexBuffer->GetDesc(&desc);
        if (desc.ByteWidth == 0 || stride == 0) return 24;
        context->ClearState();
    }
    {
        VIBufferParticleInstance::PARTICLE_DESC desc = {};
        desc.iNumInstances = 4;
        desc.vSpeed = _float2(1.f, 1.1f);
        desc.vLifeTime = _float2(1.f, 1.1f);
        desc.vSize = _float2(1.f, 1.1f);
        desc.vRange = _float3(1.f, 1.f, 1.f);
        auto original = VIBufferParticlePoint::Create(device.Get(), context.Get(), desc);
        if (!original) return 25;
        auto first = original->Clone(nullptr);
        auto second = original->Clone(nullptr);
        ResetRef(original);
        auto firstParticles = dynamic_cast<VIBufferParticlePoint*>(first.get());
        auto secondParticles = dynamic_cast<VIBufferParticlePoint*>(second.get());
        if (!firstParticles || !secondParticles) return 26;
        ComPtr<ID3D11Buffer> firstBuffer, secondBuffer;
        UINT stride = 0, offset = 0;
        firstParticles->BindBufferDesc();
        context->IAGetVertexBuffers(1, 1, firstBuffer.GetAddressOf(), &stride, &offset);
        secondParticles->BindBufferDesc();
        context->IAGetVertexBuffers(1, 1, secondBuffer.GetAddressOf(), &stride, &offset);
        if (!firstBuffer || !secondBuffer || firstBuffer.Get() == secondBuffer.Get()) return 27;
        firstParticles->Activate();
        firstParticles->SpreadParticles(0.1f);
        firstParticles->ResetParticles();
        if (secondParticles->IsActivate()) return 28;
        context->ClearState();
    }

    {
        char tempFolder[MAX_PATH] = {}, tempFile[MAX_PATH] = {};
        if (!GetTempPathA(MAX_PATH, tempFolder) || !GetTempFileNameA(tempFolder, "gfm", 0, tempFile)) return 30;
        {
            ofstream file(tempFile, ios::binary | ios::trunc);
            auto write = [&](const auto& value) { file.write(reinterpret_cast<const char*>(&value), sizeof(value)); };
            int one = 1, zero = 0;
            AI_BONE_INFO bone = {};
            bone.iParentIndex = -1;
            strcpy_s(bone.szBoneName, "Root");
            XMStoreFloat4x4(&bone.TransformMatrix, XMMatrixIdentity());
            XMStoreFloat4x4(&bone.CombinedMatrix, XMMatrixIdentity());
            AI_ANIMATION_INFO animation = {};
            strcpy_s(animation.szAnimName, "Move");
            animation.fDuration = 1.f;
            animation.fTickPerSecond = 1.f;
            animation.iNumChannels = 1;
            AI_CHANNEL_INFO channel = {};
            strcpy_s(channel.szChannelName, "Root");
            channel.iNumKeyFrame = 2;
            KEYFRAME start = {};
            start.vScale = _float3(1, 1, 1);
            start.vRotation = _float4(0, 0, 0, 1);
            KEYFRAME end = start;
            end.vPosition = _float3(10, 0, 0);
            end.vKeyFramePosition = 1.f;
            write(one); write(bone); write(one); write(animation); write(channel);
            write(start); write(end); write(zero); write(zero);
            if (!file) return 31;
        }
        vector<_int> excluded;
        auto original = Model::Create(device.Get(), context.Get(), Model::TYPE_ANIM, tempFile, XMMatrixIdentity(), excluded, false, true);
        DeleteFileA(tempFile);
        if (!original) return 32;
        auto first = original->Clone(nullptr), second = original->Clone(nullptr);
        auto firstModel = dynamic_cast<Model*>(first.get());
        auto secondModel = dynamic_cast<Model*>(second.get());
        if (!firstModel || !secondModel) return 33;
        if (firstModel->GetBone("Root") == secondModel->GetBone("Root")) return 34;
        if (firstModel->GetAnimation(0) == secondModel->GetAnimation(0)) return 35;
        if (firstModel->GetAnimation(0)->GetChannelVector()[0] != secondModel->GetAnimation(0)->GetChannelVector()[0]) return 36;
        ResetRef(original);
        firstModel->UpdateAnimation(0.25f);
        if (fabs(firstModel->GetBoneCombinedMatrix("Root")->_41 - 2.5f) > 0.001f) return 37;
        if (fabs(secondModel->GetBoneCombinedMatrix("Root")->_41) > 0.001f) return 38;
        secondModel->UpdateAnimation(0.5f);
        if (fabs(secondModel->GetBoneCombinedMatrix("Root")->_41 - 5.f) > 0.001f) return 39;
        if (fabs(firstModel->GetBoneCombinedMatrix("Root")->_41 - 2.5f) > 0.001f) return 40;

        // A frame may cross an event without ever sampling its exact timestamp.
        auto animation = firstModel->GetAnimation(0);
        animation->InsertAlertPoint("ACTIVE", 0.5f);
        animation->InsertAlertPointSound("ACTIVE_SOUND", 0.5f);
        firstModel->UpdateAnimation(0.22f);
        if (animation->GetAlertPointName() != "NONE") return 60;
        firstModel->UpdateAnimation(0.05f);
        if (animation->GetAlertPointName() != "ACTIVE") return 61;
        if (animation->GetAlertPointSoundName() != "ACTIVE_SOUND") return 62;
        firstModel->UpdateAnimation(0.f);
        if (animation->GetAlertPointName() != "NONE") return 63;
        firstModel->UpdateAnimation(0.01f);
        if (animation->GetAlertPointName() != "NONE") return 64;

        animation->InsertAlertPoint("END", 1.f);
        firstModel->UpdateAnimation(1.f);
        if (animation->GetAlertPointName() != "END") return 65;
        firstModel->UpdateAnimation(1.f);
        if (animation->GetAlertPointName() != "NONE") return 66;
        if (secondModel->GetAnimation(0)->GetAlertPointName() != "NONE") return 67;

        firstModel->ResetCurrentAnimation();
        firstModel->SetupAnimation(0, Animation::LOOP);
        firstModel->UpdateAnimation(0.52f);
        if (animation->GetAlertPointName() != "ACTIVE") return 68;
        firstModel->UpdateAnimation(0.6f);
        if (animation->GetAlertPointName() != "END") return 69;
        firstModel->UpdateAnimation(0.52f);
        if (animation->GetAlertPointName() != "ACTIVE") return 70;
        puts("PASS: skipped animation timestamps, sounds, no duplicate events, end clamp, loop boundary and independent instances");
    }

    for (int i = 0; i < 8; ++i)
    {
        auto engine = GameInstance::GetInstance();
        if (!engine) return 11;
        GameInstance::ReleaseEngine();
        GameInstance::ReleaseEngine();
    }
    puts("PASS: constructor forwarding, failed initialization cleanup, explicit early release, independent transforms, 32 GameObject cycles, prototype-independent GPU buffers, independent particle instances and animated model state");
    return 0;
}
