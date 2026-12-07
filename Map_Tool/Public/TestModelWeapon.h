#pragma once

#include "PartObject.h"
#include "Model.h"

namespace Engine
{

	class Shader;
	class Model;
	class Collider;

}
namespace Tool
{

	class TestModelWeapon final : public PartObject
	{
	public:
		typedef struct testmodelweapon_desc : PartObject::PARTOBJECT_DESC
		{
			_uint*				pState;
			const _float4x4*	pSocketMatrix;
		}	TESTMODELWEAPON_DESC;

	public:
		TestModelWeapon(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		TestModelWeapon(const TestModelWeapon& Prototype);
	
	public:
		virtual HRESULT						InitializePrototype() override;
		virtual HRESULT						Initialize(void* pArg) override;
		virtual void						PriorityUpdate(_float fTimeDelta) override;
		virtual void						Update(_float fTimeDelta) override;
		virtual void						LateUpdate(_float fTimeDelta) override;
		virtual HRESULT						Render() override;

	private:
		Shader*								shaderCom = nullptr;
		Model*								modelCom = nullptr;
		Collider*							colliderCom = nullptr;

	private:
		_uint*								state = { nullptr };
		const _float4x4*					socketMatrix = { nullptr };

	private:
		HRESULT								ReadyComponents();
		HRESULT								BindShaderResources();

	public:
		static shared_ptr<TestModelWeapon>	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		virtual shared_ptr<GameObject>		Clone(void* pArg);
		~TestModelWeapon() override;
	};

}