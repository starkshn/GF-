#pragma once
#include "BaseObject.h"

namespace Engine
{

class Light;
class Shader;
class VIBufferRect;


class LightManager final : public BaseObject
{
private:
	LightManager(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual ~LightManager() override = default;

public:
	const LIGHT_DESC* GetLightDesc(_uint iIdx) const;

public:
	HRESULT					Initialize();
	HRESULT					AddLight(const LIGHT_DESC& LightDesc);
	HRESULT					Render(Shader* pShader, VIBufferRect* pVIBuffer);

public:
	_bool					IsActiveLight(const string& strLightName);
	void					ActiveLight(const string& strLightName);
	void					DeActiveLight(const string& strLightName);

	void					UpdateLightPos(const string& strLightName, _fvector vWorldPos);
	void					UpdatePointLightRange(const string& strLightName, _float fRange);

private:
	Light*					FindLight(const string& strLightName);
	
public:
	void					Clear(_uint iLevelID);

private:
	ID3D11Device*			device = nullptr;
	ID3D11DeviceContext*	deviceContext = nullptr;
	list<Light*>			lights;

public:
	static LightManager*	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual void			Free() override;
};

}