#pragma once
#include "VIBuffer.h"

namespace Engine
{

	class ENGINE_API VIBufferRect final : public VIBuffer
	{
	public:
		VIBufferRect(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		VIBufferRect(const VIBufferRect& Prototype);
		~VIBufferRect() override;
		static unique_ptr<VIBufferRect>	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		virtual unique_ptr<Component>	Clone(void* pArg) override;
		virtual HRESULT					InitializePrototype() override;
		virtual HRESULT					Initialize(void* pArg) override;
	};

}
