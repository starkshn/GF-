#pragma once
#include "ToolDefines.h"
#include "GameObject.h"

namespace Engine
{

	class Shader;
	class Model;
	class ColBoundingBox;

}
namespace Tool
{

	class ToolDefaultMonster01 final : public GameObject
	{
	public:
		ToolDefaultMonster01(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		ToolDefaultMonster01(const ToolDefaultMonster01& Prototype);

	public:
		virtual HRESULT							InitializePrototype() override;
		virtual HRESULT							Initialize(void* pArg) override;
		virtual void							PriorityUpdate(_float fTimeDelta) override;
		virtual void							Update(_float fTimeDelta) override;
		virtual void							LateUpdate(_float fTimeDelta) override;
		virtual HRESULT							Render() override;

	private:
		HRESULT									CreateComponents();
		HRESULT									BindShaderResources();

	private:
		Shader*									shaderCom = nullptr;
		Model*									modelCom = nullptr;
		ColBoundingBox*							boundingBox = nullptr;

	public:
		static shared_ptr<ToolDefaultMonster01>	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		virtual shared_ptr<GameObject>			Clone(void* pArg);
		~ToolDefaultMonster01() override;

	};

}