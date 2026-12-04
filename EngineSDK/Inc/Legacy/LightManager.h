#pragma once
#include "BaseObject.h"

BEGIN(Engine)

class Light;


class LightManager final : public BaseObject
{
private:
	LightManager(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual ~LightManager() override = default;

public:
	const LIGHT_DESC*		GetLightDesc(_uint iIdx) const;
	
public:
	HRESULT					Initialize();
	HRESULT					Add_Light(const LIGHT_DESC& LightDesc);

private:
	ID3D11Device*			device = nullptr;
	ID3D11DeviceContext*	deviceContext = nullptr;
	list<Light*>			lights;

public:
	static LightManager*	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual void			Free() override;
};

END