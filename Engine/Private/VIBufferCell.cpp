#include "VIBufferCell.h"

VIBufferCell::VIBufferCell(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    : 
    VIBuffer(pDevice, pContext)
{
}

VIBufferCell::VIBufferCell(const VIBufferCell& Prototype)
    :
    VIBuffer(Prototype)
{
}

HRESULT VIBufferCell::InitializePrototype(const _float3* pPoints)
{
    numVertexBuffers = 1;
    vertexStride = sizeof(VTX_POS);
    numVertices = 3;                 // 정점은 3개

    indexStride = sizeof(_ushort);
    numIndices = 4; //  0 1 2 0 순으로 LINESTRIP으로 그릴 것이다.
    indexFormat = DXGI_FORMAT_R16_UINT;
    primitiveTopology = D3D_PRIMITIVE_TOPOLOGY_LINESTRIP;


#pragma region VERTEX_BUFFER	

	ZeroMemory(&bufferDesc, sizeof bufferDesc);

	bufferDesc.ByteWidth = vertexStride * numVertices;
	bufferDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	bufferDesc.Usage = D3D11_USAGE_DEFAULT;
	bufferDesc.StructureByteStride = vertexStride;
	bufferDesc.CPUAccessFlags = 0;
	bufferDesc.MiscFlags = 0;

	VTX_POS* pVertices = new VTX_POS[numVertices];
	ZeroMemory(pVertices, sizeof(VTX_POS) * numVertices);

	for (size_t i = 0; i < numVertices; i++)
		pVertices[i].vPosition = pPoints[i];

	ZeroMemory(&subResourceDesc, sizeof subResourceDesc);
	subResourceDesc.pSysMem = pVertices;


	if (FAILED(__super::CreateBuffer(&vb)))
		return E_FAIL;

	SafeDeleteArray(pVertices);

#pragma endregion



#pragma region INDEX_BUFFER

	ZeroMemory(&bufferDesc, sizeof bufferDesc);

	bufferDesc.ByteWidth = indexStride * numIndices;
	bufferDesc.BindFlags = D3D11_BIND_INDEX_BUFFER;
	bufferDesc.Usage = D3D11_USAGE_DEFAULT;
	bufferDesc.StructureByteStride = /*m_iIndexStride*/0;
	bufferDesc.CPUAccessFlags = 0;
	bufferDesc.MiscFlags = 0;

	_ushort* pIndices = new _ushort[numIndices];
	ZeroMemory(pIndices, sizeof(_ushort) * numIndices);

	pIndices[0] = 0;
	pIndices[1] = 1;
	pIndices[2] = 2;
	pIndices[3] = 0;

	ZeroMemory(&subResourceDesc, sizeof(D3D11_SUBRESOURCE_DATA));
	subResourceDesc.pSysMem = pIndices;

	if (FAILED(__super::CreateBuffer(&ib)))
		return E_FAIL;

	SafeDeleteArray(pIndices);

#pragma endregion

	return S_OK;
}

HRESULT VIBufferCell::Initialize(void* pArg)
{
    return S_OK;
}

VIBufferCell* VIBufferCell::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, const _float3* pPoints)
{
	VIBufferCell* pInstance = new VIBufferCell(pDevice, pContext);

	if (FAILED(pInstance->InitializePrototype(pPoints)))
	{
		SHOW_ERROR_MESSAGE("Failed to Created : CVIBufferCell");
		SafeRelease(pInstance);
	}

	return pInstance;
}

Component* VIBufferCell::Clone(void* pArg)
{
	VIBufferCell* pInstance = new VIBufferCell(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		SHOW_ERROR_MESSAGE("Failed to Cloned : CVIBufferCell");
		SafeRelease(pInstance);
	}

	return pInstance;
}

void VIBufferCell::Free()
{
	__super::Free();
}
