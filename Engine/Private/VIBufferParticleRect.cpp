#include "VIBufferParticleRect.h"
#include "GameInstance.h"

VIBufferParticleRect::VIBufferParticleRect(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    VIBufferParticleInstance(pDevice, pContext)
{

}

VIBufferParticleRect::VIBufferParticleRect(const VIBufferParticleRect& Prototype)
    :
    VIBufferParticleInstance(Prototype)
{
}

HRESULT VIBufferParticleRect::InitializePrototype(const PARTICLE_DESC& ParticleDesc)
{
    numVertexBuffers = 2;                        // 버텍스 버퍼 개수 2개
    numInstances = ParticleDesc.iNumInstances;    // 인스턴스의 개수
    // 폭팔하는 파티클의 입자 개수가 10000개라면 10000개가 될 것이다.

    vertexStride = sizeof(VTX_POSTEX);            // 정점 하나당의 사이즈
    numVertices = 4;                             // 버퍼의 정점 개수

    indexStride = sizeof(_ushort);               // 인덱스 버퍼 원소 하나의 사이즈
    numIndices = 6 * numInstances;            // 인덱스 버퍼의 개수
    // 사각형의 원래 인덱스 버퍼의 원소의 개수는 원래 6개이다 012 023
    // 여기에 인스턴스 개수를 곱해주면 인덱스 버퍼의 총 원소의 개수가 나온다.

    indexFormat = DXGI_FORMAT_R16_UINT;
    primitiveTopology = D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST;

#pragma region VERTEX_BUFFER

    ZeroMemory(&bufferDesc, sizeof bufferDesc);

    bufferDesc.ByteWidth = vertexStride * numVertices;      // 정점 버퍼 사이즈
    bufferDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
    bufferDesc.Usage = D3D11_USAGE_DEFAULT;
    bufferDesc.StructureByteStride = vertexStride;             // 정점 하나당 사이즈
    bufferDesc.CPUAccessFlags = 0;
    bufferDesc.MiscFlags = 0;

    auto pVerticesStorage = make_unique<VTX_POSTEX[]>(numVertices);
    VTX_POSTEX* pVertices = pVerticesStorage.get();
    ZeroMemory(pVertices, sizeof(VTX_POSTEX) * numVertices);

    pVertices[0].vPosition = XMFLOAT3(-0.5f, 0.5f, 0.f);
    pVertices[0].vTexcoord = XMFLOAT2(0.f, 0.f);

    pVertices[1].vPosition = XMFLOAT3(0.5f, 0.5f, 0.f);
    pVertices[1].vTexcoord = XMFLOAT2(1.f, 0.f);

    pVertices[2].vPosition = XMFLOAT3(0.5f, -0.5f, 0.f);
    pVertices[2].vTexcoord = XMFLOAT2(1.f, 1.f);

    pVertices[3].vPosition = XMFLOAT3(-0.5f, -0.5f, 0.f);
    pVertices[3].vTexcoord = XMFLOAT2(0.f, 1.f);

    ZeroMemory(&subResourceDesc, sizeof subResourceDesc);
    subResourceDesc.pSysMem = pVertices;

    if (FAILED(__super::CreateBuffer(&vb)))
        return E_FAIL;


#pragma endregion

#pragma region INDEX_BUFFFER

    ZeroMemory(&bufferDesc, sizeof bufferDesc);

    // 인덱스 버퍼의 총 바이트 수
    bufferDesc.ByteWidth = indexStride * numIndices;
    bufferDesc.BindFlags = D3D11_BIND_INDEX_BUFFER;
    bufferDesc.Usage = D3D11_USAGE_DEFAULT;
    bufferDesc.StructureByteStride = 0;
    bufferDesc.CPUAccessFlags = 0;
    bufferDesc.MiscFlags = 0;

    auto pIndicesStorage = make_unique<_ushort[]>(numIndices);
    _ushort* pIndices = pIndicesStorage.get();
    ZeroMemory(pIndices, sizeof(_ushort) * numIndices);

    _uint iNumIndices = 0;

    // 인스턴스 개수만큼 인덱스 번호를 채워준다.
    for (_uint i = 0; i < numInstances; ++i)
    {
        pIndices[iNumIndices++] = 0;
        pIndices[iNumIndices++] = 1;
        pIndices[iNumIndices++] = 2;

        pIndices[iNumIndices++] = 0;
        pIndices[iNumIndices++] = 2;
        pIndices[iNumIndices++] = 3;
    }

    ZeroMemory(&subResourceDesc, sizeof(D3D11_SUBRESOURCE_DATA));
    subResourceDesc.pSysMem = pIndices;

    if (FAILED(__super::CreateBuffer(&ib)))
        return E_FAIL;


#pragma endregion

#pragma region INSTANCE_BUFFER

    instanceStride = sizeof(VTX_INSTANCE);           // 인스턴싱 버퍼의 정점 하나의 사이즈
    numIndexPerInstance = 6;                         // 인스턴스당 인덱스 개수

    ZeroMemory(&bufferDesc, sizeof bufferDesc);

    instanceBufferDesc.ByteWidth = instanceStride * numInstances;   // 인스턴싱 버퍼 전체 사이즈
    instanceBufferDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
    instanceBufferDesc.Usage = D3D11_USAGE_DYNAMIC;
    instanceBufferDesc.StructureByteStride = instanceStride;
    instanceBufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
    instanceBufferDesc.MiscFlags = 0;

    instanceVertices.resize(numInstances);
    ZeroMemory(instanceVertices.data(), instanceStride * numInstances);

    isLoopParticle = ParticleDesc.bIsLoop;
    speeds.resize(numInstances);
    pivot = ParticleDesc.vPivot;

    for (_uint i = 0; i < numInstances; ++i)
    {
        speeds[i] = gameInstance->ComputeRandom(ParticleDesc.vSpeed.x, ParticleDesc.vSpeed.y);
        _float fSize = gameInstance->ComputeRandom(ParticleDesc.vSize.x, ParticleDesc.vSize.y);
        instanceVertices[i].vLifeTime = _float2(gameInstance->ComputeRandom(ParticleDesc.vLifeTime.x, ParticleDesc.vLifeTime.y), 0.f);

        instanceVertices[i].vRight = _float4(fSize, 0.f, 0.f, 0.f);
        instanceVertices[i].vUp = _float4(0.f, fSize, 0.f, 0.f);
        instanceVertices[i].vLook = _float4(0.f, 0.f, fSize, 0.f);

        instanceVertices[i].vTranslation =
        _float4
        (
            gameInstance->ComputeRandom(ParticleDesc.vCenter.x - ParticleDesc.vRange.x * 0.5f, ParticleDesc.vCenter.x + ParticleDesc.vRange.x * 0.5f),
            gameInstance->ComputeRandom(ParticleDesc.vCenter.y - ParticleDesc.vRange.y * 0.5f, ParticleDesc.vCenter.y + ParticleDesc.vRange.y * 0.5f),
            gameInstance->ComputeRandom(ParticleDesc.vCenter.z - ParticleDesc.vRange.z * 0.5f, ParticleDesc.vCenter.z + ParticleDesc.vRange.z * 0.5f),
            1.f
        );

        // m_pInstanceVertices[i].vTranslation = _float4(m_pGameInst->ComputeRandom(-5.f, 5.f), m_pGameInst->ComputeRandom(-5.f, 5.f), m_pGameInst->ComputeRandom(-5.f, 5.f), 1.f);
    }

    ZeroMemory(&instanceInitialDesc, sizeof instanceInitialDesc);
    instanceInitialDesc.pSysMem = instanceVertices.data();

#pragma endregion

    return S_OK;
}

HRESULT VIBufferParticleRect::Initialize(void* pArg)
{
    if (FAILED(__super::Initialize(pArg)))
        return E_FAIL;

    return S_OK;
}

unique_ptr<VIBufferParticleRect> VIBufferParticleRect::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, const PARTICLE_DESC& ParticleDesc)
{
    auto pInstance = make_unique<VIBufferParticleRect>(pDevice, pContext);

    if (FAILED(pInstance->InitializePrototype(ParticleDesc)))
    {
        SHOW_ERROR_MESSAGE("Failed to Created : CVIBufferParticleRect");
        return nullptr;
    }

    return pInstance;
}

unique_ptr<Component> VIBufferParticleRect::Clone(void* pArg)
{
    auto pInstance = CreateComponent<VIBufferParticleRect>(*this);

    if (FAILED(pInstance->Initialize(pArg)))
    {
        SHOW_ERROR_MESSAGE("Failed to Cloned : CVIBufferParticleRect");
        return nullptr;
    }

    return pInstance;
}

VIBufferParticleRect::~VIBufferParticleRect() = default;
