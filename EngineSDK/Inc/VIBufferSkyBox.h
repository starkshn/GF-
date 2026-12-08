#pragma once
#include "VIBuffer.h"

namespace Engine
{

	class ENGINE_API VIBufferSkyBox final : public VIBuffer
	{
	public:
		VIBufferSkyBox(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		VIBufferSkyBox(const VIBufferSkyBox& Prototype);
		~VIBufferSkyBox() override;
		static unique_ptr<VIBufferSkyBox>	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		virtual unique_ptr<Component>		Clone(void* pArg) override;
		virtual HRESULT						InitializePrototype();
		virtual HRESULT						Initialize(void* pArg);
	};

}
