#pragma once
#include "ToolDefines.h"
#include "GameObject.h"

namespace Engine
{

class Shader;
class Model;
class ColBoundingBox;

}
namespace Tool
{

class Monster08 final : public GameObject
{
private:
	Monster08(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	Monster08(const Monster08& Prototype);
	virtual ~Monster08() override = default;

public:
	virtual HRESULT			InitializePrototype() override;
	virtual HRESULT			Initialize(void* pArg) override;
	virtual void			PriorityUpdate(_float fTimeDelta) override;
	virtual void			Update(_float fTimeDelta) override;
	virtual void			LateUpdate(_float fTimeDelta) override;
	virtual HRESULT			Render() override;

private:
	HRESULT					Ready_Components();
	HRESULT					Bind_ShaderResources();

private:
	Shader*				shaderCom = nullptr;
	Model*					modelCom = nullptr;
	ColBoundingBox*		boundingBox = nullptr;

public:
	static Monster08*		Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual GameObject*	Clone(void* pArg);
	virtual void			Free() override;
};

}