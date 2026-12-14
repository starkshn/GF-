#pragma once
#include "ClientDefines.h"
#include "ContainerObject.h"
#include "StateObjectBody.h"

namespace Engine
{

	class Collider;
	class Navigation;

}
namespace Client
{

	class StateObjectContainer : public ContainerObject
	{
	public:
		enum PARTOBJECT { PART_BODY, PART_WEAPON, PART_EFFECT, PART_EFFECT2, PART_END };

		enum OBJECT_STATE
		{
			STATE_RESET = 0,
			STATE_IDLE = 0x00000001,
			STATE_WALK = STATE_IDLE << 1,
			STATE_JUMP = STATE_IDLE << 2,
			STATE_FIRE = STATE_IDLE << 3,
			STATE_RELOAD = STATE_IDLE << 4,
			STATE_PUT = STATE_IDLE << 5,
			STATE_DRAW = STATE_IDLE << 6,
		};

		enum NAVMESH_IDX  { S1, S2, S3, S_BOSS, S_END};

	public:
		StateObjectContainer(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		StateObjectContainer(const StateObjectContainer& Prototype);


	public:
		virtual HRESULT					InitializePrototype() override;
		virtual HRESULT					Initialize(void* pArg) override;
		virtual void					PriorityUpdate(_float fTimeDelta) override;
		virtual void					Update(_float fTimeDelta) override;
		virtual void					LateUpdate(_float fTimeDelta) override;
		virtual HRESULT					Render() override;

	public:
		void							RememberPrevState() { prevState = state; }
		void							SetForceState(_uint iState) { state &= OBJECT_STATE::STATE_RESET; state = iState; }
		void							SetForcePrevState(_uint iState) { prevState &= OBJECT_STATE::STATE_RESET; prevState = iState; }
		void							AddState(_uint iState) { if (!(state & iState)) state |= iState; }
		void							SubState(_uint iState) { if (state & iState) state &= ~iState; }

	public:
		Model*							GetModelByModelName(string strName);
		const _uint						GetState() { return state; }
		const OBJECT_STATE				GetState(_uint iState);

	public:
		void							SetNavMeshIdx(_int iIdx);
		_int							GetNavMeshIdx() { return navMeshIdx; }

	public:
		virtual void					CalHitPosAndNormal(_fvector vPlayerPos, _fvector vPlayerToBulletDir, PROJECTILE_TYPE eType) {};
		virtual void					CalNotAccuarteHitPosAndNormal(_fvector vDstPos, _fvector vNotAccuarteFromPos, _fvector vFromDir, _float3& vOutPos, _float3& vOutNormal) override;

	public:
		void							SetHP(_int iHP) { hp = iHP; }
		virtual void					SetDamage(_int iDamage);

	protected:
		Collider*						colliderCom = nullptr;
		Navigation*						navigationComs[NAVMESH_IDX::S_END] = { nullptr, nullptr, nullptr, nullptr };

	protected:
		_uint							state = STATE_IDLE;
		_uint							prevState = STATE_IDLE;

	protected:
		_int							navMeshIdx = 0;

		_int							hp = 1000;
		_bool							dead = false;

#ifdef _DEBUG
	public:
		string							GetStateDebug();
		string							GetPrevStateDebug();
#endif

	protected:
		virtual void					UpdateHPUI() {};


	private:
		virtual HRESULT					ReadyComponents();
		virtual HRESULT					ReadyPartObjects();

	protected:
		HRESULT							ReadyNavMesh();

	public:
		virtual shared_ptr<GameObject>	Clone(void* pArg) override;
		~StateObjectContainer() override;
	};

}