#pragma once
#include "BaseObject.h"

namespace Engine
{

class Shader;
class VIBufferRect;

class Light final : public BaseObject
{
private:
	Light(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual ~Light() override = default;

public:
	const LIGHT_DESC*		GetLightDesc() const { return &lightDesc; }

public:
	HRESULT					Initialize(const LIGHT_DESC& LightDesc);
	HRESULT					Render(Shader* pShader, VIBufferRect* pVIBuffer);

public:
	_bool					IsActive() { return active; }
	void					ActiveLight() { active = true; }
	void					DeActiveLight() { active = false; }

	void					SetPointLightRange(_float fRange) { lightDesc.fRange = fRange; }
	void					SetPointLightPos(_fvector vWorldPos) { XMStoreFloat4(&lightDesc.vPosition, vWorldPos); }

private:
	ID3D11Device*			device = { nullptr };
	ID3D11DeviceContext*	deviceContext = { nullptr };
	LIGHT_DESC				lightDesc{};

private:
	_bool					active = true;
	_float					maxActiveTime = 0.f;
	_float					curActivetime = 0.f;

public:
	static Light*			Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, const LIGHT_DESC& LightDesc);
	virtual void			Free() override;
};

}