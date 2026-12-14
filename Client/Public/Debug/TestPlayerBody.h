#pragma once
#include "ClientDefines.h"
#include "PartObject.h"
#include "Model.h"

namespace Engine
{

	class Shader;

}
namespace Client
{

	class TestPlayerBody final: public PartObject
	{
	public:
		typedef struct testplayerbody_decs : public PARTOBJECT_DESC
		{
			_uint*	pState;

		} TESTPLAYERBODY_DESC;

	public:
		TestPlayerBody(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		TestPlayerBody(const TestPlayerBody& Prototype);

	public:
		virtual HRESULT						InitializePrototype() override;
		virtual HRESULT						Initialize(void* pArg) override;
		virtual void						PriorityUpdate(_float fTimeDelta) override;
		virtual void						Update(_float fTimeDelta) override;
		virtual void						LateUpdate(_float fTimeDelta) override;
		virtual HRESULT						Render() override;

	public:
		const _float4x4*					GetBoneCombiedMatrix(const _char* pBoneName) const { return modelCom->GetBoneCombinedMatrix(pBoneName); }

	private:
		Shader*								shaderCom = { nullptr };
		Model*								modelCom = { nullptr };

	private:
		_uint*								state = { nullptr };

	private:
		HRESULT								ReadyComponents();
		HRESULT								BindShaderResources();

	public:
		static shared_ptr<TestPlayerBody>	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		virtual shared_ptr<GameObject>		Clone(void* pArg);
		~TestPlayerBody() override;
	};

}