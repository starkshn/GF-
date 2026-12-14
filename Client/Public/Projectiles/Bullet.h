#pragma once
#include "ClientDefines.h"
#include "Projectile.h"

class Bullet : public Projectile
{
public:
	Bullet(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	Bullet(const Bullet& Prototype);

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
	static shared_ptr<Bullet>		Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual shared_ptr<GameObject>	Clone(void* pArg) override;
	~Bullet() override;
};

