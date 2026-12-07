#pragma once
#include "VIBuffer.h"


namespace Engine
{

	class ENGINE_API VIBufferColCube final : public VIBuffer
	{
	public:
		VIBufferColCube(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		VIBufferColCube(const VIBufferColCube& Prototype);

	public:
		virtual HRESULT						InitializePrototype() override;
		virtual HRESULT						Initialize(void* pArg) override;

	public:
		static unique_ptr<VIBufferColCube>	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		virtual unique_ptr<Component>		Clone(void* pArg) override;
		~VIBufferColCube() override;
	};

}