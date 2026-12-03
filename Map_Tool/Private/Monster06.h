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

class Monster06 final : public GameObject
{
private:
	Monster06(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	Monster06(const Monster06& Prototype);
	virtual ~Monster06() override = default;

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
	Shader* shaderCom = nullptr;
	Model* modelCom = nullptr;
	ColBoundingBox* boundingBox = nullptr;

public:
	static Monster06* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual GameObject* Clone(void* pArg);
	virtual void			Free() override;
};

}