#pragma once
#include "ClientDefines.h"
#include "GameObject.h"

namespace Engine
{

class Collider;

}
namespace Client
{

class InterMoveEndPos final : public GameObject
{
public:
	typedef struct spawner_desc : public GAMEOBJECT_DESC
	{

		_int iInitRotType;

	} SPAWNER_DESC;


private:
	InterMoveEndPos(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	InterMoveEndPos(const InterMoveEndPos& Prototype);
	virtual ~InterMoveEndPos() override = default;

public:
	virtual HRESULT			InitializePrototype() override;
	virtual HRESULT			Initialize(void* pArg) override;
	virtual void			PriorityUpdate(_float fTimeDelta) override;
	virtual void			Update(_float fTimeDelta) override;
	virtual void			LateUpdate(_float fTimeDelta) override;
	virtual HRESULT			Render() override;

public:
	_bool					IsUsed() { return used; }
	void					SetUse() { used = true; }

#ifdef _DEBUG
private:
	HRESULT					ReadyComponents();
#endif

private:
	Collider*				colliderCom = nullptr;
	_bool					used = false;
	_int					initRotType = -1;

public:
	static InterMoveEndPos*		Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual GameObject*	Clone(void* pArg);
	virtual void			Free() override;


};

}