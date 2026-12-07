#pragma once
#include "Component.h"

// 정점 -> 폴리곤 -> 메쉬
// 여러 메쉬(사각형, 지형, 큐브)를 그려내기 위한 컴포넌트의 부모 클래슨
// 메쉬를 구성하기 위해서는 정점, 인덱스가 필요하고 이를 저장한다.

namespace Engine
{

	class ENGINE_API VIBuffer abstract : public Component
	{
	protected:
		// 외부에서 CVIBuffer의 생성을 막기 위해서 protected로 설정함.
		VIBuffer(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		VIBuffer(const VIBuffer& Prototype);

	public:
		virtual HRESULT					InitializePrototype() override;
		virtual HRESULT					Initialize(void* pArg) override;
		virtual HRESULT					Render();

	public:
		HRESULT							BindBufferDesc();

	protected:
		ComPtr<ID3D11Buffer>			vb;			// 정점 버퍼
		ComPtr<ID3D11Buffer>			ib;			// 인덱스 버퍼

	protected:
		D3D11_BUFFER_DESC				bufferDesc;				// 버퍼 디스크립션
		D3D11_SUBRESOURCE_DATA			subResourceDesc;			// 서브리소스 디스크립션

	protected:
		_uint							vertexStride = 0;		// 정점 하나의 크기
		_uint							numVertices = 0;			// 정점 개수
		_uint							numVertexBuffers = 0;	// 정점 버퍼 개수

		_uint							indexStride = 0;			// 인덱스 버퍼 크기
		_uint							numIndices = 0;			// 인덱스 버퍼 개수
		DXGI_FORMAT						indexFormat = {};		// 인덱스 버퍼 포맷
		D3D11_PRIMITIVE_TOPOLOGY		primitiveTopology = {};	// 인덱스 버퍼 그릴 포맷?

		// 쿼드 트리 수업하면서 추가함 241211
	protected:
		shared_ptr<vector<_float3>>		vertexPositions;
		_float3*						vertexPos = nullptr;;

	protected:
		// 결과물로 ppOut에 받아주도록 하겠다.
		HRESULT							CreateBuffer(ID3D11Buffer** ppOut);

	public:
		virtual unique_ptr<Component>	Clone(void* pArg) abstract;
		~VIBuffer() override;
	};

}