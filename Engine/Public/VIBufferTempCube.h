#pragma once
#include "VIBuffer.h"

namespace Engine
{

class ENGINE_API VIBufferTempCube final : public VIBuffer
{
private:
	VIBufferTempCube(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	VIBufferTempCube(const VIBufferTempCube& Prototype);
	virtual ~VIBufferTempCube() override = default;

public:
	virtual HRESULT						InitializePrototype();
	virtual HRESULT						Initialize(void* pArg) override;

public:
	vector<VTX_NORTEX>&					GetVerticesVector();


private:
	vector<VTX_NORTEX>					vecVertices;

public:
	static			VIBufferTempCube* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual			Component*			Clone(void* pArg) override;
	virtual			void				Free() override;
};

}