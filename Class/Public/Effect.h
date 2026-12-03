#pragma once

#include "ToolDefines.h"
#include "AlphaObject.h"

namespace Engine
{

class Shader;
class Texture;
class VIBufferRect;

}
namespace Tool
{

class Effect final : public AlphaObject
{
private:
	Effect(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	Effect(const Effect& Prototype);
	virtual ~Effect() = default;

public:
	virtual HRESULT				InitializePrototype() override;
	virtual HRESULT				Initialize(void* pArg) override;
	virtual void				PriorityUpdate(_float fTimeDelta) override;
	virtual void				Update(_float fTimeDelta) override;
	virtual void				LateUpdate(_float fTimeDelta) override;
	virtual HRESULT				Render() override;

private:
	Shader*					shaderCom = nullptr;
	Texture*					textureCom = nullptr;
	VIBufferRect*				viBufferCom = nullptr;

private:
	_float						frame = 0.f;

private:
	HRESULT						ReadyComponents();
	HRESULT						BindShaderResources();

public:
	static Effect*				Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual GameObject*		Clone(void* pArg);
	virtual void				Free() override;
};

}