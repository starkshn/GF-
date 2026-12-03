#pragma once
#include "VIBuffer.h"

namespace Engine
{

class ENGINE_API VIBufferRect final : public VIBuffer
{
private:
	VIBufferRect(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	VIBufferRect(const VIBufferRect& Prototype);
	virtual ~VIBufferRect() override = default;

public:
	virtual HRESULT			InitializePrototype() override;
	virtual HRESULT			Initialize(void* pArg) override;

public:
	static VIBufferRect*	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual Component*		Clone(void* pArg) override;
	virtual void			Free() override;
};

}