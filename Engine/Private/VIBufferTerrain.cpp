#include "VIBufferTerrain.h"
#include <fstream>
#include "QuadTree.h"
#include "GameInstance.h"

VIBufferTerrain::VIBufferTerrain(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:
	VIBuffer(pDevice, pContext)
{

}

VIBufferTerrain::VIBufferTerrain(const VIBufferTerrain& Prototype)
	:
	VIBuffer(Prototype),
	numVerticesX(Prototype.numVerticesX),
	numVerticesZ(Prototype.numVerticesZ),
	vecVertices(Prototype.vecVertices),
	quadTree(Prototype.quadTree)
{
}

HRESULT VIBufferTerrain::InitializePrototype(const _tchar* pHeightMapFilePath)
{
	// Allow concurrent editor sessions and release the file on every exit path.
	std::ifstream file(pHeightMapFilePath, std::ios::binary);
	BITMAPFILEHEADER fileHeader{};
	BITMAPINFOHEADER infoHeader{};
	if (!file.read(reinterpret_cast<char*>(&fileHeader), sizeof fileHeader) ||
		!file.read(reinterpret_cast<char*>(&infoHeader), sizeof infoHeader) ||
		fileHeader.bfType != 0x4D42 || infoHeader.biBitCount != 32 || infoHeader.biCompression != BI_RGB ||
		infoHeader.biWidth < 2 || infoHeader.biHeight < 2)
		return E_FAIL;

	numVerticesX = infoHeader.biWidth;
	numVerticesZ = infoHeader.biHeight;
	const auto count = static_cast<uint64_t>(numVerticesX) * numVerticesZ;
	if (count > UINT_MAX / sizeof(VTX_NORTEX) || count > UINT_MAX / (6 * sizeof(_uint)))
		return E_FAIL;

	const auto bytes = static_cast<std::streamsize>(count * sizeof(_uint));
	file.seekg(0, std::ios::end);
	if (file.tellg() < static_cast<std::streamoff>(fileHeader.bfOffBits) + bytes)
		return E_FAIL;

	file.seekg(fileHeader.bfOffBits);
	auto pPixels = make_unique<_uint[]>(count);
	if (!file.read(reinterpret_cast<char*>(pPixels.get()), bytes))
		return E_FAIL;

	numVertexBuffers = 1;
	vertexStride = sizeof(VTX_NORTEX);						// 한 정점당 크기
	numVertices = numVerticesX * numVerticesZ;

	// 정점의 개수가 2바이트를 넘어가는 경우 삼중 연산자로 일일히 확인했어야 했는데 그냥 4바이트로 통일 시키겠다. m_iNumVertices >= 65534 ? sizeof(_uint) : sizeof(_ushort)
	indexStride = sizeof(_uint);
	numIndices = (numVerticesX - 1) * (numVerticesZ - 1) * 2/*삼각형 개수*/ * 3/*인덱스 개수*/;
	indexFormat = DXGI_FORMAT_R32_UINT;
	primitiveTopology = D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST;

#pragma region VERTEX_BUFFER

	// vPosition
	// A R G B
	// 00000000 01001100 00000000 00000000
	// 여기서 B가 아닌 A R G중에 비트 연산을 하게 되면 그만 큼 비트 쉬프트 연산을 수행 해주어야 한다. 원하는 값은 0~255 사이의 값이기 때문에.

	// vTexcoord
	// 하나의 텍스쳐에 해당하는 필셀을 찾아서 각 정점의 UV에다가 매핑 시켜도 된다.
	// 다만 이렇게 할 경우 텍스쳐 자체의 화질이 떨어지는 경우 품질이 떨어져 보인다. VS 단계에서 UV에 특정 상수 값을 곱하여 완화 시켜줄 수 있다.

	auto pVerticesStorage = make_unique<VTX_NORTEX[]>(numVertices);
	VTX_NORTEX* pVertices = pVerticesStorage.get();
	ZeroMemory(pVertices, sizeof(VTX_NORTEX) * numVertices);


	vertexPositions = make_shared<vector<_float3>>(numVertices);
    vertexPos = vertexPositions->data();
	ZeroMemory(vertexPos, sizeof(_float3) * numVertices);

	for (_uint i = 0; i < numVerticesZ; i++)
	{
		for (_uint j = 0; j < numVerticesX; j++)
		{
			const static _float fInterpolVal = 10.f;
			_uint idx = i * numVerticesX + j;

			pVertices[idx].vPosition = vertexPos[idx] = _float3(static_cast<_float>(j), (pPixels[idx] & 0x000000ff) / fInterpolVal /*높이값 보정을 위한 값*/, static_cast<_float>(i));
			pVertices[idx].vNormal = _float3(0.f, 0.f, 0.f); // <- 우선 0 0 0으로 채운다.
			pVertices[idx].vTexcoord = _float2(static_cast<_float>(j) / (numVerticesX - 1.f), static_cast<_float>(i) / (numVerticesZ - 1.f));
			// pVertices[idx].vTexcoord = _float2(j, i); // <- 이렇게 해도 AddressU, V가 wrap으로 되어 있다면 아무 상관없다. UV가 1이 넘어가면 다시 0부터 반복되기 때문이다.
		}
	}

#pragma endregion


#pragma region INDEX_BUFFER

	auto pIndicesStorage = make_unique<_uint[]>(numIndices);
	_uint* pIndices = pIndicesStorage.get();
	ZeroMemory(pIndices, sizeof(_uint) * numIndices);

	_uint		iNumIndices = {};


	for (_uint i = 0; i < numVerticesZ - 1; i++)
	{
		for (_uint j = 0; j < numVerticesX - 1; j++)
		{
			_uint		iIndex = i * numVerticesX + j;
			_uint		iIndices[] = { iIndex + numVerticesX, iIndex + numVerticesX + 1, iIndex + 1, iIndex, };

			_vector		vSrc, vDst, vNormal;

			pIndices[iNumIndices++] = iIndices[0];
			pIndices[iNumIndices++] = iIndices[1];
			pIndices[iNumIndices++] = iIndices[2];

			// 0 1 2 정점에서 (1 - 0), (2 - 1)의 벡터를 구하고 이를 외적한 뒤 정규화한 벡터를 각 정점에 누적한다.
			{
				vSrc = XMLoadFloat3(&pVertices[iIndices[1]].vPosition) - XMLoadFloat3(&pVertices[iIndices[0]].vPosition);
				vDst = XMLoadFloat3(&pVertices[iIndices[2]].vPosition) - XMLoadFloat3(&pVertices[iIndices[1]].vPosition);
				vNormal = XMVector3Normalize(XMVector3Cross(vSrc, vDst));

				XMStoreFloat3(&pVertices[iIndices[0]].vNormal, XMLoadFloat3(&pVertices[iIndices[0]].vNormal) + vNormal);
				XMStoreFloat3(&pVertices[iIndices[1]].vNormal, XMLoadFloat3(&pVertices[iIndices[1]].vNormal) + vNormal);
				XMStoreFloat3(&pVertices[iIndices[2]].vNormal, XMLoadFloat3(&pVertices[iIndices[2]].vNormal) + vNormal);
			}

			pIndices[iNumIndices++] = iIndices[0];
			pIndices[iNumIndices++] = iIndices[2];
			pIndices[iNumIndices++] = iIndices[3];

			// 0 2 3 정점에서 (2 - 0), (3 - 2)의 벡터를 구하고 이를 외적한 뒤 정규화한 벡터를 각 정점에 누적한다.
			{
				vSrc = XMLoadFloat3(&pVertices[iIndices[2]].vPosition) - XMLoadFloat3(&pVertices[iIndices[0]].vPosition);
				vDst = XMLoadFloat3(&pVertices[iIndices[3]].vPosition) - XMLoadFloat3(&pVertices[iIndices[2]].vPosition);
				vNormal = XMVector3Normalize(XMVector3Cross(vSrc, vDst));

				XMStoreFloat3(&pVertices[iIndices[0]].vNormal, XMLoadFloat3(&pVertices[iIndices[0]].vNormal) + vNormal);
				XMStoreFloat3(&pVertices[iIndices[2]].vNormal, XMLoadFloat3(&pVertices[iIndices[2]].vNormal) + vNormal);
				XMStoreFloat3(&pVertices[iIndices[3]].vNormal, XMLoadFloat3(&pVertices[iIndices[3]].vNormal) + vNormal);
			}
		}
	}

	// 정규화
	// for (_uint i = 0; i < m_iNumVerticesZ * m_iNumVerticesX; i++)
	// {
	// 	_vector vNorVec = XMLoadFloat3(&pVertices[i].vNormal);
	// 	vNorVec = XMVector3Normalize(vNorVec);
	// 	XMStoreFloat3(&pVertices[i].vNormal, vNorVec);
	// }

	for (size_t i = 0; i < numVertices; i++)
	{
		XMStoreFloat3(&pVertices[i].vNormal, XMVector3Normalize(XMLoadFloat3(&pVertices[i].vNormal)));

		vecVertices.push_back(pVertices[i]);
	}

#pragma endregion


	// Create Vertex Buffer
	{
		ZeroMemory(&bufferDesc, sizeof bufferDesc);

		bufferDesc.ByteWidth = vertexStride * numVertices;
		bufferDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
		bufferDesc.Usage = D3D11_USAGE_DEFAULT;
		bufferDesc.StructureByteStride = vertexStride;
		bufferDesc.CPUAccessFlags = 0;
		bufferDesc.MiscFlags = 0;

		ZeroMemory(&subResourceDesc, sizeof subResourceDesc);
		subResourceDesc.pSysMem = pVertices;

		if (FAILED(__super::CreateBuffer(&vb)))
			return E_FAIL;
	}

	// Create Index Buffer
	{
		ZeroMemory(&bufferDesc, sizeof bufferDesc);

		/* 정점버퍼를 몇 바이트 할당할까요? */
		bufferDesc.ByteWidth = indexStride * numIndices;
		bufferDesc.BindFlags = D3D11_BIND_INDEX_BUFFER;
		bufferDesc.Usage = D3D11_USAGE_DYNAMIC;
		bufferDesc.StructureByteStride = /*m_iIndexStride*/0;
		bufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
		bufferDesc.MiscFlags = 0;

		ZeroMemory(&subResourceDesc, sizeof(D3D11_SUBRESOURCE_DATA));
		subResourceDesc.pSysMem = pIndices;

		if (FAILED(__super::CreateBuffer(&ib)))
			return E_FAIL;
	}




	quadTree = QuadTree::Create(numVerticesX * numVerticesZ - numVerticesX, numVerticesX * numVerticesZ - 1, numVerticesX - 1, 0);
	if (nullptr == quadTree)
		return E_FAIL;


	quadTree->MakeNeighbors();

	return S_OK;
}

HRESULT VIBufferTerrain::Initialize(void* pArg)
{
	return S_OK;
}

void VIBufferTerrain::Culling(_fmatrix WorldMatrix)
{
	/* 절두체는 지형 버퍼의 로컬스페이스로 변환되었다. */
	gameInstance->TransformFrustumToLocalSpace(WorldMatrix);

	D3D11_MAPPED_SUBRESOURCE		SubResource = {};

	deviceContext->Map(ib.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &SubResource);

	_uint* pIndices = static_cast<_uint*>(SubResource.pData);

	_uint		iNumIndices = {};

	quadTree->Culling(vertexPos, pIndices, &iNumIndices, XMMatrixInverse(nullptr, WorldMatrix));

	/*for (size_t i = 0; i < m_iNumVerticesZ - 1; i++)
	{
		for (size_t j = 0; j < m_iNumVerticesX - 1; j++)
		{
			_uint		iIndex = i * m_iNumVerticesX + j;

			_uint		iIndices[] = {
				iIndex + m_iNumVerticesX,
				iIndex + m_iNumVerticesX + 1,
				iIndex + 1,
				iIndex,
			};

			_bool		isIn[4] = {
				m_pGameInstance->isIn_Frustum_InLocalSpace(XMLoadFloat3(&m_pVertexPositions[iIndices[0]])),
				m_pGameInstance->isIn_Frustum_InLocalSpace(XMLoadFloat3(&m_pVertexPositions[iIndices[1]])),
				m_pGameInstance->isIn_Frustum_InLocalSpace(XMLoadFloat3(&m_pVertexPositions[iIndices[2]])),
				m_pGameInstance->isIn_Frustum_InLocalSpace(XMLoadFloat3(&m_pVertexPositions[iIndices[3]]))
			};

			if (true == isIn[0] &&
				true == isIn[1] &&
				true == isIn[2])
			{
				pIndices[iNumIndices++] = iIndices[0];
				pIndices[iNumIndices++] = iIndices[1];
				pIndices[iNumIndices++] = iIndices[2];
			}

			if (true == isIn[0] &&
				true == isIn[2] &&
				true == isIn[3])
			{
				pIndices[iNumIndices++] = iIndices[0];
				pIndices[iNumIndices++] = iIndices[2];
				pIndices[iNumIndices++] = iIndices[3];
			}
		}
	}
*/
	numIndices = iNumIndices;

	deviceContext->Unmap(ib.Get(), 0);
}

const vector<VTX_NORTEX>& VIBufferTerrain::GetVerticesVector()
{
	return vecVertices;
}

unique_ptr<VIBufferTerrain> VIBufferTerrain::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, const _tchar* pHeightMapFilePath)
{
	auto pInstance = make_unique<VIBufferTerrain>(pDevice, pContext);

	if (FAILED(pInstance->InitializePrototype(pHeightMapFilePath)))
	{
		SHOW_ERROR_MESSAGE("Failed to Created : CVIBuffer_Terrain");
		return nullptr;
	}

	return pInstance;
}

unique_ptr<Component> VIBufferTerrain::Clone(void* pArg)
{
	auto pInstance = CreateComponent<VIBufferTerrain>(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		SHOW_ERROR_MESSAGE("Failed to Cloned : CVIBuffer_Terrain");
		return nullptr;
	}

	return pInstance;
}

VIBufferTerrain::~VIBufferTerrain() = default;
