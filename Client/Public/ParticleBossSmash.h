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

class ParticleBossSmash final : public Particle
{
private:
	ParticleBossSmash(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	ParticleBossSmash(const ParticleBossSmash& Prototype);
	virtual ~ParticleBossSmash() = default;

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
	static ParticleBossSmash*		Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual GameObject*			Clone(void* pArg);
	virtual void					Free() override;
};

}