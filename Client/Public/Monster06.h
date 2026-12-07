#pragma once
#include "ClientDefines.h"
#include "MonsterBase.h"
#include "MonsterBody02.h"

namespace Engine
{

	class Collider;

}
namespace Client
{

	class Monster06 final : public MonsterBase
	{
	public:
		enum ATTACK_INDEX
		{
			ATTACK_DEFAULT = 0, ATTACK_RUSH = 1, ATTACK_END = 2,
		};

	public:
		Monster06(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		Monster06(const Monster06& Prototype);

	public:
		virtual HRESULT					InitializePrototype() override;
		virtual HRESULT					Initialize(void* pArg) override;
		virtual void					PriorityUpdate(_float fTimeDelta) override;
		virtual void					Update(_float fTimeDelta) override;
		virtual void					LateUpdate(_float fTimeDelta) override;
		virtual HRESULT					Render() override;

		virtual _bool					UpdateStateCloseRangeAttackMonster(_float fTimeDelta) override;

	private:
		virtual HRESULT					ReadyComponents() override;
		virtual HRESULT					ReadyPartObjects() override;

		virtual void					CheckTrailAlertPoint() override;


	private:
		const _float					rushTime = 0.3f;
		_float							rushAcctime = 0.f;
		_float							rushSpeed = 3.f;

	public:
		static shared_ptr<Monster06>	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		virtual shared_ptr<GameObject>	Clone(void* pArg) override;
		~Monster06() override;
	};

}