#pragma once
#include "ClientDefines.h"
#include "GameObject.h"

namespace Engine
{

	class Collider;

}
namespace Client
{

	class Spawner final : public GameObject
	{
	public:
		typedef struct spawner_desc : public GAMEOBJECT_DESC
		{

			_int	iInitRotType;

		} SPAWNER_DESC;


	public:
		Spawner(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		Spawner(const Spawner& Prototype);

	public:
		virtual HRESULT					InitializePrototype() override;
		virtual HRESULT					Initialize(void* pArg) override;
		virtual void					PriorityUpdate(_float fTimeDelta) override;
		virtual void					Update(_float fTimeDelta) override;
		virtual void					LateUpdate(_float fTimeDelta) override;
		virtual HRESULT					Render() override;

	public:
		_bool							IsUsed() { return used; }
		void							SetUse() { used = true; }

		void							SetSpawnMonsterType(SPAWN_MONSTER_TYPE eType) { spawnMonsterType = eType; }
		SPAWN_MONSTER_TYPE				GetSpawnMonsterType() { return spawnMonsterType; }

	public:
		HRESULT							SpawnMonster();

		_wstring						GetLayerTag() { return layerTag; }

		void							SetSpawnNavMeshIdx(_int iIdx) { navMeshIdx = iIdx; }
		_int							GetspawnNavMeshIdx() { return navMeshIdx; }

		HRESULT							CreateMonsterHPBar(GameObject* pOwner, _int iLevelIdx, _int iMaxHP);

	private:
		HRESULT							ReadyComponents();

	private:
		Collider*						colliderCom = nullptr;
		_bool							used = false;
		SPAWN_MONSTER_TYPE				spawnMonsterType = SPAWN_MONSTER_TYPE::MONSTER01;
		_int							initRotType = -1;
		_wstring						layerTag;

		_int							navMeshIdx = 0;


	public:
		static shared_ptr<Spawner>		Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		virtual shared_ptr<GameObject>	Clone(void* pArg);
		~Spawner() override;


	};

}