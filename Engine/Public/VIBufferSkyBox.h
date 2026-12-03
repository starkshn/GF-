#pragma once
#include "VIBuffer.h"

namespace Engine
{

class ENGINE_API VIBufferSkyBox final : public VIBuffer
{
private:
	VIBufferSkyBox(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	VIBufferSkyBox(const VIBufferSkyBox& Prototype);
	virtual ~VIBufferSkyBox() = default;

public:
	virtual HRESULT				InitializePrototype();
	virtual HRESULT				Initialize(void* pArg);

public:
	static VIBufferSkyBox*		Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual Component*			Clone(void* pArg) override;
	virtual void				Free() override;
	
};

}