#include "VIBufferParticleInstance.h"
#include "GlobalFuncs.h"

VIBufferParticleInstance::VIBufferParticleInstance(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    VIBuffer(pDevice, pContext)
{

}

VIBufferParticleInstance::VIBufferParticleInstance(const VIBufferParticleInstance& Prototype)
    :
    VIBuffer(Prototype),
    vbInstance(Prototype.vbInstance) /* nullptr이 채워진다 */,
    instanceBufferDesc(Prototype.instanceBufferDesc),
    instanceInitialDesc(Prototype.instanceInitialDesc),
    numInstances(Prototype.numInstances),
    numIndexPerInstance(Prototype.numIndexPerInstance),
    instanceStride(Prototype.instanceStride),
    instanceVertices(Prototype.instanceVertices),
    speeds(Prototype.speeds),
    isLoopParticle(Prototype.isLoopParticle),
    pivot(Prototype.pivot ),
    maxLifeTime(Prototype.maxLifeTime),
    activate(Prototype.activate)
{
    SafeAddRef(vbInstance);
}

HRESULT VIBufferParticleInstance::InitializePrototype()
{
    return S_OK;
}

HRESULT VIBufferParticleInstance::Initialize(void* pArg)
{
    return device->CreateBuffer(&instanceBufferDesc, &instanceInitialDesc, &vbInstance);
}

HRESULT VIBufferParticleInstance::Render()
{
    deviceContext->DrawIndexedInstanced(numIndexPerInstance, numInstances, 0, 0, 0);
    return S_OK;
}

HRESULT VIBufferParticleInstance::BindBufferDesc()
{
    ID3D11Buffer* pVertexBuffers[] = { vb, vbInstance };
    _uint iVertexStrides[] = { vertexStride, instanceStride };
    _uint iOffsets[] = { 0, 0 };
    
    deviceContext->IASetVertexBuffers(0, numVertexBuffers, pVertexBuffers, iVertexStrides, iOffsets);
    deviceContext->IASetIndexBuffer(ib, indexFormat, 0);
    deviceContext->IASetPrimitiveTopology(primitiveTopology);

    return S_OK;
}

void VIBufferParticleInstance::DropParticles(_float fTimeDelta)
{
    D3D11_MAPPED_SUBRESOURCE SubResource;
    
    deviceContext->Map(vbInstance, 0, D3D11_MAP_WRITE_NO_OVERWRITE, 0, &SubResource);

    VTX_INSTANCE* pVertices = static_cast<VTX_INSTANCE*>(SubResource.pData);

    for (_uint i = 0; i < numInstances; ++i)
    {
        pVertices[i].vTranslation.y -= speeds[i] * fTimeDelta;
        pVertices[i].vLifeTime.y += fTimeDelta;
        
        if (pVertices[i].vLifeTime.y >= pVertices[i].vLifeTime.x)
        {
            if (isLoopParticle)
            {
                // 초기값은 이미 담아두고 있기 때문에 바로 대입해준다.
                pVertices[i].vTranslation = instanceVertices[i].vTranslation;
                pVertices[i].vLifeTime.y = 0.f;
            }
        }
    }

    deviceContext->Unmap(vbInstance, 0);
}

void VIBufferParticleInstance::SpreadParticles(_float fTimeDelta)
{
    if (false == IsActivate())
        return;

    D3D11_MAPPED_SUBRESOURCE		SubResource{};

    deviceContext->Map(vbInstance, 0, D3D11_MAP_WRITE_NO_OVERWRITE, 0, &SubResource);

    VTX_INSTANCE* pVertices = static_cast<VTX_INSTANCE*>(SubResource.pData);

    for (size_t i = 0; i < numInstances; i++)
    {
        _vector		vDir = XMLoadFloat4(&pVertices[i].vTranslation) - XMVectorSetW(XMLoadFloat3(&pivot), 1.f);

        XMStoreFloat4(&pVertices[i].vTranslation, XMLoadFloat4(&pVertices[i].vTranslation) + XMVector3Normalize(vDir) * speeds[i] * fTimeDelta);

        pVertices[i].vLifeTime.y += fTimeDelta;

        if (pVertices[i].vLifeTime.y >= pVertices[i].vLifeTime.x)
        {
            if (true == isLoopParticle)
            {
                pVertices[i].vTranslation = instanceVertices[i].vTranslation;
                pVertices[i].vLifeTime.y = 0.f;
            }
            else
            {
                pVertices[i].vLifeTime.y = pVertices[i].vLifeTime.x;
                if (AlmostEqual(pVertices[i].vLifeTime.y, maxLifeTime, 0.01f))
                    DeActivate();
            }
        }
    }

    deviceContext->Unmap(vbInstance, 0);
}

void VIBufferParticleInstance::ReverseSpreadParticles(_float fTimeDelta)
{
    if (false == IsActivate())
        return;

    D3D11_MAPPED_SUBRESOURCE		SubResource{};

    deviceContext->Map(vbInstance, 0, D3D11_MAP_WRITE_NO_OVERWRITE, 0, &SubResource);

    VTX_INSTANCE* pVertices = static_cast<VTX_INSTANCE*>(SubResource.pData);

    for (size_t i = 0; i < numInstances; i++)
    {
        _vector		vDir = XMLoadFloat4(&pVertices[i].vTranslation) - XMVectorSetW(XMLoadFloat3(&pivot), 1.f);

        vDir = -vDir;

        XMStoreFloat4(&pVertices[i].vTranslation, XMLoadFloat4(&pVertices[i].vTranslation) + XMVector3Normalize(vDir) * speeds[i] * fTimeDelta);

        pVertices[i].vLifeTime.y += fTimeDelta;

        if (pVertices[i].vLifeTime.y >= pVertices[i].vLifeTime.x)
        {
            if (true == isLoopParticle)
            {
                pVertices[i].vTranslation = instanceVertices[i].vTranslation;
                pVertices[i].vLifeTime.y = 0.f;
            }
            else
            {
                pVertices[i].vLifeTime.y = pVertices[i].vLifeTime.x;
                if (AlmostEqual(pVertices[i].vLifeTime.y, maxLifeTime, 0.01f))
                    DeActivate();
            }
        }
    }

    deviceContext->Unmap(vbInstance, 0);
}

void VIBufferParticleInstance::ResetParticles()
{
    if (isLoopParticle)
    {
        if (activate)
            activate = false;
        return;
    }

    D3D11_MAPPED_SUBRESOURCE		SubResource{};

    deviceContext->Map(vbInstance, 0, D3D11_MAP_WRITE_NO_OVERWRITE, 0, &SubResource);

    VTX_INSTANCE* pVertices = static_cast<VTX_INSTANCE*>(SubResource.pData);

    for (size_t i = 0; i < numInstances; i++)
    {
        pVertices[i].vTranslation = instanceVertices[i].vTranslation;
        pVertices[i].vLifeTime.y = 0.f;
    }

    deviceContext->Unmap(vbInstance, 0);
}

void VIBufferParticleInstance::Free()
{
    __super::Free();

    // 원본일 때만 삭제한다.
    if (false == isCloned)
    {
        SafeDeleteArray(instanceVertices);
        SafeDeleteArray(speeds);
    }

    SafeRelease(vbInstance);
}
