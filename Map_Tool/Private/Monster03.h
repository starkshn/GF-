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

class Monster03 final : public GameObject
{
private:
	Monster03(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	Monster03(const Monster03& Prototype);
	virtual ~Monster03() override = default;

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
	static Monster03*		Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual GameObject*	Clone(void* pArg);
	virtual void			Free() override;
};

}