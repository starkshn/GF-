#pragma once
#include "ClientDefines.h"
#include "GameObject.h"

namespace Engine
{

class Shader;
class Model;
class Navigation;

}
namespace Client
{

class BossStage final : public GameObject
{
private:
	BossStage(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	BossStage(const BossStage& Prototype);
	virtual ~BossStage() override = default;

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
	Shader*				shaderCom = nullptr;
	Model*					modelCom = nullptr;
	Navigation*			navMesh = nullptr;

public:
	static BossStage*		Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual GameObject*	Clone(void* pArg);
	virtual void			Free() override;
};

}