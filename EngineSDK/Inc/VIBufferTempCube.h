#pragma once
#include "VIBuffer.h"

namespace Engine
{

	class ENGINE_API VIBufferTempCube final : public VIBuffer
	{
	public:
		VIBufferTempCube(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		VIBufferTempCube(const VIBufferTempCube& Prototype);

	public:
		virtual HRESULT						InitializePrototype();
		virtual HRESULT						Initialize(void* pArg) override;

	public:
		vector<VTX_NORTEX>&					GetVerticesVector();


	private:
		vector<VTX_NORTEX>					vecVertices;

	public:
		static unique_ptr<VIBufferTempCube>	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		virtual unique_ptr<Component>		Clone(void* pArg) override;
		~VIBufferTempCube() override;
	};

}