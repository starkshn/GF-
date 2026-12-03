#pragma once
#include "ClientDefines.h"
#include "MonsterBase.h"
#include "MonsterBody03.h"

namespace Engine
{

class Collider;

}
namespace Client
{

class Monster03 final : public MonsterBase
{
private:
	Monster03(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	Monster03(const Monster03& Prototype);
	virtual ~Monster03() = default;

public:
	virtual HRESULT			InitializePrototype() override;
	virtual HRESULT			Initialize(void* pArg) override;
	virtual void			PriorityUpdate(_float fTimeDelta) override;
	virtual void			Update(_float fTimeDelta) override;
	virtual void			LateUpdate(_float fTimeDelta) override;
	virtual HRESULT			Render() override;

private:
	virtual _bool			UpdateStateFarRangeAttackMonster(_float fTimeDelta) override;

private:
	virtual HRESULT			ReadyComponents() override;
	virtual HRESULT			ReadyPartObjects() override;


private:
	_bool					IsTargetInAmingRange() {};

private:
	virtual void			CheckTrailAlertPoint() override;


public:
	static Monster03*		Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual GameObject*	Clone(void* pArg) override;
	virtual void			Free() override;
};

}