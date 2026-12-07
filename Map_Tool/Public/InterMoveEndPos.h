#pragma once
#include "ToolDefines.h"
#include "GameObject.h"

namespace Engine
{

	class Collider;

}
namespace Tool
{

	class InterMoveEndPos final : public GameObject
	{
	public:
		InterMoveEndPos(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		InterMoveEndPos(const InterMoveEndPos& Prototype);

	public:
		virtual HRESULT						InitializePrototype() override;
		virtual HRESULT						Initialize(void* pArg) override;
		virtual void						PriorityUpdate(_float fTimeDelta) override;
		virtual void						Update(_float fTimeDelta) override;
		virtual void						LateUpdate(_float fTimeDelta) override;
		virtual HRESULT						Render() override;

	public:
		_bool								IsUsed() { return used; }
		void								SetUse() { used = true; }

		void								SetSpawnMonsterType(SPAWN_MONSTER_TYPE eType) { spawnMonsterType = eType; }
		SPAWN_MONSTER_TYPE					GetSpawnMonsterType() { return spawnMonsterType; }

	private:
		HRESULT								ReadyComponents();


	private:
		Collider*							colliderCom = nullptr;
		_bool								used = false;
		SPAWN_MONSTER_TYPE					spawnMonsterType = SPAWN_MONSTER_TYPE::MONSTER01;
	

	public:
		static shared_ptr<InterMoveEndPos>	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		virtual shared_ptr<GameObject>		Clone(void* pArg);
		~InterMoveEndPos() override;
	

	};

}