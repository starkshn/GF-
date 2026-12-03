#pragma once
#include "ClientDefines.h"
#include "GameObject.h"

namespace Engine
{

class Shader;
class Model;
class Texture;

}
namespace Client
{


class TestEffect final : public GameObject
{
private:
	TestEffect(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	TestEffect(const TestEffect& Prototype);
	virtual ~TestEffect() override = default;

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
	_float						maxLifeTime = 2.f;
	_float						curLifeTime = 0.f;
	_float						accLifeTime = 0.f;

private:
	Shader* shaderCom = nullptr;
	Model* modelCom = nullptr;
	Texture* textureCom = nullptr;
	Texture* textureColorCom = nullptr;

public:
	static TestEffect* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual GameObject* Clone(void* pArg);
	virtual void			Free() override;
};

}