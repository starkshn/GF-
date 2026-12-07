#pragma once
#include "Transform.h"

namespace Engine
{

	class GameInstance;

	class ENGINE_API GameObject abstract : public BaseObject, public enable_shared_from_this<GameObject>
	{
	public:
		void										SetParentObject(const shared_ptr<GameObject>& owner) { parentObject = owner; hasParentObject = true; }
		shared_ptr<GameObject>						GetParentObject() const { return parentObject.lock(); }
		bool										HasParentObject() const { return hasParentObject; }
	private:
		weak_ptr<GameObject>						parentObject;
		bool										hasParentObject = false;
	public:
		typedef struct GameObjDesc : public Transform::TRANSFORM_DESC
		{
			string	strObjectTag;
			_float3	vSpawnPos;
			_bool	bUseSpawnPos = false;
			_uint	iLevelIndex;

		} GAMEOBJECT_DESC;

	public:
		GameObject(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		GameObject(const GameObject& ProtoType);
		GameObject&									operator=(const GameObject&) = delete;

	public:
		virtual HRESULT								InitializePrototype();				// 원형이 호출할 함수
		virtual HRESULT								Initialize(void* pArg);				// 사본이 호출 할 함수
		virtual void								PriorityUpdate(_float fTimeDelta);
		virtual void								Update(_float fTimeDelta);
		virtual void								LateUpdate(_float fTimeDelta);
		virtual HRESULT								Render();

		// 필요한 애들만 override해준다.
		virtual HRESULT								RenderHeight() { return S_OK; }
		virtual HRESULT								RenderShadow() { return S_OK; }

	public:
		void										SetActive(_bool bActive)
		{
			active = bActive;
		}

		_bool										GetActive() { return active; }


	public:
		HRESULT										AddComponent(_uint iPrototypeLevelIdx, const _wstring& strPrototypeTag, const _wstring& strComponentTag, Component** ppOut, void* pArg = nullptr);
		virtual Component*							GetComponent(const _wstring& strCompTag);

	public:
		virtual void								CalNotAccuarteHitPosAndNormal(_fvector vDstPos, _fvector vNotAccuarteFromPos, _fvector vFromDir, _float3& vOutPos, _float3& vOutNormal) {};

	public:
		string										GetObjectTag() { return objectTag; }

	public:
		virtual void								CalHitPosAndNormal(_fvector vPlayerPos, _fvector vPlayerToDir) {};

	public:
		void										SetRemoveFromLayerNextTick() { removeFromLayer = true; }
		_bool										GetRemoveFromLayerNextTick() { return removeFromLayer; }

	public:
		_bool										IsInFrustum() { return isInFrustum; }
		void										SetInFrustum() { isInFrustum = true; }
		void										SetOutFrustum() { isInFrustum = false; }


	public:
		_bool										IsObjInCam(_uint iGlobal);

	private:
		_bool										active = false;

	protected:
		ComPtr<ID3D11Device>						device = { nullptr };
		ComPtr<ID3D11DeviceContext>					deviceContext = { nullptr };
		GameInstance*								gameInstance = nullptr;
		Transform*									transformCom = { nullptr };

	protected:
		map<const _wstring, unique_ptr<Component>>	components;
		string										objectTag = "NONE";
		_float3										spawnPos = {};
		_uint										levelIndex = -1;
		HIT_RESULT									hitRet = {};


	private:
		_bool										removeFromLayer = false;



	private:
		_bool										isInFrustum = false;


	public:
		virtual shared_ptr<GameObject>				Clone(void* pArg) abstract;
		~GameObject() override;
	};

}