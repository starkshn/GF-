#pragma once
#include "BaseObject.h"

namespace Engine
{

class GameInstance;
class GameObject;

class ENGINE_API Component abstract : public BaseObject
{
public:
	Component(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	Component(const Component& Prototype);
public:
	~Component() override;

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

public:
    void SetLifetimeOwner(const shared_ptr<GameObject>& object) { lifetimeOwner = object; }
    shared_ptr<GameObject> GetLifetimeOwner() const { return lifetimeOwner.lock(); }
private:
    weak_ptr<GameObject> lifetimeOwner;
protected:
	ComPtr<ID3D11Device>				device = nullptr;
	ComPtr<ID3D11DeviceContext>		deviceContext = nullptr;
	GameInstance*				gameInstance = nullptr;
	_bool						isCloned = false;
	GameObject*				owner = nullptr;
	
public:
	virtual unique_ptr<Component>			Clone(void* pArg) abstract;
};

}