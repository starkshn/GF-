#pragma once
#include "VIBuffer.h"

namespace Engine
{

	class VIBufferCell final : public VIBuffer
	{
	public:
		VIBufferCell(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		VIBufferCell(const VIBufferCell& Prototype);

	public:
		virtual HRESULT					InitializePrototype(const _float3* pPoints);
		virtual HRESULT					Initialize(void* pArg) override;

	public:
		static unique_ptr<VIBufferCell>	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, const _float3* pPoints);
		virtual unique_ptr<Component>	Clone(void* pArg) override;
		~VIBufferCell() override;
	};

}