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

	class ParticleFollowLightingDust final : public Particle
	{
	public:
		ParticleFollowLightingDust(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		ParticleFollowLightingDust(const ParticleFollowLightingDust& Prototype);

	public:
		virtual HRESULT									InitializePrototype() override;
		virtual HRESULT									Initialize(void* pArg) override;
		virtual void									PriorityUpdate(_float fTimeDelta) override;
		virtual void									Update(_float fTimeDelta) override;
		virtual void									LateUpdate(_float fTimeDelta) override;
		virtual HRESULT									Render() override;

	private:
		virtual HRESULT									ReadyComponents() override;
		virtual HRESULT									BindShaderResources() override;

	public:
		static shared_ptr<ParticleFollowLightingDust>	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		virtual shared_ptr<GameObject>					Clone(void* pArg);
		~ParticleFollowLightingDust() override;
	};

}