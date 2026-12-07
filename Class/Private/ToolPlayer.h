#pragma once
#include "ToolDefines.h"
#include "ContainerObject.h"

namespace Engine
{

	class ColBoundingBox;	// Picking¿ë
	class Collider;

}
namespace Tool
{

	class ToolPlayer final : public ContainerObject
	{
	public:
		enum COLLIDER { COLL_AABB, COLL_OBB, COLL_SPHERE, COLL_END };
		enum PARTOBJECT { PART_BODY, PART_WEAPON, PART_EFFECT, PART_END };
		enum STATE
		{
			STATE_RESET = 0,
			STATE_IDLE = 0x00000001,
			STATE_WALK = STATE_IDLE << 1,
			STATE_ATTACK = STATE_IDLE << 2,
		};

	public:
		ToolPlayer(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		ToolPlayer(const ToolPlayer& Prototype);

	public:
		virtual HRESULT					InitializePrototype() override;
		virtual HRESULT					Initialize(void* pArg) override;
		virtual void					PriorityUpdate(_float fTimeDelta) override;
		virtual void					Update(_float fTimeDelta) override;
		virtual void					LateUpdate(_float fTimeDelta) override;
		virtual HRESULT					Render() override;

	private:
		_uint							state = { STATE_IDLE };
		Collider*						colliderCom[COLL_END] = { nullptr, nullptr, nullptr };

	private:
		ColBoundingBox*					boundingBox = nullptr;
		_bool							picked = false;

	private:
		HRESULT							ReadyComponents();
		HRESULT							ReadyPartObjects();

	public:
		static shared_ptr<ToolPlayer>	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		virtual shared_ptr<GameObject>	Clone(void* pArg);
		~ToolPlayer() override;

	};

}