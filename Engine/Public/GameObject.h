#pragma once
#include "Transform.h"

namespace Engine
{

	class GameInstance;

	class ENGINE_API GameObject abstract : public BaseObject, public enable_shared_from_this<GameObject>
	{
	public:
		typedef struct GameObjDesc : public Transform::TRANSFORM_DESC
		{
			string	strObjectTag;
			_float3	vSpawnPos;
			_bool	bUseSpawnPos = false;
			_uint	iLevelIndex;
		} GAMEOBJECT_DESC;
		GameObject(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		GameObject(const GameObject& ProtoType);
		~GameObject() override;
		virtual shared_ptr<GameObject>				Clone(void* pArg) abstract;
		GameObject&									operator=(const GameObject&) = delete;
		virtual HRESULT								InitializePrototype();				// 원형이 호출할 함수
		virtual HRESULT								Initialize(void* pArg);				// 사본이 호출 할 함수
		virtual void								PriorityUpdate(_float fTimeDelta);
		virtual void								Update(_float fTimeDelta);
		virtual void								LateUpdate(_float fTimeDelta);
		virtual HRESULT								Render();
		void										SetParentObject(const shared_ptr<GameObject>& owner) { parentObject = owner; hasParentObject = true; }
		// 필요한 애들만 override해준다.
		virtual HRESULT								RenderHeight() { return S_OK; }
		virtual HRESULT								RenderShadow() { return S_OK; }
		void										SetActive(_bool bActive)
		{
			active = bActive;
		}
		HRESULT										AddComponent(_uint iPrototypeLevelIdx, const _wstring& strPrototypeTag, const _wstring& strComponentTag, Component** ppOut, void* pArg = nullptr);
		virtual void								CalNotAccuarteHitPosAndNormal(_fvector vDstPos, _fvector vNotAccuarteFromPos, _fvector vFromDir, _float3& vOutPos, _float3& vOutNormal) {};
		virtual void								CalHitPosAndNormal(_fvector vPlayerPos, _fvector vPlayerToDir) {};
		void										SetRemoveFromLayerNextTick() { removeFromLayer = true; }
		void										SetInFrustum() { isInFrustum = true; }
		void										SetOutFrustum() { isInFrustum = false; }
		shared_ptr<GameObject>						GetParentObject() const { return parentObject.lock(); }
		bool										HasParentObject() const { return hasParentObject; }
		_bool										IsActive() { return active; }
		virtual Component*							GetComponent(const _wstring& strCompTag);
		string										GetObjectTag() { return objectTag; }
		_bool										IsRemoveFromLayerNextTick() { return removeFromLayer; }
		_bool										IsInFrustum() { return isInFrustum; }
		_bool										IsObjInCam(_uint iGlobal);

	private:
		weak_ptr<GameObject>						parentObject;
		bool										hasParentObject = false;
		_bool										active = false;

	protected:
		ComPtr<ID3D11Device>						device = { nullptr };
		ComPtr<ID3D11DeviceContext>					deviceContext = { nullptr };
		GameInstance*								gameInstance = nullptr;
		Transform*									transformCom = { nullptr };
		map<const _wstring, unique_ptr<Component>>	components;
		string										objectTag = "NONE";
		_float3										spawnPos = {};
		_uint										levelIndex = -1;
		HIT_RESULT									hitRet = {};

	private:
		_bool										removeFromLayer = false;
		_bool										isInFrustum = false;
	};

}
