#pragma once
#include "ToolDefines.h"
#include "GameObject.h"
#include "Model.h"

namespace Engine
{

	class Shader;
	class ColBoundingBox;
	class Collider;
	class Navigation;

}
namespace Tool
{

	class ToolPlayer final : public GameObject
	{
	public:
		ToolPlayer(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		ToolPlayer(const ToolPlayer& Prototype);

	public:
		virtual HRESULT					InitializePrototype() override;
		virtual HRESULT					Initialize(void* pArg) override;
		virtual void					PriorityUpdate(_float fTimeDelta) override;
		virtual void					Update(_float fTimeDelta) override;
		virtual void					LateUpdate(_float fTimeDelta) override;
		virtual HRESULT					Render() override;

	private:
		HRESULT							CreateComponents();
		HRESULT							BindShaderResources();

	public:
		_uint							Get_NumModels() { return numModels; }
		void							Increase_ModelNum() { if (currentModelIndex + 1 < numModels) ++currentModelIndex; }
		void							Decrease_ModelNum() {  if (currentModelIndex - 1 >= 0) --currentModelIndex; }
		Model*							Get_CurrentModel() { return modelComs[currentModelIndex]; }
	

	private:
		Shader*							shaderCom = nullptr;
		vector<Model*>					modelComs;
		Collider*						colliderCom = nullptr;
		ColBoundingBox*					boundingBox = nullptr;
		Navigation*						navCom = nullptr;

	private:
		_int							currentModelIndex = 0;
		_int							numModels = 8;

	public:
		static shared_ptr<ToolPlayer>	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		virtual shared_ptr<GameObject>	Clone(void* pArg);
		~ToolPlayer() override;
	};

}