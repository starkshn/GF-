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

	class ToolPlayerWeapon final : public PartObject
	{
	public:
		typedef struct tool_player_weapon_desc : PartObject::PARTOBJECT_DESC
		{
			_uint*				pState;
			const _float4x4*	pSocketMatrix;
		}	TOOL_PLAYER_WEAPON_DESC;

	public:
		ToolPlayerWeapon(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		ToolPlayerWeapon(const ToolPlayerWeapon& Prototype);
	
	public:
		virtual HRESULT						InitializePrototype() override;
		virtual HRESULT						Initialize(void* pArg) override;
		virtual void						PriorityUpdate(_float fTimeDelta) override;
		virtual void						Update(_float fTimeDelta) override;
		virtual void						LateUpdate(_float fTimeDelta) override;
		virtual HRESULT						Render() override;
		virtual HRESULT						RenderShadow() override;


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
		static shared_ptr<ToolPlayerWeapon>	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		virtual shared_ptr<GameObject>		Clone(void* pArg);
		~ToolPlayerWeapon() override;
	};

}