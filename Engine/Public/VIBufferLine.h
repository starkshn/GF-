#pragma once
#include "VIBuffer.h"


namespace Engine
{

	class VIBufferLine final : public VIBuffer
	{
	public:
		VIBufferLine(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		VIBufferLine(const VIBufferLine& Prototype);

	public:
		virtual HRESULT					InitializePrototype();
		virtual HRESULT					Initialize(void* pArg) override;

	public:
		HRESULT							UpdateLineVertices(const _fvector& vStart, const _fvector& vEnd);

	public:
		void							SetStartEnd(_fvector vStart, _fvector vEnd)
		{
			XMStoreFloat3(&start, vStart);
			XMStoreFloat3(&end, vEnd);

			D3D11_MAPPED_SUBRESOURCE mappedResource;
			deviceContext->Map(vb.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedResource);

			// 새로운 정점 데이터 설정
			VTX_POS* pVertices = reinterpret_cast<VTX_POS*>(mappedResource.pData);
			pVertices[0].vPosition = start;
			pVertices[1].vPosition = end;

			deviceContext->Unmap(vb.Get(), 0);
		}

	private:
		_float3							start;
		_float3							end;

	public:
		static unique_ptr<VIBufferLine>	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		virtual unique_ptr<Component>	Clone(void* pArg) override;
		~VIBufferLine() override;
	};

}