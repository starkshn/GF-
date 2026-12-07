#pragma once
#include "BaseObject.h"

// 객체들을 Layer 별로 묶어서 다수 보관한다.
// CLayer는 Object Manager가 들고 있는다.

namespace Engine
{

	// forward declarations...
	class GameObject;
	class Component;
	class Collider;

	class ENGINE_API Layer final : public BaseObject
	{
	public:
		Layer();

	public :
		HRESULT								AddGameObject(const shared_ptr<GameObject>& pGameObject);
		void								PriorityUpdate(const _float& fTimeDelta);
		void								Update(const _float& fTimeDelta);
		void								LateUpdate(const _float& fTimeDelta);

	public:
		GameObject*							GetGameObject(const string& strObjectTag);
		GameObject*							GetGameObjectBack();
		list<GameObject*>					GetGameObjectList();
		const list<shared_ptr<GameObject>>&	GetObjects() const;
		GameObject*							GetPickedGameObject(_fvector vRayOrigin, _fvector vRayDir, _float& fDist, _float4& vPickingPos);
		Component*							GetComponent(const _wstring& strComponentTag, _uint iObjectIndex = 0);
		Component*							GetComponent(_uint iPartObjectIndex, const _wstring& strPartComponentTag, _uint iObjectIndex = 0);


		_bool								CheckIntersect(const Collider* pSrc);
		_bool								CheckIntersect(const Collider* pSrc, HIT_RESULT& HitResult);
		_bool								CheckIntersectOnlyProjectile(Collider* pProjectileCol, HIT_RESULT& HitResult);

	public:
		_bool								RemoveFromLayer(GameObject* pRemoveObject);

	public:
		void								ActiveMonsters();

	private:
		list<shared_ptr<GameObject>>		gameObjects{};

	public:
		static unique_ptr<Layer>			Create();
		~Layer() override;
	};

}