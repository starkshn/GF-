#include "VIBufferColCube.h"

VIBufferColCube::VIBufferColCube(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:
	VIBuffer(pDevice, pContext)
{
}

VIBufferColCube::VIBufferColCube(const VIBufferColCube& Prototype)
	:
	VIBuffer(Prototype)
{
}

HRESULT VIBufferColCube::InitializePrototype()
{
	// Vertex Buffer 초기화
	{
		numVertexBuffers = 1;
		vertexStride = sizeof(VTX_POSCOLOR);
		numVertices = 4 * 6; // 한 면당 정점의 개수 * 6면

	}

	auto pVerticesStorage = make_unique<VTX_POSCOLOR[]>(numVertices);
	VTX_POSCOLOR* pVertices = pVerticesStorage.get();
	ZeroMemory(pVertices, sizeof(VTX_POSCOLOR) * numVertices);


	// 인덱스 버퍼 초기화
	{
		indexStride = sizeof(_uint);
		numIndices = 6 * 6;
		indexFormat = DXGI_FORMAT_R32_UINT;
		primitiveTopology = D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST;

	}

	auto pIndicesStorage = make_unique<_uint[]>(numIndices);
	_uint* pIndices = pIndicesStorage.get();
	ZeroMemory(pIndices, sizeof(_uint) * numIndices);



	// 앞면 정점
	{
		pVertices[0].vPosition = XMFLOAT3(-0.5f, 0.5f, -0.5f);
		pVertices[0].vColor = XMFLOAT3(0.0f, 1.f, 0.f);

		pVertices[1].vPosition = XMFLOAT3(0.5f, 0.5f, -0.5f);
		pVertices[1].vColor = XMFLOAT3(0.0f, 1.f, 0.f);


		pVertices[2].vPosition = XMFLOAT3(0.5f, -0.5f, -0.5f);
		pVertices[2].vColor = XMFLOAT3(0.0f, 1.f, 0.f);


		pVertices[3].vPosition = XMFLOAT3(-0.5f, -0.5f, -0.5f);
		pVertices[3].vColor = XMFLOAT3(0.0f, 1.f, 0.f);

	}

	// 오른쪽 면 정점
	{
		pVertices[4].vPosition = XMFLOAT3(0.5f, 0.5f, -0.5f);
		pVertices[4].vColor = XMFLOAT3(0.0f, 1.f, 0.f);



		pVertices[5].vPosition = XMFLOAT3(0.5f, 0.5f, 0.5f);
		pVertices[5].vColor = XMFLOAT3(0.0f, 1.f, 0.f);



		pVertices[6].vPosition = XMFLOAT3(0.5f, -0.5f, 0.5f);
		pVertices[6].vColor = XMFLOAT3(0.0f, 1.f, 0.f);



		pVertices[7].vPosition = XMFLOAT3(0.5f, -0.5f, -0.5f);
		pVertices[7].vColor = XMFLOAT3(0.0f, 1.f, 0.f);


	}


	// 뒷 면 정점
	{
		pVertices[8].vPosition = XMFLOAT3(0.5f, 0.5f, 0.5f);
		pVertices[8].vColor = XMFLOAT3(0.0f, 1.f, 0.f);



		pVertices[9].vPosition = XMFLOAT3(-0.5f, 0.5f, 0.5f);
		pVertices[9].vColor = XMFLOAT3(0.0f, 1.f, 0.f);



		pVertices[10].vPosition = XMFLOAT3(-0.5f, -0.5f, 0.5f);
		pVertices[10].vColor = XMFLOAT3(0.0f, 1.f, 0.f);



		pVertices[11].vPosition = XMFLOAT3(0.5f, -0.5f, 0.5f);
		pVertices[11].vColor = XMFLOAT3(0.0f, 1.f, 0.f);

	}


	// 왼쪽 면 정점
	{
		pVertices[12].vPosition = XMFLOAT3(-0.5f, 0.5f, 0.5f);
		pVertices[12].vColor = XMFLOAT3(0.0f, 1.f, 0.f);


		pVertices[13].vPosition = XMFLOAT3(-0.5f, 0.5f, -0.5f);
		pVertices[13].vColor = XMFLOAT3(0.0f, 1.f, 0.f);



		pVertices[14].vPosition = XMFLOAT3(-0.5f, -0.5f, -0.5f);
		pVertices[14].vColor = XMFLOAT3(0.0f, 1.f, 0.f);



		pVertices[15].vPosition = XMFLOAT3(-0.5f, -0.5f, 0.5f);
		pVertices[15].vColor = XMFLOAT3(0.0f, 1.f, 0.f);

	}


	// 위쪽 면 정점
	{
		pVertices[16].vPosition = XMFLOAT3(-0.5f, 0.5f, 0.5f);
		pVertices[16].vColor = XMFLOAT3(0.0f, 1.f, 0.f);



		pVertices[17].vPosition = XMFLOAT3(0.5f, 0.5f, 0.5f);
		pVertices[17].vColor = XMFLOAT3(0.0f, 1.f, 0.f);



		pVertices[18].vPosition = XMFLOAT3(0.5f, 0.5f, -0.5f);
		pVertices[18].vColor = XMFLOAT3(0.0f, 1.f, 0.f);



		pVertices[19].vPosition = XMFLOAT3(-0.5f, 0.5f, -0.5f);
		pVertices[19].vColor = XMFLOAT3(0.0f, 1.f, 0.f);

	}


	// 아랫 면 정점
	{
		pVertices[20].vPosition = XMFLOAT3(-0.5f, -0.5f, -0.5f);
		pVertices[20].vColor = XMFLOAT3(0.0f, 1.f, 0.f);



		pVertices[21].vPosition = XMFLOAT3(0.5f, -0.5f, -0.5f);
		pVertices[21].vColor = XMFLOAT3(0.0f, 1.f, 0.f);



		pVertices[22].vPosition = XMFLOAT3(0.5f, -0.5f, 0.5f);
		pVertices[22].vColor = XMFLOAT3(0.0f, 1.f, 0.f);



		pVertices[23].vPosition = XMFLOAT3(-0.5f, -0.5f, 0.5f);
		pVertices[23].vColor = XMFLOAT3(0.0f, 1.f, 0.f);

	}

	// Create Vertex Buffer
	{

		ZeroMemory(&subResourceDesc, sizeof subResourceDesc);
		subResourceDesc.pSysMem = pVertices;

		ZeroMemory(&bufferDesc, sizeof bufferDesc);
		bufferDesc.ByteWidth = vertexStride * numVertices;
		bufferDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
		bufferDesc.Usage = D3D11_USAGE_DEFAULT;
		bufferDesc.StructureByteStride = vertexStride;
		bufferDesc.CPUAccessFlags = 0;
		bufferDesc.MiscFlags = 0;

		if (FAILED(__super::CreateBuffer(&vb)))
			return E_FAIL;
	}

	// 정면
	pIndices[0] = 0;
	pIndices[1] = 1;
	pIndices[2] = 2;
	pIndices[3] = 0;
	pIndices[4] = 2;
	pIndices[5] = 3;

	// 오른쪽 면
	pIndices[6] = 4;
	pIndices[7] = 5;
	pIndices[8] = 6;
	pIndices[9] = 4;
	pIndices[10] = 6;
	pIndices[11] = 7;

	// 뒷 면
	pIndices[12] = 8;
	pIndices[13] = 9;
	pIndices[14] = 10;
	pIndices[15] = 8;
	pIndices[16] = 10;
	pIndices[17] = 11;

	// 왼쪽 면
	pIndices[18] = 12;
	pIndices[19] = 13;
	pIndices[20] = 14;
	pIndices[21] = 12;
	pIndices[22] = 14;
	pIndices[23] = 15;

	// 아랫 면
	pIndices[24] = 16;
	pIndices[25] = 17;
	pIndices[26] = 18;
	pIndices[27] = 16;
	pIndices[28] = 18;
	pIndices[29] = 19;

	// 왼쪽 면
	pIndices[30] = 20;
	pIndices[31] = 21;
	pIndices[32] = 22;
	pIndices[33] = 20;
	pIndices[34] = 22;
	pIndices[35] = 23;


	// Create Index Buffer
	{
		ZeroMemory(&bufferDesc, sizeof bufferDesc);

		bufferDesc.ByteWidth = indexStride * numIndices;
		bufferDesc.BindFlags = D3D11_BIND_INDEX_BUFFER;
		bufferDesc.Usage = D3D11_USAGE_DEFAULT;
		bufferDesc.StructureByteStride = 0;
		bufferDesc.CPUAccessFlags = 0;
		bufferDesc.MiscFlags = 0;



		ZeroMemory(&subResourceDesc, sizeof(D3D11_SUBRESOURCE_DATA));
		subResourceDesc.pSysMem = pIndices;

		if (FAILED(__super::CreateBuffer(&ib)))
			return E_FAIL;
	}



	return S_OK;
}

HRESULT VIBufferColCube::Initialize(void* pArg)
{
	return S_OK;
}

unique_ptr<VIBufferColCube> VIBufferColCube::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	auto pInstance = make_unique<VIBufferColCube>(pDevice, pContext);

	if (FAILED(pInstance->InitializePrototype()))
	{
		SHOW_ERROR_MESSAGE("Failed to Created : CVIBuffer_ColCube");
		return nullptr;
	}

	return pInstance;
}

unique_ptr<Component> VIBufferColCube::Clone(void* pArg)
{
	auto pInstance = CreateComponent<VIBufferColCube>(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		SHOW_ERROR_MESSAGE("Failed to Cloned : CVIBuffer_ColCube");
		return nullptr;
	}

	return pInstance;
}

VIBufferColCube::~VIBufferColCube() = default;
