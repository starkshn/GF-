#pragma once

#include "ClientDefines.h"
#include "GameObject.h"

namespace Engine
{
class Shader;
class Texture;
class VIBufferSkyBox;
}
namespace Client
{

class SkyBox final : public GameObject
{
private:
	SkyBox(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	SkyBox(const SkyBox& Prototype);
	virtual ~SkyBox() = default;

public:
	virtual HRESULT			InitializePrototype() override;
	virtual HRESULT			Initialize(void* pArg) override;
	virtual void			PriorityUpdate(_float fTimeDelta) override;
	virtual void			Update(_float fTimeDelta) override;
	virtual void			LateUpdate(_float fTimeDelta) override;
	virtual HRESULT			Render() override;
	
private:
	Shader*				shaderCom = { nullptr };
	Texture*				textureCom = { nullptr };
	VIBufferSkyBox*		viBufferCom = { nullptr };

private:
	HRESULT					ReadyComponents();
	HRESULT					BindShaderResources();

public:
	static SkyBox*			Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual GameObject*	Clone(void* pArg);
	virtual void			Free() override;

};

}