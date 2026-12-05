#include "VIBufferTempWater.h"

VIBufferTempWater::VIBufferTempWater(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    VIBuffer(pDevice, pContext)
{
}

VIBufferTempWater::VIBufferTempWater(const VIBufferTempWater& Prototype)
    :
    VIBuffer(Prototype)
{
    cntX = Prototype.cntX;
    cntZ = Prototype.cntZ;
	numVertices = Prototype.numVertices;
}

HRESULT VIBufferTempWater::InitializePrototype()
{
	// 버텍스 버퍼 개수
	numVertexBuffers = 1;

	const _uint iWidth = 30;
	const _uint iHeight = 30;

	cntX = iWidth;
	cntZ = iHeight;

	_uint triCnt = iWidth * iHeight * 2;

	vertexStride = sizeof(VTX_NORTEX);
	numVertices = (iWidth + 1) * (iHeight + 1);


	indexStride = sizeof(_uint);
	numIndices = triCnt * 3;									// 인덱스 개수
	indexFormat = DXGI_FORMAT_R32_UINT;
	primitiveTopology = D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST;

#pragma region VERTEX_BUFFER
	ZeroMemory(&bufferDesc, sizeof bufferDesc);

	bufferDesc.ByteWidth = vertexStride * numVertices;
	bufferDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	bufferDesc.Usage = D3D11_USAGE_DYNAMIC;					// 용도 : 동적(아임 구이로 수정해야함)
	bufferDesc.StructureByteStride = vertexStride;
	bufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;		// CPU의 접근 방식, 쓰기 가능.
	bufferDesc.MiscFlags = 0;									// 아직 안 씀

	auto pVerticesStorage = make_unique<VTX_NORTEX[]>(numVertices);
	VTX_NORTEX* pVertices = pVerticesStorage.get();
	ZeroMemory(pVertices, sizeof(VTX_NORTEX) * numVertices);

	_uint idx = 0;
	for (_uint i = 0; i < iWidth + 1; ++i)
	{
		for (_uint j = 0; j < iHeight + 1; ++j)
		{
			idx = i * (iHeight + 1) + j;

			pVertices[idx].vPosition = { static_cast<_float>(j), 0.f, static_cast<_float>(i) };
			pVertices[idx].vNormal = _float3(0.f, 1.f, 0.f);
			pVertices[idx].vTexcoord = { static_cast<_float>(j), static_cast<_float>(i) };
		}
	}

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
	bufferDesc.StructureByteStride = 0;
	bufferDesc.CPUAccessFlags = 0;
	bufferDesc.MiscFlags = 0;

	auto pIndicesStorage = make_unique<_uint[]>(numIndices);
	_uint* pIndices = pIndicesStorage.get();
	ZeroMemory(pIndices, sizeof(_uint) * numIndices);

	idx = 0;
	for (_int i = 0; i < iWidth; ++i)
	{
		for (_int j = 0; j < iHeight; ++j)
		{
			_uint v0 = i * (iHeight + 1) + j + (iHeight + 1);
			_uint v1 = v0 + 1;
			_uint v2 = i * (iHeight + 1) + j + 1;
			_uint v3 = i * (iHeight + 1) + j;

			pIndices[idx++] = v0;
			pIndices[idx++] = v1;
			pIndices[idx++] = v2;

			pIndices[idx++] = v0;
			pIndices[idx++] = v2;
			pIndices[idx++] = v3;
		}
	}

	ZeroMemory(&subResourceDesc, sizeof(D3D11_SUBRESOURCE_DATA));
	subResourceDesc.pSysMem = pIndices;

	if (FAILED(__super::CreateBuffer(&ib)))
		return E_FAIL;


#pragma endregion

	return S_OK;
}

HRESULT VIBufferTempWater::Initialize(void* pArg)
{
	return S_OK;
}

HRESULT VIBufferTempWater::ResetVtxCnt(_int iCntX, _int iCntZ)
{
	ResetRef(vb);
	ResetRef(ib);

	// D3D11_MAPPED_SUBRESOURCE mappedData;
	// HRESULT hr = m_pContext->Map(m_pVB, 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedData);
	// for (UINT i = 0; i < mWaves.VertexCount(); ++i)
	// {
	// 	v[i].Pos = mWaves[i];
	// 	v[i].Color = XMFLOAT4(O.Of, O.Of, O.Of, l.Of);
	// }
	// m_pContext->Unmap(mWavesVB, 0);

	const _uint iWidth = iCntX;
	const _uint iHeight = iCntZ;

	cntX = iWidth;
	cntZ = iHeight;

	_uint triCnt = iWidth * iHeight * 2;

	vertexStride = sizeof(VTX_NORTEX);
	numVertices = (iWidth + 1) * (iHeight + 1);

	indexStride = sizeof(_uint);
	numIndices = triCnt * 3;									// 인덱스 개수
	indexFormat = DXGI_FORMAT_R32_UINT;
	primitiveTopology = D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST;

#pragma region VERTEX_BUFFER
	ZeroMemory(&bufferDesc, sizeof bufferDesc);

	bufferDesc.ByteWidth = vertexStride * numVertices;
	bufferDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	bufferDesc.Usage = D3D11_USAGE_DYNAMIC;					// 용도 : 동적(아임 구이로 수정해야함)
	bufferDesc.StructureByteStride = vertexStride;
	bufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;		// CPU의 접근 방식, 쓰기 가능.
	bufferDesc.MiscFlags = 0;									// 아직 안 씀

	auto pVerticesStorage = make_unique<VTX_NORTEX[]>(numVertices);
	VTX_NORTEX* pVertices = pVerticesStorage.get();
	ZeroMemory(pVertices, sizeof(VTX_NORTEX) * numVertices);

	_uint idx = 0;
	for (_uint i = 0; i < iWidth + 1; ++i)
	{
		for (_uint j = 0; j < iHeight + 1; ++j)
		{
			idx = i * (iHeight + 1) + j;

			pVertices[idx].vPosition = { static_cast<_float>(j), 0.f, static_cast<_float>(i) };
			pVertices[idx].vTexcoord = { static_cast<_float>(j), static_cast<_float>(i) };
			pVertices[idx].vNormal = _float3(0.f, 1.f, 0.f);
		}
	}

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
	bufferDesc.StructureByteStride = 0;
	bufferDesc.CPUAccessFlags = 0;
	bufferDesc.MiscFlags = 0;

	auto pIndicesStorage = make_unique<_uint[]>(numIndices);
	_uint* pIndices = pIndicesStorage.get();
	ZeroMemory(pIndices, sizeof(_uint) * numIndices);

	idx = 0;
	for (_uint i = 0; i < iWidth; ++i)
	{
		for (_uint j = 0; j < iHeight; ++j)
		{
			_uint v0 = i * (iHeight + 1) + j + (iHeight + 1);
			_uint v1 = v0 + 1;
			_uint v2 = i * (iHeight + 1) + j + 1;
			_uint v3 = i * (iHeight + 1) + j;

			pIndices[idx++] = v0;
			pIndices[idx++] = v1;
			pIndices[idx++] = v2;

			pIndices[idx++] = v0;
			pIndices[idx++] = v2;
			pIndices[idx++] = v3;
		}
	}


	ZeroMemory(&subResourceDesc, sizeof(D3D11_SUBRESOURCE_DATA));
	subResourceDesc.pSysMem = pIndices;

	if (FAILED(__super::CreateBuffer(&ib)))
		return E_FAIL;


#pragma endregion


	return S_OK;
}

void VIBufferTempWater::UpdateYPos(_float fDT, _float fSP)
{
	// 1. 정점 버퍼를 맵핑 (CPU에서 접근 가능하게 만듬)
	D3D11_MAPPED_SUBRESOURCE mappedResource;
	HRESULT hr = deviceContext->Map(vb.Get(), 0, D3D11_MAP_WRITE_NO_OVERWRITE, 0, &mappedResource);
	if (FAILED(hr))
	{
		// 에러 처리
		return;
	}

	_uint idx = 0;

	// 2. 맵핑된 버퍼의 데이터 포인터 얻기
	VTX_NORTEX* vertices = reinterpret_cast<VTX_NORTEX*>(mappedResource.pData);

	for (_uint i = 0; i < cntZ; ++i)
	{
		for (_uint j = 0; j < cntX; ++j)
		{
			if (i % 3 == 0)
			{
				if (j % 2 == 1)
				{
					idx = i * (cntX + 1) + j;

					if (up)
					{
						vertices[idx].vPosition.y += fDT * fSP;

						if (vertices[idx].vPosition.y >= 0.6f)
							up = false;
					}
					else
					{
						vertices[idx].vPosition.y -= fDT * fSP;
						if (vertices[idx].vPosition.y <= 0.f)
							up = true;
					}
				}
			}
			else if (i % 5 == 0)
			{
				if (j % 2 == 0)
				{
					idx = i * (cntX + 1) + j;

					if (up)
					{
						vertices[idx].vPosition.y += fDT * fSP;

						if (vertices[idx].vPosition.y >= 0.8f)
							up = false;
					}
					else
					{
						vertices[idx].vPosition.y -= fDT * fSP;
						if (vertices[idx].vPosition.y <= 0.f)
							up = true;
					}
				}
			}
		}
	}

	for (_uint i = 0; i < cntZ - 1; ++i)
	{
		for (_uint j = 0; j < cntX - 1; ++j)
		{
			_uint		iIndex = i * cntX + j;
			_uint		iIndices[] = { iIndex + cntX, iIndex + cntX + 1, iIndex + 1, iIndex, };


			_vector		vSrc, vDst, vNormal;

			// 0 1 2 정점에서 (1 - 0), (2 - 1)의 벡터를 구하고 이를 외적한 뒤 정규화한 벡터를 각 정점에 누적한다.
			{
				vSrc = XMLoadFloat3(&vertices[iIndices[1]].vPosition) - XMLoadFloat3(&vertices[iIndices[0]].vPosition);
				vDst = XMLoadFloat3(&vertices[iIndices[2]].vPosition) - XMLoadFloat3(&vertices[iIndices[1]].vPosition);
				vNormal = XMVector3Normalize(XMVector3Cross(vSrc, vDst));

				XMStoreFloat3(&vertices[iIndices[0]].vNormal, XMLoadFloat3(&vertices[iIndices[0]].vNormal) + vNormal);
				XMStoreFloat3(&vertices[iIndices[1]].vNormal, XMLoadFloat3(&vertices[iIndices[1]].vNormal) + vNormal);
				XMStoreFloat3(&vertices[iIndices[2]].vNormal, XMLoadFloat3(&vertices[iIndices[2]].vNormal) + vNormal);
			}

			// 0 2 3 정점에서 (2 - 0), (3 - 2)의 벡터를 구하고 이를 외적한 뒤 정규화한 벡터를 각 정점에 누적한다.
			{
				vSrc = XMLoadFloat3(&vertices[iIndices[2]].vPosition) - XMLoadFloat3(&vertices[iIndices[0]].vPosition);
				vDst = XMLoadFloat3(&vertices[iIndices[3]].vPosition) - XMLoadFloat3(&vertices[iIndices[2]].vPosition);
				vNormal = XMVector3Normalize(XMVector3Cross(vSrc, vDst));

				XMStoreFloat3(&vertices[iIndices[0]].vNormal, XMLoadFloat3(&vertices[iIndices[0]].vNormal) + vNormal);
				XMStoreFloat3(&vertices[iIndices[2]].vNormal, XMLoadFloat3(&vertices[iIndices[2]].vNormal) + vNormal);
				XMStoreFloat3(&vertices[iIndices[3]].vNormal, XMLoadFloat3(&vertices[iIndices[3]].vNormal) + vNormal);
			}
		}
	}

	for (size_t i = 0; i < numVertices; i++)
	{
		XMStoreFloat3(&vertices[i].vNormal, XMVector3Normalize(XMLoadFloat3(&vertices[i].vNormal)));
	}

	deviceContext->Unmap(vb.Get(), 0);
}

unique_ptr<VIBufferTempWater> VIBufferTempWater::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	auto pInstance = make_unique<VIBufferTempWater>(pDevice, pContext);

	if (FAILED(pInstance->InitializePrototype()))
	{
		SHOW_ERROR_MESSAGE("Failed to Created : CVIBuffer_TempWater");
		return nullptr;
	}

	return pInstance;
}

unique_ptr<Component> VIBufferTempWater::Clone(void* pArg)
{
	auto pInstance = CreateComponent<VIBufferTempWater>(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		SHOW_ERROR_MESSAGE("Failed to Cloned : CVIBuffer_TempWater");
		return nullptr;
	}

	return pInstance;
}

VIBufferTempWater::~VIBufferTempWater() = default;
