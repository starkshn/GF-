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

class ParticleBossRockColDust final : public Particle
{
private:
	ParticleBossRockColDust(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	ParticleBossRockColDust(const ParticleBossRockColDust& Prototype);
	virtual ~ParticleBossRockColDust() = default;

public:
	virtual HRESULT					InitializePrototype() override;
	virtual HRESULT					Initialize(void* pArg) override;
	virtual void					PriorityUpdate(_float fTimeDelta) override;
	virtual void					Update(_float fTimeDelta) override;
	virtual void					LateUpdate(_float fTimeDelta) override;
	virtual HRESULT					Render() override;

private:
	virtual HRESULT					ReadyComponents() override;
	virtual HRESULT					BindShaderResources() override;

public:
	static ParticleBossRockColDust* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual GameObject* Clone(void* pArg);
	virtual void					Free() override;
};

}