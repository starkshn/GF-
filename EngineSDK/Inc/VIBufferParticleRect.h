#pragma once
#include "VIBufferParticleInstance.h"

BEGIN(Engine)

class ENGINE_DLL VIBufferParticleRect final : public VIBufferParticleInstance
{
private:
	VIBufferParticleRect(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	VIBufferParticleRect(const VIBufferParticleRect& Prototype);
	virtual ~VIBufferParticleRect() = default;

public:
	virtual HRESULT					InitializePrototype(const PARTICLE_DESC& ParticleDesc);
	virtual HRESULT					Initialize(void* pArg) override;

public:
	static VIBufferParticleRect*	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, const PARTICLE_DESC& ParticleDesc);
	virtual Component*				Clone(void* pArg) override;
	virtual void					Free() override;
};

END