#pragma once
#include "ClientDefines.h"
#include "MonsterBase.h"
#include "MonsterBody03.h"

namespace Engine
{

	class Collider;

}
namespace Client
{

	class Monster05 final : public MonsterBase
	{
	public:
		enum ATTACK_INDEX
		{
			ATTACK_SHIELD = 0,
			ATTACK_SWORD_DOWN = 1,
			ATTACK_SWORD_SWING = 2,
		};

	public:
		Monster05(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		Monster05(const Monster05& Prototype);

	public:
		virtual HRESULT					InitializePrototype() override;
		virtual HRESULT					Initialize(void* pArg) override;
		virtual void					PriorityUpdate(_float fTimeDelta) override;
		virtual void					Update(_float fTimeDelta) override;
		virtual void					LateUpdate(_float fTimeDelta) override;
		virtual HRESULT					Render() override;

	private:
		virtual _bool					UpdateStateCloseRangeAttackMonster(_float fTimeDelta) override;
		virtual void					CheckTrailAlertPoint() override;

	private:
		virtual HRESULT					ReadyComponents() override;
		virtual HRESULT					ReadyPartObjects() override;

	public:
		static shared_ptr<Monster05>	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		virtual shared_ptr<GameObject>	Clone(void* pArg) override;
		~Monster05() override;
	};

}