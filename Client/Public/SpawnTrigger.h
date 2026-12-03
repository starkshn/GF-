#pragma once
#include "ClientDefines.h"
#include "Trigger.h"

namespace Client
{

class Spawner;

class SpawnTrigger final : public Trigger
{
private:
	SpawnTrigger(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	SpawnTrigger(const SpawnTrigger& Prototype);
	virtual ~SpawnTrigger() = default;

public:
	virtual HRESULT			InitializePrototype() override;
	virtual HRESULT			Initialize(void* pArg) override;
	virtual void			PriorityUpdate(_float fTimeDelta) override;
	virtual void			Update(_float fTimeDelta) override;
	virtual void			LateUpdate(_float fTimeDelta) override;
	virtual HRESULT			Render() override;


public:
	void					AddOwnSpawner(Spawner* pSpawner) { spawners.push_back(pSpawner); }

private:
	vector<Spawner*>		spawners;

public:
	void					ActiveSpawnTrigger();

private:
	void					ActiveLightAndEffect();

private:
	virtual HRESULT			ReadyComponents() override;
	virtual HRESULT			ReadyComponents(void* pArg) override;


public:
	static SpawnTrigger*	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual GameObject*	Clone(void* pArg);
	virtual void			Free() override;
};

}