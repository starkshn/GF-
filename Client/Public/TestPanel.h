#pragma once
#include "ClientDefines.h"
#include "UIPanel.h"

namespace Client
{

	class TestPanel final : public UIPanel
	{
	public:
		TestPanel(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		TestPanel(const TestPanel& Prototype);

	public:
		virtual HRESULT					InitializePrototype() override;
		virtual HRESULT					Initialize(void* pArg) override;
		virtual void					PriorityUpdate(_float fTimeDelta) override;
		virtual void					Update(_float fTimeDelta) override;
		virtual void					LateUpdate(_float fTimeDelta) override;
		virtual HRESULT					Render() override;

	private:
		HRESULT							BindShaderResources();
		HRESULT							ReadyComponents(void* pArg);

	public:
		static shared_ptr<TestPanel>	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		virtual shared_ptr<GameObject>	Clone(void* pArg);
		~TestPanel() override;
	
	};

}