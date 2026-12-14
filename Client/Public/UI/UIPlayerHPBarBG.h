#pragma once
#include "ClientDefines.h"
#include "UIElement.h"

namespace Client
{

	class UIPlayerHPBarBG : public UIElement
	{
	public:
		UIPlayerHPBarBG(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		UIPlayerHPBarBG(const UIPlayerHPBarBG& Prototype);

	public:
		virtual HRESULT						InitializePrototype() override;
		virtual HRESULT						Initialize(void* pArg) override;
		virtual void						PriorityUpdate(_float fTimeDelta) override;
		virtual void						Update(_float fTimeDelta) override;
		virtual void						LateUpdate(_float fTimeDelta) override;
		virtual HRESULT						Render() override;

	private:
		HRESULT								BindShaderResources();
		HRESULT								ReadyComponents(void* pArg);

	public:
		static shared_ptr<UIPlayerHPBarBG>	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		virtual shared_ptr<GameObject>		Clone(void* pArg);
		~UIPlayerHPBarBG() override;
	};

}