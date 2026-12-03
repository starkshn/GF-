#pragma once

#include "PartObject.h"
#include "Model.h"
namespace Engine
{

class Shader;
class Collider;

}
namespace Tool
{

class TestModelBody final : public PartObject
{
public:
	typedef struct testmodelbody_desc : public PARTOBJECT_DESC
	{

		_uint* pState;

	} TESTMODELBODY_DESC;

private:
	TestModelBody(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	TestModelBody(const TestModelBody& Prototype);
	virtual ~TestModelBody() = default;



public:
	virtual HRESULT				InitializePrototype() override;
	virtual HRESULT				Initialize(void* pArg) override;
	virtual void				PriorityUpdate(_float fTimeDelta) override;
	virtual void				Update(_float fTimeDelta) override;
	virtual void				LateUpdate(_float fTimeDelta) override;
	virtual HRESULT				Render() override;

public:
	const _float4x4*			GetBoneCombiedMatrix(const _char* pBoneName) const { return modelCom->GetBoneCombinedMatrix(pBoneName); }

private:
	Shader*					shaderCom = nullptr;
	Model*						modelCom = nullptr ;
	Collider*					colliderCom = nullptr;

private:
	_uint*						state = { nullptr };

private:
	HRESULT						ReadyComponents();
	HRESULT						BindShaderResources();

public:
	static TestModelBody*		Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual GameObject*		Clone(void* pArg);
	virtual void				Free() override;
};

}