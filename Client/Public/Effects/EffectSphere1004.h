#pragma once
#include "ClientDefines.h"
#include "Effect.h"

namespace Engine
{

	class Shader;
	class Model;
	class Texture;

}
namespace Client
{

	class EffectSphere1004 final : public Effect
	{
	public:
		EffectSphere1004(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		EffectSphere1004(const EffectSphere1004& Prototype);

	public:
		virtual HRESULT						InitializePrototype() override;
		virtual HRESULT						Initialize(void* pArg) override;
		virtual void						PriorityUpdate(_float fTimeDelta) override;
		virtual void						Update(_float fTimeDelta) override;
		virtual void						LateUpdate(_float fTimeDelta) override;
		virtual HRESULT						Render() override;


	private:
		Texture*							noiseTex = nullptr;
		Texture*							diffuseTex = nullptr;

	private:
		virtual HRESULT						ReadyComponents() override;
		virtual HRESULT						BindShaderResources() override;

	public:
		static shared_ptr<EffectSphere1004>	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		virtual shared_ptr<GameObject>		Clone(void* pArg);
		~EffectSphere1004() override;
	};

}