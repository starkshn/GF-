#include "VIBufferLine.h"

VIBufferLine::VIBufferLine(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    VIBuffer(pDevice, pContext)
{
}

VIBufferLine::VIBufferLine(const VIBufferLine& Prototype)
    :
    VIBuffer(Prototype)
{
}

HRESULT VIBufferLine::InitializePrototype()
{
	numVertexBuffers = 1;
	vertexStride = sizeof(VTX_POS);
	numVertices = 2;                 // 정점은 3개

	indexStride = sizeof(_ushort);
	numIndices = 2;						// 0 1 순
	indexFormat = DXGI_FORMAT_R16_UINT;
	primitiveTopology = D3D_PRIMITIVE_TOPOLOGY_LINELIST;


#pragma region VERTEX_BUFFER

	ZeroMemory(&bufferDesc, sizeof bufferDesc);

	bufferDesc.ByteWidth = vertexStride * numVertices;
	bufferDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	bufferDesc.Usage = D3D11_USAGE_DYNAMIC;
	bufferDesc.StructureByteStride = vertexStride;
	bufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
	bufferDesc.MiscFlags = 0;

	auto pVerticesStorage = make_unique<VTX_POS[]>(numVertices);
	VTX_POS* pVertices = pVerticesStorage.get();
	ZeroMemory(pVertices, sizeof(VTX_POS) * numVertices);

	pVertices[0].vPosition.x = 0.f; // 첫 번째 점의 X 좌표
	pVertices[0].vPosition.y = 0.0f;  // 첫 번째 점의 Y 좌표
	pVertices[0].vPosition.z = 0.0f;  // 첫 번째 점의 Z 좌표

	pVertices[1].vPosition.x = 0.f;  // 두 번째 점의 X 좌표
	pVertices[1].vPosition.y = 0.0f;  // 두 번째 점의 Y 좌표
	pVertices[1].vPosition.z = 0.0f;  // 두 번째 점의 Z 좌표

	ZeroMemory(&subResourceDesc, sizeof subResourceDesc);
	subResourceDesc.pSysMem = pVertices;


	if (FAILED(__super::CreateBuffer(&vb)))
		return E_FAIL;


#pragma endregion



#pragma region INDEX_BUFFER

	ZeroMemory(&bufferDesc, sizeof bufferDesc);

	bufferDesc.ByteWidth = indexStride * numIndices;
	bufferDesc.BindFlags = D3D11_BIND_INDEX_BUFFER;
	bufferDesc.Usage = D3D11_USAGE_DEFAULT;
	bufferDesc.StructureByteStride = sizeof(_ushort);
	bufferDesc.CPUAccessFlags = 0;
	bufferDesc.MiscFlags = 0;

	auto pIndicesStorage = make_unique<_ushort[]>(numIndices);
	_ushort* pIndices = pIndicesStorage.get();
	ZeroMemory(pIndices, sizeof(_ushort) * numIndices);

	pIndices[0] = 0;
	pIndices[1] = 1;

	ZeroMemory(&subResourceDesc, sizeof(D3D11_SUBRESOURCE_DATA));
	subResourceDesc.pSysMem = pIndices;

	if (FAILED(__super::CreateBuffer(&ib)))
		return E_FAIL;


#pragma endregion

	return S_OK;
}

HRESULT VIBufferLine::Initialize(void* pArg)
{
	return S_OK;
}

HRESULT VIBufferLine::UpdateLineVertices(const _fvector& vStart, const _fvector& vEnd)
{
	D3D11_MAPPED_SUBRESOURCE mappedResource;
	if (FAILED(deviceContext->Map(vb.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedResource)))
		return E_FAIL;

	_float3 vStartPos, vEndPos;
	XMStoreFloat3(&vStartPos, vStart);
	XMStoreFloat3(&vEndPos, vEnd);

	// 새로운 정점 데이터 설정
	VTX_POS* pVertices = reinterpret_cast<VTX_POS*>(mappedResource.pData);
	pVertices[0].vPosition = vStartPos;
	pVertices[1].vPosition = vEndPos;

	deviceContext->Unmap(vb.Get(), 0);

	return S_OK;
}

unique_ptr<VIBufferLine> VIBufferLine::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	auto pInstance = make_unique<VIBufferLine>(pDevice, pContext);

	if (FAILED(pInstance->InitializePrototype()))
	{
		SHOW_ERROR_MESSAGE("Failed to Created : CVIBufferLine");
		return nullptr;
	}

	return pInstance;
}

unique_ptr<Component> VIBufferLine::Clone(void* pArg)
{
	auto pInstance = CreateComponent<VIBufferLine>(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		SHOW_ERROR_MESSAGE("Failed to Cloned : CVIBufferLine");
		return nullptr;
	}

	return pInstance;
}

VIBufferLine::~VIBufferLine() = default;
