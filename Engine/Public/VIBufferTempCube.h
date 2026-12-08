#pragma once
#include "VIBuffer.h"

namespace Engine
{

	class ENGINE_API VIBufferTempCube final : public VIBuffer
	{
	public:
		VIBufferTempCube(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		VIBufferTempCube(const VIBufferTempCube& Prototype);
		~VIBufferTempCube() override;
		static unique_ptr<VIBufferTempCube>	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		virtual unique_ptr<Component>		Clone(void* pArg) override;
		virtual HRESULT						InitializePrototype();
		virtual HRESULT						Initialize(void* pArg) override;
		vector<VTX_NORTEX>&					GetVerticesVector();

	private:
		vector<VTX_NORTEX>					vecVertices;
	};

}
