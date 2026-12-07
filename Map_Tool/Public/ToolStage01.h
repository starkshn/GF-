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

	class ToolStage01 final : public GameObject
	{
	public:
		ToolStage01(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		ToolStage01(const ToolStage01& Prototype);

	public:
		virtual HRESULT					InitializePrototype() override;
		virtual HRESULT					Initialize(void* pArg) override;
		virtual void					PriorityUpdate(_float fTimeDelta) override;
		virtual void					Update(_float fTimeDelta) override;
		virtual void					LateUpdate(_float fTimeDelta) override;
		virtual HRESULT					Render() override;

	public:
		_vector							FindHitPos(_fvector vOriginPos, _fvector vRayDir, _float vDist);

	private:
		HRESULT							ReadyComponents();
		HRESULT							BindShaderResources();

	private:
		Shader*							shaderCom = nullptr;
		Model*							modelCom = nullptr;

	public:
		static shared_ptr<ToolStage01>	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		virtual shared_ptr<GameObject>	Clone(void* pArg);
		~ToolStage01() override;
	};

}