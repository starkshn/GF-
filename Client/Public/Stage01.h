#pragma once
#include "ClientDefines.h"
#include "GameObject.h"

namespace Engine
{

	class Shader;
	class Model;

}
namespace Client
{

	class Stage01 final : public GameObject
	{
	public:
		Stage01(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		Stage01(const Stage01& Prototype);

	public:
		virtual HRESULT					InitializePrototype() override;
		virtual HRESULT					Initialize(void* pArg) override;
		virtual void					PriorityUpdate(_float fTimeDelta) override;
		virtual void					Update(_float fTimeDelta) override;
		virtual void					LateUpdate(_float fTimeDelta) override;
		virtual HRESULT					Render() override;

	private:
		HRESULT							ReadyComponents();
		HRESULT							BindShaderResources();

	private:
		Shader*							shaderCom = nullptr;
		Model*							modelCom = nullptr;

	public:
		static shared_ptr<Stage01>		Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		virtual shared_ptr<GameObject>	Clone(void* pArg);
		~Stage01() override;
	};

}