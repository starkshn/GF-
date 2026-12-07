#pragma once
#include "VIBufferParticleInstance.h"

namespace Engine
{

	class ENGINE_API VIBufferParticlePoint final : public VIBufferParticleInstance
	{
	public:
		VIBufferParticlePoint(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		VIBufferParticlePoint(const VIBufferParticlePoint& Prototype);

	public:
		virtual HRESULT								InitializePrototype(const PARTICLE_DESC& ParticleDesc);
		virtual HRESULT								Initialize(void* pArg) override;

	public:
		static unique_ptr<VIBufferParticlePoint>	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, const PARTICLE_DESC& ParticleDesc);
		virtual unique_ptr<Component>				Clone(void* pArg) override;
		~VIBufferParticlePoint() override;
	};

}