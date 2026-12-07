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

	class ToolPlayerBody final : public PartObject
	{
	public:
		typedef struct tool_player_body_desc : public PARTOBJECT_DESC
		{

			_uint*	pState;

		} TOOL_PLAYER_BODY_DESC;

	public:
		ToolPlayerBody(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		ToolPlayerBody(const ToolPlayerBody& Prototype);



	public:
		virtual HRESULT						InitializePrototype() override;
		virtual HRESULT						Initialize(void* pArg) override;
		virtual void						PriorityUpdate(_float fTimeDelta) override;
		virtual void						Update(_float fTimeDelta) override;
		virtual void						LateUpdate(_float fTimeDelta) override;
		virtual HRESULT						Render() override;
		virtual HRESULT						RenderShadow() override;

	public:
		const _float4x4*					GetBoneCombiedMatrix(const _char* pBoneName) const { return modelCom->GetBoneCombinedMatrix(pBoneName); }

	private:
		Shader*								shaderCom = nullptr;
		Model*								modelCom = nullptr ;
		Collider*							colliderCom = nullptr;

	private:
		_uint*								state = { nullptr };

	private:
		HRESULT								ReadyComponents();
		HRESULT								BindShaderResources();

	public:
		static shared_ptr<ToolPlayerBody>	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		virtual shared_ptr<GameObject>		Clone(void* pArg);
		~ToolPlayerBody() override;
	};

}