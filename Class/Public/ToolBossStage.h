#pragma once
#include "ToolDefines.h"
#include "GameObject.h"

namespace Engine
{

	class Shader;
	class Model;

}
namespace Tool
{

	class ToolBossStage final : public GameObject
	{
	public:
		ToolBossStage(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		ToolBossStage(const ToolBossStage& Prototype);

	public:
		virtual HRESULT						InitializePrototype() override;
		virtual HRESULT						Initialize(void* pArg) override;
		virtual void						PriorityUpdate(_float fTimeDelta) override;
		virtual void						Update(_float fTimeDelta) override;
		virtual void						LateUpdate(_float fTimeDelta) override;
		virtual HRESULT						Render() override;

	private:
		HRESULT								CreateComponents();
		HRESULT								BindShaderResources();

	private:
		Shader*								shaderCom = nullptr;
		Model*								modelCom = nullptr;

	public:
		static shared_ptr<ToolBossStage>	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		virtual shared_ptr<GameObject>		Clone(void* pArg);
		~ToolBossStage() override;
	};

}