#pragma once
#include "ClientDefines.h"
#include "UIElement.h"

namespace Client
{

	class UIPlayerTex final : public UIElement
	{
	public:
		UIPlayerTex(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		UIPlayerTex(const UIPlayerTex& Prototype);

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
		static shared_ptr<UIPlayerTex>	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		virtual shared_ptr<GameObject>	Clone(void* pArg);
		~UIPlayerTex() override;
	};

}