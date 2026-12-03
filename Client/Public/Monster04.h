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

class Monster04 final : public MonsterBase
{
public:
	enum ATTACK_INDEX
	{
		ATTACK_DEFAULT = 0, 
		ATTACK_STAB = 1,	
	};

private:
	Monster04(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	Monster04(const Monster04& Prototype);
	virtual ~Monster04() = default;

public:
	virtual HRESULT			InitializePrototype() override;
	virtual HRESULT			Initialize(void* pArg) override;
	virtual void			PriorityUpdate(_float fTimeDelta) override;
	virtual void			Update(_float fTimeDelta) override;
	virtual void			LateUpdate(_float fTimeDelta) override;
	virtual HRESULT			Render() override;

private:
	virtual _bool			UpdateStateFarRangeAttackMonster(_float fTimeDelta) override;

	virtual void			CheckTrailAlertPoint() override;


private:
	virtual HRESULT			ReadyComponents() override;
	virtual HRESULT			ReadyPartObjects() override;

public:
	static Monster04*		Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual GameObject*	Clone(void* pArg) override;
	virtual void			Free() override;
};

}