#pragma once
#include "EngineDefines.h"
#include "UIParent.h"

namespace Engine
{

class ENGINE_API UIOrtho abstract : public UIParent
{
protected:
	UIOrtho(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	UIOrtho(const UIOrtho& Prototype);
	virtual ~UIOrtho() override = default;

public:
	virtual HRESULT			InitializePrototype() override;
	virtual HRESULT			Initialize(void* pArg) override;

public:
	virtual	UIOrtho*		Clone(void* pArg) abstract;
	virtual	void			Free() override;
};

}