#pragma once
#include "ClientDefines.h"
#include "Projectile.h"

namespace Engine
{

	class Model;

}
class Meteor final : public Projectile
{
public:
	Meteor(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	Meteor(const Meteor& Prototype);

public:
	virtual HRESULT					InitializePrototype() override;
	virtual HRESULT					Initialize(void* pArg) override;
	virtual void					PriorityUpdate(_float fTimeDelta) override;
	virtual void					Update(_float fTimeDelta) override;
	virtual void					LateUpdate(_float fTimeDelta) override;
	virtual HRESULT					Render() override;

public:
	void							Active();

private:
	void							DeActvie();

	void							ActiveFollowLighting(_float fTimeDelta);

public:
	virtual void					Fire() override;
	void							SetLightName(string strName) { lightName = lightName; }

private:
	const _float					maxMoveTime = 5.f;
	_float							accTime = 0.f;
	_bool							active = false;

private:
	const _float					activeCycle = 0.15f;
	string							lightName;

private:
	virtual HRESULT					ReadyComponents() override;
	virtual HRESULT					BindShaderResources() override;

public:
	static shared_ptr<Meteor>		Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual shared_ptr<GameObject>	Clone(void* pArg) override;
	~Meteor() override;
};

