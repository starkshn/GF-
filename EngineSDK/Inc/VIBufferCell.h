#pragma once
#include "VIBuffer.h"

namespace Engine
{

class VIBufferCell final : public VIBuffer
{
private:
	VIBufferCell(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	VIBufferCell(const VIBufferCell& Prototype);
	virtual ~VIBufferCell() = default;

public:
	virtual HRESULT			InitializePrototype(const _float3* pPoints);
	virtual HRESULT			Initialize(void* pArg) override;

public:
	static VIBufferCell*	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, const _float3* pPoints);
	virtual Component*		Clone(void* pArg) override;
	virtual void			Free() override;
};

}