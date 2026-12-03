#pragma once
#include "VIBuffer.h"


namespace Engine
{

class ENGINE_API VIBufferColCube final : public VIBuffer
{
private:
	VIBufferColCube(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	VIBufferColCube(const VIBufferColCube& Prototype);
	virtual ~VIBufferColCube() override = default;

public:
	virtual HRESULT						InitializePrototype() override;
	virtual HRESULT						Initialize(void* pArg) override;

public:
	static			VIBufferColCube*	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual			Component*			Clone(void* pArg) override;
	virtual			void				Free() override;
};

}