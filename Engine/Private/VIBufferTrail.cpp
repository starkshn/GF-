#include "VIBufferTrail.h"
#include "GlobalFuncs.h"

VIBufferTrail::VIBufferTrail(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:
	VIBuffer(pDevice, pContext)
{
}

VIBufferTrail::VIBufferTrail(const VIBufferTrail& Prototype)
	:
	VIBuffer(Prototype)
{
}

HRESULT VIBufferTrail::InitializePrototype()
{
	return S_OK;
}

HRESULT VIBufferTrail::Initialize(void* pArg)
{
	// pArg로 받은 TRAIL_DESC 구조체를 pDesc로 캐스팅하여 사용
	TRAIL_DESC* pDesc = static_cast<TRAIL_DESC*>(pArg);

	trailLength = pDesc->fTrailLength; // 트레일 전체 길이
	numMaxVertices = pDesc->iNumMaxVertices; // 트래일 버퍼의 최대 정점 개수
	offset = pDesc->fOffset; // 정점간 간격(위 아래로의 간격을 의미합니다.
	lifeTime = pDesc->fLifeTime; // 트레일 버퍼의 정점 지속 시간

	if (0.f == pDesc->vLocalHigh.x && 0.f == pDesc->vLocalHigh.y && 0.f == pDesc->vLocalHigh.z)
		localTrailHigh = localTrailHigh;

	if (0.f == pDesc->vLocalLow.x && 0.f == pDesc->vLocalLow.y && 0.f == pDesc->vLocalLow.z)
		localTrailLow = localTrailLow;

	numVertexBuffers = 1;
	vertexStride = sizeof(VTX_POSTEX_TIME);
	numVertices = numMaxVertices;
	indexStride = sizeof(_ushort);

	// m_iNumIndices는 인덱스 개수를 의미한다.
	// (m_iNumVertices / 2 - 1) : 한 줄에 있는 사각형 개수
	// * 2 : 각 사각형은 두개의 삼각형으로 구성되기 때문에 곱하기 2
	// * 3 : 삼각형 하나당 3개의 인덱스가 필요하기 때문에 곱하기 3
	//
	// ex) 최대 정점의 개수가 10개인 경우 3 * 2 * (10 / 2 - 1) => 24
	// . . . . .
	// . . . . .
	numIndices = 3 * 2 * (numVertices / 2 - 1);
	indexFormat = DXGI_FORMAT_R16_UINT;
	primitiveTopology = D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST;

#pragma region "VERTEX_BUFFER 생성"
	ZeroMemory(&bufferDesc, sizeof bufferDesc);

	/* 정점버퍼를 몇 바이트 할당할까요? */
	bufferDesc.ByteWidth = vertexStride * numVertices;
	bufferDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	bufferDesc.Usage = D3D11_USAGE_DYNAMIC;
	bufferDesc.StructureByteStride = vertexStride;
	bufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
	bufferDesc.MiscFlags = 0;

	auto pVerticesStorage = make_unique<VTX_POSTEX_TIME[]>(numVertices);
	VTX_POSTEX_TIME* pVertices = pVerticesStorage.get();
	ZeroMemory(pVertices, sizeof(VTX_POSTEX_TIME) * numVertices);
	ZeroMemory(&subResourceDesc, sizeof subResourceDesc);
	subResourceDesc.pSysMem = pVertices;
	if (FAILED(__super::CreateBuffer(&(this->vb))))
		return E_FAIL;
#pragma endregion

#pragma region "INDEX_BUFFER 생성"
	ZeroMemory(&bufferDesc, sizeof bufferDesc);
	bufferDesc.ByteWidth = indexStride * numIndices;
	bufferDesc.BindFlags = D3D11_BIND_INDEX_BUFFER;
	bufferDesc.Usage = D3D11_USAGE_DEFAULT;
	bufferDesc.StructureByteStride = /*m_iIndexStride*/0;
	bufferDesc.CPUAccessFlags = 0;
	bufferDesc.MiscFlags = 0;

	auto pIndicesStorage = make_unique<_ushort[]>(numIndices);
	_ushort* pIndices = pIndicesStorage.get();
	ZeroMemory(pIndices, sizeof(_ushort) * numIndices);

	_uint iNowVertexIndex = 0;

	// 삼각형 개수 계산
	_uint iNumTriCnt = numIndices / 3;

	// 4개의 정점마다 두개의 삼각형을 만들어 사각형을 생성한다.
	for (_uint i = 0; i < iNumTriCnt; i += 2)
	{
		pIndices[iNowVertexIndex++] = i;		// 현재 프레임 윗 부분
		pIndices[iNowVertexIndex++] = i + 2;	// 이전 프레임 윗 부분
		pIndices[iNowVertexIndex++] = i + 3;	// 이전 프레임 아랫부분

		pIndices[iNowVertexIndex++] = i;		// 현재 프레임 윗 부분
		pIndices[iNowVertexIndex++] = i + 3;	// 이전 프레임 아랫 부분
		pIndices[iNowVertexIndex++] = i + 1;	// 현재 프레임 아랫 부분
	}

	ZeroMemory(&subResourceDesc, sizeof(D3D11_SUBRESOURCE_DATA));
	subResourceDesc.pSysMem = pIndices;

	if (FAILED(__super::CreateBuffer(&(this->ib))))
		return E_FAIL;
#pragma endregion


	trailVertices.resize(numMaxVertices);
	return S_OK;
}

// 정점을 월드 상에 생성하는 함수.
void VIBufferTrail::AddVertices(_fmatrix WorldMatrix, _float fTimeDelta)
{
	// m_TrailVertices 사이즈 + 2가 더 크면 2개 빼낸다.
	// 오래된 정점 두개를 뺀다.
	if (numMaxVertices < trailVertices.size() + 2)
	{
		trailVertices.pop_back();
		trailVertices.pop_back();
	}

	// { 0.0f,  0.5f, 0.f };
	// { 0.0f, -0.5f, 0.f };
	// 로컬 좌표계
	_float fHighY = localTrailHigh.y * offset;
	_float fLowY = localTrailLow.y * offset;
	_vector vLocalTrailHigh = XMVectorSet(localTrailHigh.x, fHighY, localTrailHigh.z, 1.f);
	_vector vLocalTrailLow  = XMVectorSet(localTrailLow.x, fLowY, localTrailLow.z, 1.f);

	// 새로운 정점 생성.
	VTX_POSTEX_TIME VtxTrailHigh = {}, VtxTrailLow = {};
	_vector vVtxTrailHighPos = {}, vVtxTrailLowPos = {};

	// 로컬 좌표계에서 월드 좌표계로 변환한다.
	vVtxTrailHighPos = XMVector3TransformCoord(vLocalTrailHigh, WorldMatrix);
	vVtxTrailLowPos = XMVector3TransformCoord(vLocalTrailLow, WorldMatrix);

	// LifeTime.x 에 Max를 y에 현재 시간을 저장한다.
	VtxTrailHigh.fLifeTime.x = lifeTime;
	VtxTrailLow.fLifeTime.x = lifeTime;
	VtxTrailHigh.fLifeTime.y = 0.f;
	VtxTrailLow.fLifeTime.y = 0.f;

	// 월드상의 위치를 저장한다.
	XMStoreFloat3(&VtxTrailHigh.vPosition, vVtxTrailHighPos);
	XMStoreFloat3(&VtxTrailLow.vPosition, vVtxTrailLowPos);

	// 트레일 버퍼에 새로운 정점들을 추가.
	trailVertices.push_front(VtxTrailHigh);
	trailVertices.push_front(VtxTrailLow);

	// 현재 사용중인 개수를 2개 누적시킨다.
	usingCnt += 2;
	usingCnt = min(usingCnt, numMaxVertices);

	D3D11_MAPPED_SUBRESOURCE SubResource;
	deviceContext->Map(vb.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &SubResource);

	// Map, UnMap을 통해 정점의 위치를 변경한다.
	_float fAccDist = 0.f;
	VTX_POSTEX_TIME* pVertices = (VTX_POSTEX_TIME*)SubResource.pData;
	for (_uint i = 0; i < usingCnt; i += 2)
	{
		pVertices[i].vPosition = trailVertices[i].vPosition;
		pVertices[i + 1].vPosition = trailVertices[i + 1].vPosition;

		// x 값
		pVertices[i].fLifeTime.x = trailVertices[i].fLifeTime.x;
		pVertices[i + 1].fLifeTime.x = trailVertices[i + 1].fLifeTime.x;

		// y 값
		pVertices[i].fLifeTime.y = trailVertices[i].fLifeTime.y;
		pVertices[i + 1].fLifeTime.y = trailVertices[i + 1].fLifeTime.y;

		if (pVertices[i].fLifeTime.y >= pVertices[i].fLifeTime.x)
			pVertices[i].fLifeTime.y = 0.f;

		if (pVertices[i + 1].fLifeTime.y >= pVertices[i + 1].fLifeTime.x)
			pVertices[i + 1].fLifeTime.y = 0.f;

		// UV 좌표 설정
		_float fTot = (_float)(usingCnt / 2 - 1); // 전체 사각형의 개수 (정점 쌍)
		_float fRatio = ((i / 2) / fTot);            // 현재 사각형의 비율 (0 ~ 1)

		pVertices[i].vTexcoord = { fRatio, 0.0f };     // 상단 (U, V)
		pVertices[i + 1].vTexcoord = { fRatio, 1.0f }; // 하단 (U, V)
	}

	deviceContext->Unmap(vb.Get(), 0);

	// m_TrailVertices의 정점이 4개라면 Indices는 6개이다.
	// m_iNumIndices = 3 * 2 * (m_TrailVertices.size() / 2 - 1);

	numIndices = 3 * 2 * (usingCnt / 2 - 1);

	for (_int i = 0; i < usingCnt; ++i)
		trailVertices[i].fLifeTime.y += fTimeDelta;
}

void VIBufferTrail::SetLocalPositions(const _float3& high, const _float3& low)
{
	// Positions use the same coordinates returned by GetLocalHigh/LowPosition.
	// Their Y values already include the original offset.
	localTrailHigh = high;
	localTrailLow = low;
	offset = 1.f;
}

void VIBufferTrail::ResetTrailBuffers()
{
	for (_uint i = 0; i < usingCnt; i++)
		trailVertices[i].fLifeTime.y = 0.f;

	usingCnt = 0;
}

unique_ptr<VIBufferTrail> VIBufferTrail::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	auto pInstance = make_unique<VIBufferTrail>(pDevice, pContext);

	if (FAILED(pInstance->InitializePrototype()))
	{
		SHOW_ERROR_MESSAGE("Failed to Created : CVIBufferTrail");
		return nullptr;
	}

	return pInstance;
}

unique_ptr<Component> VIBufferTrail::Clone(void* pArg)
{
	auto pInstance = CreateComponent<VIBufferTrail>(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		SHOW_ERROR_MESSAGE("Failed to Cloned : CVIBufferTrail");
		return nullptr;
	}

	return pInstance;
}

VIBufferTrail::~VIBufferTrail() = default;
