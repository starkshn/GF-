#pragma once
#include "EngineDefines.h"
#include "UIParent.h"

namespace Engine
{

class ENGINE_API UIElement : public UIParent
{



protected:
	UIElement(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	UIElement(const UIElement& Prototype);
	virtual ~UIElement() override = default;

public:
	virtual HRESULT				InitializePrototype() override;
	virtual HRESULT				Initialize(void* pArg) override;

	

public:
	virtual	UIElement*			Clone(void* pArg) abstract;
	virtual	void				Free() override;
};

}