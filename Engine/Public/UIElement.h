#pragma once
#include "EngineDefines.h"
#include "UIParent.h"

namespace Engine
{

	class ENGINE_API UIElement : public UIParent
	{



	public:
		UIElement(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		UIElement(const UIElement& Prototype);

	public:
		virtual HRESULT					InitializePrototype() override;
		virtual HRESULT					Initialize(void* pArg) override;

	

	public:
		virtual shared_ptr<GameObject>	Clone(void* pArg) abstract;
		~UIElement() override;
	};

}