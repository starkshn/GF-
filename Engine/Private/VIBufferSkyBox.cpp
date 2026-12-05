#include "VIBufferSkyBox.h"

VIBufferSkyBox::VIBufferSkyBox(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    VIBuffer(pDevice, pContext)
{
}

VIBufferSkyBox::VIBufferSkyBox(const VIBufferSkyBox& Prototype)
    :
    VIBuffer(Prototype)
{
}

HRESULT VIBufferSkyBox::InitializePrototype()
{
    numVertexBuffers = 1;

    vertexStride = sizeof(VTXCUBE);
    numVertices = 8;

    indexStride = sizeof(_ushort);
    numIndices = 36;
    indexFormat = DXGI_FORMAT_R16_UINT;
    primitiveTopology = D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST;

#pragma region VERTEX_BUFFER
	ZeroMemory(&bufferDesc, sizeof bufferDesc);

	/* 정점버퍼를 몇 바이트 할당할까요? */
	bufferDesc.ByteWidth = vertexStride * numVertices;
	bufferDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	bufferDesc.Usage = D3D11_USAGE_DEFAULT;
	bufferDesc.StructureByteStride = vertexStride;
	bufferDesc.CPUAccessFlags = 0;
	bufferDesc.MiscFlags = 0;

	auto pVerticesStorage = make_unique<VTXCUBE[]>(numVertices);
	VTXCUBE* pVertices = pVerticesStorage.get();
	ZeroMemory(pVertices, sizeof(VTXCUBE) * numVertices);

	pVertices[0].vPosition = XMFLOAT3(-0.5f, 0.5f, -0.5f);
	pVertices[0].vTexcoord = pVertices[0].vPosition;

	pVertices[1].vPosition = XMFLOAT3(0.5f, 0.5f, -0.5f);
	pVertices[1].vTexcoord = pVertices[1].vPosition;

	pVertices[2].vPosition = XMFLOAT3(0.5f, -0.5f, -0.5f);
	pVertices[2].vTexcoord = pVertices[2].vPosition;

	pVertices[3].vPosition = XMFLOAT3(-0.5f, -0.5f, -0.5f);
	pVertices[3].vTexcoord = pVertices[3].vPosition;

	pVertices[4].vPosition = XMFLOAT3(-0.5f, 0.5f, 0.5f);
	pVertices[4].vTexcoord = pVertices[4].vPosition;

	pVertices[5].vPosition = XMFLOAT3(0.5f, 0.5f, 0.5f);
	pVertices[5].vTexcoord = pVertices[5].vPosition;

	pVertices[6].vPosition = XMFLOAT3(0.5f, -0.5f, 0.5f);
	pVertices[6].vTexcoord = pVertices[6].vPosition;

	pVertices[7].vPosition = XMFLOAT3(-0.5f, -0.5f, 0.5f);
	pVertices[7].vTexcoord = pVertices[7].vPosition;

	ZeroMemory(&subResourceDesc, sizeof subResourceDesc);
	subResourceDesc.pSysMem = pVertices;


	if (FAILED(__super::CreateBuffer(&vb)))
		return E_FAIL;


#pragma endregion

#pragma region INDEX_BUFFER
	ZeroMemory(&bufferDesc, sizeof bufferDesc);

	/* 정점버퍼를 몇 바이트 할당할까요? */
	bufferDesc.ByteWidth = indexStride * numIndices;
	bufferDesc.BindFlags = D3D11_BIND_INDEX_BUFFER;
	bufferDesc.Usage = D3D11_USAGE_DEFAULT;
	bufferDesc.StructureByteStride = /*m_iIndexStride*/0;
	bufferDesc.CPUAccessFlags = 0;
	bufferDesc.MiscFlags = 0;

	auto pIndicesStorage = make_unique<_ushort[]>(numIndices);
	_ushort* pIndices = pIndicesStorage.get();
	ZeroMemory(pIndices, sizeof(_ushort) * numIndices);

	/* +x */
	pIndices[0] = 1; pIndices[1] = 5; pIndices[2] = 6;
	pIndices[3] = 1; pIndices[4] = 6; pIndices[5] = 2;

	/* -x */
	pIndices[6] = 4; pIndices[7] = 0; pIndices[8] = 3;
	pIndices[9] = 4; pIndices[10] = 3; pIndices[11] = 7;

	/* +y */
	pIndices[12] = 4; pIndices[13] = 5; pIndices[14] = 1;
	pIndices[15] = 4; pIndices[16] = 1; pIndices[17] = 0;

	/* -y */
	pIndices[18] = 3; pIndices[19] = 2; pIndices[20] = 6;
	pIndices[21] = 3; pIndices[22] = 6; pIndices[23] = 7;

	/* +z */
	pIndices[24] = 5; pIndices[25] = 4; pIndices[26] = 7;
	pIndices[27] = 5; pIndices[28] = 7; pIndices[29] = 6;

	/* -z */
	pIndices[30] = 0; pIndices[31] = 1; pIndices[32] = 2;
	pIndices[33] = 0; pIndices[34] = 2; pIndices[35] = 3;

	ZeroMemory(&subResourceDesc, sizeof(D3D11_SUBRESOURCE_DATA));
	subResourceDesc.pSysMem = pIndices;

	if (FAILED(__super::CreateBuffer(&ib)))
		return E_FAIL;


#pragma endregion

	return S_OK;
}

HRESULT VIBufferSkyBox::Initialize(void* pArg)
{
    return S_OK;
}

unique_ptr<VIBufferSkyBox> VIBufferSkyBox::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
    auto pInstance = make_unique<VIBufferSkyBox>(pDevice, pContext);

    if (FAILED(pInstance->InitializePrototype()))
    {
        SHOW_ERROR_MESSAGE("Failed to Created : CVIBufferSkyBox");
        return nullptr;
    }

    return pInstance;
}

unique_ptr<Component> VIBufferSkyBox::Clone(void* pArg)
{
    auto pInstance = CreateComponent<VIBufferSkyBox>(*this);

    if (FAILED(pInstance->Initialize(pArg)))
    {
        SHOW_ERROR_MESSAGE("Failed to Cloned : CVIBufferSkyBox");
        return nullptr;
    }

    return pInstance;
}

VIBufferSkyBox::~VIBufferSkyBox() = default;
