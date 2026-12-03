#include "pch.h"
#include "Particle.h"

Particle::Particle(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:
	GameObject(pDevice, pContext)
{
}

Particle::Particle(const Particle& Prototype)
	:
	GameObject(Prototype)
{
}

HRESULT Particle::InitializePrototype()
{
	return S_OK;
}

HRESULT Particle::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	return S_OK;
}

void Particle::PriorityUpdate(_float fTimeDelta)
{

}

void Particle::Update(_float fTimeDelta)
{

}

void Particle::LateUpdate(_float fTimeDelta)
{

}

HRESULT Particle::Render()
{
	return S_OK;
}

void Particle::Activate()
{
	if (nullptr != viBufferCom)
	{
		if (false == IsActivate() && false == viBufferCom->IsActivate())
		{
			activate = true;
			viBufferCom->Activate();
		}
	}
}

void Particle::ResetParticles()
{
	if (nullptr != viBufferCom)
		viBufferCom->ResetParticles();
}

void Particle::UpdateParticleWorldMatrix(_fmatrix WorldMatrix)
{
	transformCom->SetTransformState(Transform::STATE_RIGHT, XMVector3Normalize((WorldMatrix).r[0]));
	transformCom->SetTransformState(Transform::STATE_UP, XMVector3Normalize((WorldMatrix).r[1]));
	transformCom->SetTransformState(Transform::STATE_LOOK, -XMVector3Normalize((WorldMatrix).r[2]));
	transformCom->SetTransformState(Transform::STATE_POS, (WorldMatrix).r[3]);
}

void Particle::UpdateParticleWorldPos(_fvector vWorldPos)
{
	transformCom->SetTransformState(Transform::STATE_POS, vWorldPos);
}

void Particle::SetPivot(_fvector vPivot)
{
	if (nullptr != viBufferCom)
		viBufferCom->SetPivot(vPivot);
}

void Particle::Free()
{
	__super::Free();

	if (nullptr != textureCom)
		SafeRelease(textureCom);

	if (nullptr != shaderCom)
		SafeRelease(shaderCom);

	if (nullptr != viBufferCom)
		SafeRelease(viBufferCom);

}
