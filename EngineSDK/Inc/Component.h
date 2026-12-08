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
		~Component() override;
		virtual unique_ptr<Component>	Clone(void* pArg) abstract;
		virtual HRESULT					InitializePrototype();
		virtual HRESULT					Initialize(void* pArg);
#ifdef _DEBUG
		virtual HRESULT					Render() { return S_OK; }
#endif
		void							SetCollisionOwner(GameObject* pOwner) { collisionOwner = pOwner; }
		void							SetComponentOwner(const shared_ptr<GameObject>& object) { componentOwner = object; }
		GameObject*						GetCollisionOwner()
		{
			return collisionOwner;
		}
		shared_ptr<GameObject>			GetComponentOwner() const { return componentOwner.lock(); }

	private:
		weak_ptr<GameObject>			componentOwner;

	protected:
		ComPtr<ID3D11Device>			device = nullptr;
		ComPtr<ID3D11DeviceContext>		deviceContext = nullptr;
		GameInstance*					gameInstance = nullptr;
		GameObject*						collisionOwner = nullptr;
	};

}
