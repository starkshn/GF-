#pragma once
#include "ClientDefines.h"
#include "InterTrigger.h"
#include "InterMoveEndPos.h"

namespace Client
{

	class InterMove final : public InterTrigger
	{
	public:
		enum INTER_MOVE_TYPE { DEFAULT_MOVE, MOVE_BOSS, MOVE_NONE, };
		enum INTER_MOVE_IDX { S1_TO_S2, S2_TO_S3, S_BOSS, IDX_END};

	public:
		typedef struct inter_move_desc : public INTER_TRIGGER_DESC
		{

			_float3	vMoveEndPos;

		} INTER_MOVE_DESC;

	public:
		InterMove(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		InterMove(const InterMove& Prototype);

	public:
		virtual HRESULT					InitializePrototype() override;
		virtual HRESULT					Initialize(void* pArg) override;
		virtual void					PriorityUpdate(_float fTimeDelta) override;
		virtual void					Update(_float fTimeDelta) override;
		virtual void					LateUpdate(_float fTimeDelta) override;
		virtual HRESULT					Render() override;

	public:
		void							SetInterMoveEndPos(InterMoveEndPos* pInterMoveEndPos) { interMoveEndPos = pInterMoveEndPos ; }
		void							SetInterMoveIdx(INTER_MOVE_IDX eType) { interMoveIdx = eType; }

	private:
		void							MovePlayerToEndPos();

		void							ShowUI();
		void							CloseUI();

	private:
		void							DeActivePointLightsAndTorchEffect();

	private:
		_float3							moveEndPos = { 0.f, 0.f, 0.f };
		InterMoveEndPos*				interMoveEndPos = nullptr;
		INTER_MOVE_TYPE					interMoveType = MOVE_NONE;
		INTER_MOVE_IDX					interMoveIdx = IDX_END;

	private:
		_bool							interWithPlayer = false;

	private:
		virtual HRESULT					ReadyComponents() override;
		virtual HRESULT					ReadyComponents(void* pArg) override;

	public:
		static shared_ptr<InterMove>	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		virtual shared_ptr<GameObject>	Clone(void* pArg);
		~InterMove() override;
	};

}