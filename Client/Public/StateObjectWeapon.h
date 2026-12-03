#pragma once
#include "ClientDefines.h"
#include "PartObject.h"
#include "Effect.h"
#include "EffectTrail.h"

namespace Engine
{

class Shader;
class Model;
class Collider;

}
namespace Client
{

class StateObjectContainer;

class StateObjectWeapon : public PartObject
{
public:
	typedef struct state_object_weapon_desc : public PARTOBJECT_DESC
	{
		StateObjectContainer*	pOwner;
		_uint*					pState;
		const _float4x4*		pSocketMatrix;

	} STATE_OBJECT_WEAPON_DESC;

protected:
	StateObjectWeapon(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	StateObjectWeapon(const StateObjectWeapon& Prototype);
	virtual ~StateObjectWeapon() = default;

public:
	virtual HRESULT					InitializePrototype() override;
	virtual HRESULT					Initialize(void* pArg) override;

public:
	StateObjectContainer*			GetOwner() { return owner; }
	_uint							GetOwnerState() { return *state; }

private:
	virtual HRESULT					ReadyComponents() { return S_OK; }
	virtual HRESULT					BindShaderResources() { return S_OK; }

public:
	void							SetEffectObj(Effect* pEffect) 
	{ 
		if (pEffect)
			effect = pEffect; 
	}



protected:
	Shader*						shaderCom = nullptr;
	Model*							modelCom = nullptr;
	Collider*						colliderCom = nullptr;

protected:
	_uint*							state = nullptr;
	const _float4x4*				socketMatrix = nullptr;
	StateObjectContainer*			owner = nullptr;

	Effect*						effect = nullptr;



public:
	virtual void					Free() override;
};

}