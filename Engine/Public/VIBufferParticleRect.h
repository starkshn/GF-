#pragma once
#include "VIBufferParticleInstance.h"

namespace Engine
{

	class ENGINE_API VIBufferParticleRect final : public VIBufferParticleInstance
	{
	public:
		VIBufferParticleRect(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		VIBufferParticleRect(const VIBufferParticleRect& Prototype);
		~VIBufferParticleRect() override;
		static unique_ptr<VIBufferParticleRect>	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, const PARTICLE_DESC& ParticleDesc);
		virtual unique_ptr<Component>			Clone(void* pArg) override;
		virtual HRESULT							InitializePrototype(const PARTICLE_DESC& ParticleDesc);
		virtual HRESULT							Initialize(void* pArg) override;
	};

}
