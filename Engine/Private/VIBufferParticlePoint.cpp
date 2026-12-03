#include "VIBufferParticlePoint.h"
#include "GameInstance.h"

VIBufferParticlePoint::VIBufferParticlePoint(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    VIBufferParticleInstance(pDevice, pContext)
{
}

VIBufferParticlePoint::VIBufferParticlePoint(const VIBufferParticlePoint& Prototype)
    :
    VIBufferParticleInstance(Prototype)
{
}


HRESULT VIBufferParticlePoint::InitializePrototype(const PARTICLE_DESC& ParticleDesc)
{
    numVertexBuffers = 2;                                // 정점 버퍼의 개수는 2개로 설정한다.
    numInstances = ParticleDesc.iNumInstances;
    vertexStride = sizeof(VTX_POINT);
    numVertices = 1;
    indexStride = sizeof(_ushort);
    numIndices = numInstances;
    indexFormat = DXGI_FORMAT_R16_UINT;
    primitiveTopology = D3D_PRIMITIVE_TOPOLOGY_POINTLIST;

#pragma region VERTEX_BUFFER 생성

    ZeroMemory(&bufferDesc, sizeof bufferDesc);
    
    bufferDesc.ByteWidth = vertexStride * numVertices;
    bufferDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
    bufferDesc.Usage = D3D11_USAGE_DEFAULT;
    bufferDesc.StructureByteStride = vertexStride;
    bufferDesc.CPUAccessFlags = 0;
    bufferDesc.MiscFlags = 0;

    VTX_POINT* pVertices = new VTX_POINT[numVertices];
    ZeroMemory(pVertices, sizeof(VTX_POINT) * numVertices);

    pVertices->vPosition = XMFLOAT3(0.f, 0.f, 0.f);
    pVertices->vSize = XMFLOAT2(1.f, 1.f);

    ZeroMemory(&subResourceDesc, sizeof subResourceDesc);
    subResourceDesc.pSysMem = pVertices;

    if (FAILED(__super::CreateBuffer(&vb)))
        return E_FAIL;

    SafeDeleteArray(pVertices);

#pragma endregion

#pragma region INDEX_BUFFER 생성
    ZeroMemory(&bufferDesc, sizeof bufferDesc);
    bufferDesc.ByteWidth = indexStride * numIndices;
    bufferDesc.BindFlags = D3D11_BIND_INDEX_BUFFER;
    bufferDesc.Usage = D3D11_USAGE_DEFAULT;
    bufferDesc.StructureByteStride = /*m_iIndexStride*/0;
    bufferDesc.CPUAccessFlags = 0;
    bufferDesc.MiscFlags = 0;

    _ushort* pIndices = new _ushort[numIndices];
    ZeroMemory(pIndices, sizeof(_ushort) * numIndices);

    ZeroMemory(&subResourceDesc, sizeof(D3D11_SUBRESOURCE_DATA));
    subResourceDesc.pSysMem = pIndices;

    if (FAILED(__super::CreateBuffer(&ib)))
        return E_FAIL;

    SafeDeleteArray(pIndices);

#pragma endregion

#pragma region INSTANCE_BUFFER 생성
    instanceStride = sizeof(VTX_INSTANCE);
    numIndexPerInstance = 6;
    ZeroMemory(&bufferDesc, sizeof bufferDesc);

    instanceBufferDesc.ByteWidth = instanceStride * numInstances;
    instanceBufferDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
    instanceBufferDesc.Usage = D3D11_USAGE_DYNAMIC;
    instanceBufferDesc.StructureByteStride = instanceStride;
    instanceBufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
    instanceBufferDesc.MiscFlags = 0;

    instanceVertices = new VTX_INSTANCE[numInstances];
    ZeroMemory(instanceVertices, instanceStride * numInstances);

    isLoopParticle = ParticleDesc.bIsLoop;
    speeds = new _float[numInstances];

    pivot = ParticleDesc.vPivot;

    for (_uint i = 0; i < numInstances; i++)
    {
        speeds[i] = gameInstance->ComputeRandom(ParticleDesc.vSpeed.x, ParticleDesc.vSpeed.y);

        _float		fSize = gameInstance->ComputeRandom(ParticleDesc.vSize.x, ParticleDesc.vSize.y);

        instanceVertices[i].vRight = _float4(fSize, 0.f, 0.f, 0.f);
        instanceVertices[i].vUp = _float4(0.f, fSize, 0.f, 0.f);
        instanceVertices[i].vLook = _float4(0.f, 0.f, fSize, 0.f);
        instanceVertices[i].vTranslation =
            _float4(
                gameInstance->ComputeRandom(ParticleDesc.vCenter.x - ParticleDesc.vRange.x * 0.5f, ParticleDesc.vCenter.x + ParticleDesc.vRange.x * 0.5f),
                gameInstance->ComputeRandom(ParticleDesc.vCenter.y - ParticleDesc.vRange.y * 0.5f, ParticleDesc.vCenter.y + ParticleDesc.vRange.y * 0.5f),
                gameInstance->ComputeRandom(ParticleDesc.vCenter.z - ParticleDesc.vRange.z * 0.5f, ParticleDesc.vCenter.z + ParticleDesc.vRange.z * 0.5f),
                1.f);

        instanceVertices[i].vLifeTime = _float2(
            gameInstance->ComputeRandom(ParticleDesc.vLifeTime.x, ParticleDesc.vLifeTime.y),
            0.f
        );
    }

    for (_uint i = 0; i < numInstances; ++i)
    {
        if (maxLifeTime < instanceVertices[i].vLifeTime.x)
            maxLifeTime = instanceVertices[i].vLifeTime.x;
    }

    ZeroMemory(&instanceInitialDesc, sizeof instanceInitialDesc);
    instanceInitialDesc.pSysMem = instanceVertices;
    
#pragma endregion

    return S_OK;
}

HRESULT VIBufferParticlePoint::Initialize(void* pArg)
{
    if (FAILED(__super::Initialize(pArg)))
        return E_FAIL;

    return S_OK;
}

VIBufferParticlePoint* VIBufferParticlePoint::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, const PARTICLE_DESC& ParticleDesc)
{
    VIBufferParticlePoint* pInstance = new VIBufferParticlePoint(pDevice, pContext);

    if (FAILED(pInstance->InitializePrototype(ParticleDesc)))
    {
        SHOW_ERROR_MESSAGE("Failed to Created : CVIBufferParticlePoint");
        SafeRelease(pInstance);
    }

    return pInstance;
}

Component* VIBufferParticlePoint::Clone(void* pArg)
{
    VIBufferParticlePoint* pInstance = new VIBufferParticlePoint(*this);

    if (FAILED(pInstance->Initialize(pArg)))
    {
        SHOW_ERROR_MESSAGE("Failed to Cloned : CVIBufferParticlePoint");
        SafeRelease(pInstance);
    }

    return pInstance;
}

void VIBufferParticlePoint::Free()
{
    __super::Free();
}
