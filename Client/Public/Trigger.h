#pragma once
#include "ClientDefines.h"
#include "GameObject.h"

namespace Engine
{

class Collider;

}
namespace Client
{

class Trigger : public GameObject
{
public:
	enum TRIGGER_TYPE { TYPE_SPAWN_TRIGGER, TYPE_INTER_MOVE, TYPE_END };

public:
	typedef struct trigger_desc : public GAMEOBJECT_DESC
	{

		TRIGGER_TYPE	eTriggerType;
		_float3			vCenter;
		_float3			vExtents;

	} TRIGGER_DESC;
	
protected:
	Trigger(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	Trigger(const Trigger& Prototype);
	virtual ~Trigger() override = default;

public:
	virtual HRESULT			InitializePrototype() override;
	virtual HRESULT			Initialize(void* pArg) override;

public:
	Collider*				GetTargetCollider() { return targetCollider; }
	TRIGGER_TYPE			GetTriggerType() { return triggerType; }
	_bool					GetIsTriggered() { return isTriggered; }
	
	void					SetIsTriggered(_bool bIsTriggered) { isTriggered = bIsTriggered; }
	void					SetTargetCollider(Collider* pTargetCol) { targetCollider = pTargetCol; }

public:
	void					SetNotUse() { notUse = true; }


protected:
	Collider*				colliderCom = nullptr;

private:
	Collider*				targetCollider = nullptr;
	TRIGGER_TYPE			triggerType = TRIGGER_TYPE::TYPE_END;
	_bool					isTriggered = false;

protected:
	_bool					notUse = false;

private:
	virtual HRESULT			ReadyComponents();
	virtual HRESULT			ReadyComponents(void* pArg) { return S_OK; }


public:
	virtual	void			Free() override;
};

}