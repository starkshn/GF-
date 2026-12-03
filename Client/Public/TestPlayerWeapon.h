#pragma once

#include "ClientDefines.h"
#include "PartObject.h"



namespace Engine
{

class Shader;
class Model;

}
namespace Client
{

class TestPlayerWeapon final : public PartObject
{
public:
	typedef struct weapon_desc : PartObject::PARTOBJECT_DESC
	{
		_uint* pState;
		const _float4x4* pSocketMatrix;
	}	TESTWEAPON_DESC;

private:
	TestPlayerWeapon(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	TestPlayerWeapon(const TestPlayerWeapon& Prototype);
	virtual ~TestPlayerWeapon() = default;

public:
	virtual HRESULT					InitializePrototype() override;
	virtual HRESULT					Initialize(void* pArg) override;
	virtual void					PriorityUpdate(_float fTimeDelta) override;
	virtual void					Update(_float fTimeDelta) override;
	virtual void					LateUpdate(_float fTimeDelta) override;
	virtual HRESULT					Render() override;

private:
	Shader*						shaderCom = { nullptr };
	Model*							modelCom = { nullptr };

private:
	_uint*							state = { nullptr };
	const _float4x4*				socketMatrix = { nullptr };

private:
	HRESULT							ReadyComponents();
	HRESULT							BindShaderResources();

public:
	static TestPlayerWeapon*		Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual GameObject*			Clone(void* pArg);
	virtual void					Free() override;


};

}