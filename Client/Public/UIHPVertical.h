#pragma once
#include "ClientDefines.h"
#include "UIElement.h"

namespace Client
{

	class UIHPVertical final : public UIElement
	{
	public:
		UIHPVertical(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		UIHPVertical(const UIHPVertical& Prototype);

	public:
		virtual HRESULT					InitializePrototype() override;
		virtual HRESULT					Initialize(void* pArg) override;
		virtual void					PriorityUpdate(_float fTimeDelta) override;
		virtual void					Update(_float fTimeDelta) override;
		virtual void					LateUpdate(_float fTimeDelta) override;
		virtual HRESULT					Render() override;


	private:
		const _float					scalingTimeMax = 0.2f;
		_float							acc = 0.f;
		_bool							once = 1;
		_float							accReal = 0;

	private:
		HRESULT							BindShaderResources();
		HRESULT							ReadyComponents(void* pArg);

	public:
		static shared_ptr<UIHPVertical>	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		virtual shared_ptr<GameObject>	Clone(void* pArg);
		~UIHPVertical() override;
	};

}