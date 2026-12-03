#pragma once
#include "GameObject.h"
#include "Transform.h"

namespace Engine
{

class Shader;

}
namespace Tool
{

class ToolCamera final : public GameObject
{
private:
	ToolCamera(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	ToolCamera(const ToolCamera& Prototype);
	virtual ~ToolCamera() override = default;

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

public:
	_vector					Get_Pos() { return transformCom->GetTransformState(Transform::STATE_POS); }
	
private:
	Shader*				shaderCom = nullptr;
	Shader*				shaderTempWaterCom = nullptr;
	_float4x4				viewMatrix{}, projMatrix{};

public:
	static ToolCamera*	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual GameObject*	Clone(void* pArg);
	virtual void			Free() override;
};

}