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

	class Monster03 final : public MonsterBase
	{
	public:
		Monster03(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		Monster03(const Monster03& Prototype);

	public:
		virtual HRESULT					InitializePrototype() override;
		virtual HRESULT					Initialize(void* pArg) override;
		virtual void					PriorityUpdate(_float fTimeDelta) override;
		virtual void					Update(_float fTimeDelta) override;
		virtual void					LateUpdate(_float fTimeDelta) override;
		virtual HRESULT					Render() override;

	private:
		virtual _bool					UpdateStateFarRangeAttackMonster(_float fTimeDelta) override;

	private:
		virtual HRESULT					ReadyComponents() override;
		virtual HRESULT					ReadyPartObjects() override;


	private:
		_bool							IsTargetInAmingRange() {};

	private:
		virtual void					CheckTrailAlertPoint() override;


	public:
		static shared_ptr<Monster03>	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		virtual shared_ptr<GameObject>	Clone(void* pArg) override;
		~Monster03() override;
	};

}