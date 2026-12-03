#pragma once
#include "ClientDefines.h"
#include "GameObject.h"
#include "GameInstance.h"
#include "Shader.h"
#include "VIBufferParticleRect.h"
#include "VIBufferParticlePoint.h"

namespace Engine
{

class VIBufferParticleRect;
class Texture;
class Shader;

}
namespace Client
{

class Particle abstract : public GameObject
{
protected:
	Particle(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	Particle(const Particle& Prototype);
	virtual ~Particle() = default;

public:
	virtual HRESULT				InitializePrototype() override;
	virtual HRESULT				Initialize(void* pArg) override;
	virtual void				PriorityUpdate(_float fTimeDelta) override;
	virtual void				Update(_float fTimeDelta) override;
	virtual void				LateUpdate(_float fTimeDelta) override;
	virtual HRESULT				Render() override;

public:
	_bool						IsActivate() { return activate; }
	void						Activate();
	void						DeActivate() { activate = false; }

public:
	void						ResetParticles();
	void						UpdateParticleWorldMatrix(_fmatrix WorldMatrix);
	void						UpdateParticleWorldPos(_fvector vWorldPos);

public:
	void						SetPivot(_fvector vPivot);

protected:
	Shader*					shaderCom = nullptr;
	Texture*					textureCom = nullptr;
	VIBufferParticlePoint*		viBufferCom = nullptr;

private:
	_bool						activate = false;
	_bool						isLoop = false;

private:
	virtual HRESULT				ReadyComponents()		abstract;
	virtual HRESULT				BindShaderResources()	abstract;

public:
	virtual void				Free() override;
};

}