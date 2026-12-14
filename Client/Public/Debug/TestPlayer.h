#pragma once

#include "ClientDefines.h"
#include "ContainerObject.h"

namespace Client
{

	class TestPlayer final : public ContainerObject
	{
	public:
		enum PARTOBJECT { PART_BODY, PART_WEAPON, PART_EFFECT, PART_END };
		enum STATE
		{
			STATE_RESET = 0,
			STATE_IDLE = 0x00000001,
			STATE_WALK = STATE_IDLE << 1,
			STATE_ATTACK = STATE_IDLE << 2,
		};

	public:
		TestPlayer(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		TestPlayer(const TestPlayer& Prototype);

	public:
		virtual HRESULT					InitializePrototype() override;
		virtual HRESULT					Initialize(void* pArg) override;
		virtual void					PriorityUpdate(_float fTimeDelta) override;
		virtual void					Update(_float fTimeDelta) override;
		virtual void					LateUpdate(_float fTimeDelta) override;
		virtual HRESULT					Render() override;

	private:
		_uint							state = { STATE_IDLE };
	
	private:
		HRESULT							CreateComponents();
		HRESULT							Ready_PartObjects();

	public:
		static shared_ptr<TestPlayer>	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		virtual shared_ptr<GameObject>	Clone(void* pArg) override;
		~TestPlayer() override;
	};

}