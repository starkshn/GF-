#pragma once
#include "GameObject.h"
#include "ToolDefines.h"

namespace Engine
{

	class Shader;
	class Texture;
	class VIBufferTerrain;

}
namespace Tool
{

	class ToolTerrain final : public GameObject
	{
	public:
		ToolTerrain(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		ToolTerrain(const ToolTerrain& Prototype);

	public:
		virtual HRESULT					InitializePrototype() override;
		virtual HRESULT					Initialize(void* pArg) override;
		virtual void					PriorityUpdate(_float fTimeDelta) override;
		virtual void					Update(_float fTimeDelta) override;
		virtual void					LateUpdate(_float fTimeDelta) override;
		virtual HRESULT					Render() override;

	private:
		Shader*							shaderCom = nullptr;
		Texture*						textureCom = nullptr;
		VIBufferTerrain*				viBufferCom = nullptr;

	private:
		HRESULT							ReadyComponents();
		HRESULT							BindShaderResources();

	public:
		_bool							Picking(_int iScreenX, _int iScreenY, _float4& vPickPos, _float& fDistance);

	public:
		static shared_ptr<ToolTerrain>	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		virtual shared_ptr<GameObject>	Clone(void* pArg) override;
		~ToolTerrain() override;
	};

}