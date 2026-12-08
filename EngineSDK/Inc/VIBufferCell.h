#pragma once
#include "VIBuffer.h"

namespace Engine
{

	class VIBufferCell final : public VIBuffer
	{
	public:
		VIBufferCell(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		VIBufferCell(const VIBufferCell& Prototype);
		~VIBufferCell() override;
		static unique_ptr<VIBufferCell>	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, const _float3* pPoints);
		virtual unique_ptr<Component>	Clone(void* pArg) override;
		virtual HRESULT					InitializePrototype(const _float3* pPoints);
		virtual HRESULT					Initialize(void* pArg) override;
	};

}
