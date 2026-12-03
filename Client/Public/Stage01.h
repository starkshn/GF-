#pragma once
#include "ClientDefines.h"
#include "GameObject.h"

namespace Engine
{

class Shader;
class Model;

}
namespace Client
{

class Stage01 final : public GameObject
{
private:
	Stage01(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	Stage01(const Stage01& Prototype);
	virtual ~Stage01() override = default;

public:
	virtual HRESULT			InitializePrototype() override;
	virtual HRESULT			Initialize(void* pArg) override;
	virtual void			PriorityUpdate(_float fTimeDelta) override;
	virtual void			Update(_float fTimeDelta) override;
	virtual void			LateUpdate(_float fTimeDelta) override;
	virtual HRESULT			Render() override;

private:
	HRESULT					ReadyComponents();
	HRESULT					BindShaderResources();

private:
	Shader* shaderCom = nullptr;
	Model* modelCom = nullptr;

public:
	static Stage01*	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual GameObject*	Clone(void* pArg);
	virtual void			Free() override;
};

}