#pragma once
#include "ClientDefines.h"
#include "Particle.h"

namespace Engine
{

	class VIBufferParticleRect;
	class Texture;
	class Shader;

}
namespace Client
{


	class ParticleBossRockColDustLighting final : public Particle
	{
	public:
		ParticleBossRockColDustLighting(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		ParticleBossRockColDustLighting(const ParticleBossRockColDustLighting& Prototype);

	public:
		virtual HRESULT										InitializePrototype() override;
		virtual HRESULT										Initialize(void* pArg) override;
		virtual void										PriorityUpdate(_float fTimeDelta) override;
		virtual void										Update(_float fTimeDelta) override;
		virtual void										LateUpdate(_float fTimeDelta) override;
		virtual HRESULT										Render() override;

	private:
		virtual HRESULT										ReadyComponents() override;
		virtual HRESULT										BindShaderResources() override;

	public:
		static shared_ptr<ParticleBossRockColDustLighting>	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		virtual shared_ptr<GameObject>						Clone(void* pArg);
		~ParticleBossRockColDustLighting() override;
	};

}