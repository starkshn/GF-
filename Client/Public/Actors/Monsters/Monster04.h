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

	class Monster04 final : public MonsterBase
	{
	public:
		enum ATTACK_INDEX
		{
			ATTACK_DEFAULT = 0,
			ATTACK_STAB = 1,
		};

	public:
		Monster04(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		Monster04(const Monster04& Prototype);

	public:
		virtual HRESULT					InitializePrototype() override;
		virtual HRESULT					Initialize(void* pArg) override;
		virtual void					PriorityUpdate(_float fTimeDelta) override;
		virtual void					Update(_float fTimeDelta) override;
		virtual void					LateUpdate(_float fTimeDelta) override;
		virtual HRESULT					Render() override;

	private:
		virtual _bool					UpdateStateFarRangeAttackMonster(_float fTimeDelta) override;

		virtual void					CheckTrailAlertPoint() override;


	private:
		virtual HRESULT					ReadyComponents() override;
		virtual HRESULT					ReadyPartObjects() override;

	public:
		static shared_ptr<Monster04>	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		virtual shared_ptr<GameObject>	Clone(void* pArg) override;
		~Monster04() override;
	};

}