#pragma once
#include "ToolDefines.h"
#include "GameObject.h"

namespace Engine
{

	class Shader;
	class VIBufferTempWater;
	class Texture;

}
namespace Tool
{

	class TempWater final : public GameObject
	{
	public:
		TempWater(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		TempWater(const TempWater& Prototype);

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
		void							ResetVtxCnt(_int iCntX, _int iCntZ);

	
		void							Set_Light_Direction(_fvector vLDir) { lightDir = vLDir;  }
		void							Set_Light_Diffuse(_fvector vAmbientLightColor) { ambientLightColor = vAmbientLightColor; }
		void							Set_Light_Ambient(_fvector vAmbientMaterial) { ambientMaterial = vAmbientMaterial; }

	private:
		Shader*							shaderCom = nullptr;
		VIBufferTempWater*				viBufferCom = nullptr;
		Texture*						textureCom = nullptr;

		_vector							lightDir = { 0.f, 1.f, 0.f };
		_vector							ambientLightColor = { 1.f, 1.f, 1.f };
		_vector							ambientMaterial = { 1.f, 1.f, 1.f };

	public:
		static shared_ptr<TempWater>	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		virtual shared_ptr<GameObject>	Clone(void* pArg);
		~TempWater() override;
	};

}