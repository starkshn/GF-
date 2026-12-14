#pragma once
#include "ClientDefines.h"
#include "MonsterBase.h"
#include "MonsterBody01.h"

namespace Engine
{

	class Collider;

}
namespace Client
{

	class Monster01 final : public MonsterBase
	{
	public:

		enum ATTACK_INDEX
		{
			ATTACK_DEFAULT = 0, // ÈÖµÎ¸£±â
			ATTACK_STAB = 1,	// Âî¸£±â
		};

	public:
		Monster01(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		Monster01(const Monster01& Prototype);

	public:
		virtual HRESULT					InitializePrototype() override;
		virtual HRESULT					Initialize(void* pArg) override;
		virtual void					PriorityUpdate(_float fTimeDelta) override;
		virtual void					Update(_float fTimeDelta) override;
		virtual void					LateUpdate(_float fTimeDelta) override;
		virtual HRESULT					Render() override;

	private:
		virtual _bool					UpdateStateCloseRangeAttackMonster(_float fTimeDelta) override;


	private:
		virtual void					CheckTrailAlertPoint() override;
		virtual void					EndTrailEffect() override;

	private:
		virtual HRESULT					ReadyComponents() override;
		virtual HRESULT					ReadyPartObjects() override;


	public:
		static shared_ptr<Monster01>	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		virtual shared_ptr<GameObject>	Clone(void* pArg) override;
		~Monster01() override;
	};

}