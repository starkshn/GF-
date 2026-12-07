#pragma once
#include "ToolDefines.h"
#include "GameObject.h"

namespace Engine
{

	class Collider;

}
namespace Tool
{

	class InterMoveTool : public GameObject
	{
	public:
		InterMoveTool(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		InterMoveTool(const InterMoveTool& Prototype);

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

	private:
		HRESULT								ReadyComponents();


	private:
		Collider*							colliderCom = nullptr;
		_bool								used = false;

	public:
		static shared_ptr<InterMoveTool>	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		virtual shared_ptr<GameObject>		Clone(void* pArg);
		~InterMoveTool() override;
	};

}