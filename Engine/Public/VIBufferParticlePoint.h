#pragma once
#include "VIBufferParticleInstance.h"

namespace Engine
{

class ENGINE_API VIBufferParticlePoint final : public VIBufferParticleInstance
{
private:
	VIBufferParticlePoint(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	VIBufferParticlePoint(const VIBufferParticlePoint& Prototype);
	virtual ~VIBufferParticlePoint() = default;

public:
	virtual HRESULT					InitializePrototype(const PARTICLE_DESC& ParticleDesc);
	virtual HRESULT					Initialize(void* pArg) override;

public:
	static VIBufferParticlePoint*	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, const PARTICLE_DESC& ParticleDesc);
	virtual Component*				Clone(void* pArg) override;
	virtual void					Free() override;
};

}