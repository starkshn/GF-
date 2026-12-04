#pragma once
#include "BaseObject.h"

namespace Engine
{

class GameInstance;
class GameObject;

class ENGINE_API Component abstract : public BaseObject
{
protected:
	Component(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	Component(const Component& Prototype);
	virtual ~Component() override = default;

public:
	virtual	HRESULT				InitializePrototype();
	virtual	HRESULT				Initialize(void* pArg);
	
#ifdef _DEBUG

public:
	virtual	HRESULT				Render() { return S_OK; }

#endif

public:
	void						SetComOwner(GameObject* pOwner) { owner = pOwner; }
	GameObject*				GetComOwner() 
	{
		return owner;
	}

protected:
	ID3D11Device*				device = nullptr;
	ID3D11DeviceContext*		deviceContext = nullptr;
	GameInstance*				gameInstance = nullptr;
	_bool						isCloned = false;
	GameObject*				owner = nullptr;
	
public:
	virtual Component*			Clone(void* pArg) abstract;
	virtual void				Free() override;
};

}