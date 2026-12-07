#pragma once
#include "ToolDefines.h"
#include "GameObject.h"

namespace Engine
{

	class Collider;

}
namespace Tool
{

	class AABB final : public GameObject
	{
	public:
		AABB(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		AABB(const AABB& Prototype);

	public:
		virtual HRESULT					InitializePrototype() override;
		virtual HRESULT					Initialize(void* pArg) override;
		virtual void					PriorityUpdate(_float fTimeDelta) override;
		virtual void					Update(_float fTimeDelta) override;
		virtual void					LateUpdate(_float fTimeDelta) override;
		virtual HRESULT					Render() override;

	private:
		HRESULT							ReadyComponents();


	private:
		Collider*						colliderCom = nullptr;

	public:
		static shared_ptr<AABB>			Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		virtual shared_ptr<GameObject>	Clone(void* pArg);
		~AABB() override;
	};

}