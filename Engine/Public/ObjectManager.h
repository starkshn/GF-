#pragma once
#include "BaseObject.h"

/* 사본 객체들을 보관한다. */

namespace Engine
{

	class Layer;
	class GameInstance;
	class GameObject;
	class Component;
	typedef map<const _wstring, Layer*> LAYERS;


	class ENGINE_API ObjectManager : public BaseObject
	{
	public:
		ObjectManager();
		DISABLE_COPY(ObjectManager)

	public:
		HRESULT										Initialize(_uint iNumLevels);
		HRESULT										AddGameObjectToLayer(_uint iPrototypeLevelIdx, const _wstring& strPrototypeTag, _uint iLevelIdx, const _wstring& strLayerTag, void* pArg = nullptr);
		void										PriorityUpdate(const _float& fTimeDelta);
		void										Update(const _float& fTimeDelta);
		void										LateUpdate(const _float& fTimeDelta);
		void										Clear(_uint iLevelIdx);


	public:
		GameObject*									GetGameObjectInLayer(_uint iPrototypeLevelIdx, _uint iLevelIdx, const _wstring& strLayerTag, const string& strObjectTag);
		GameObject*									GetGameObjectInLayerBack(_uint iPrototypeLevelIdx, _uint iLevelIdx, const _wstring& strLayerTag);
		Component*									GetComponent(_uint iLevelIndex, const _wstring& strLayerTag, const _wstring& strComponentTag, _uint iObjectIndex = 0);
		Component*									GetComponent(_uint iLevelInde, const _wstring& strLayerTag, _uint iPartObjectIndex, const _wstring& strPartComponentTag, _uint iObjectIndex = 0);
		GameObject*									GetPickedGameObject(_uint iLevelID, _fvector vRayOrigin, _fvector vRayDir, _float& fDist, _float4& vPickingPos);

	public:
		HRESULT										SpawnObjectAtPickingPos(_uint iPrototypeLevelIdx, const _wstring& strPrototypeTag, _uint iLevelIdx, const _wstring& strLayerTag, _float3 vSpawnPos, string strName, void* pArg = nullptr);
		HRESULT										SpawnObject(_uint iPrototypeLevelIdx, const _wstring& strPrototypeTag, _uint iLevelIdx, const _wstring& strLayerTag, void* pArg = nullptr);

	public:
		Layer*										FindLayer(_uint iLevelIdx, const _wstring& strLayerTag);

	public:

		_bool										RemoveObject(_uint iLevelID, GameObject* pRemoveObject);

	private:
		_uint										numLevel = 0;
		vector<map<_wstring, unique_ptr<Layer>>>	layers;
		GameInstance*								gameInstance = nullptr;

	public:
		static unique_ptr<ObjectManager>			Create(_uint iNumLevels);
		~ObjectManager() override;

	};

}