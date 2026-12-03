#pragma once
#include "ClientDefines.h"
#include "Bullet.h"

namespace Client
{

class PlayerBullet final : public Bullet
{
private:
	PlayerBullet(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	PlayerBullet(const PlayerBullet& Prototype);
	virtual ~PlayerBullet() override = default;

public:
	virtual HRESULT			InitializePrototype() override;
	virtual HRESULT			Initialize(void* pArg) override;
	virtual void			PriorityUpdate(_float fTimeDelta) override;
	virtual void			Update(_float fTimeDelta) override;
	virtual void			LateUpdate(_float fTimeDelta) override;
	virtual HRESULT			Render() override;

private:
	// void					CheckCol(_float fTimeDelta);

private:
	virtual HRESULT			ReadyComponents() override;
	virtual HRESULT			BindShaderResources() override;

public:
	static	PlayerBullet*	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual	GameObject*	Clone(void* pArg) override;
	virtual	void			Free() override;
};

}