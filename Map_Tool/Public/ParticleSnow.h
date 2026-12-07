#pragma once
#include "ToolDefines.h"
#include "GameObject.h"


namespace Engine
{

	class VIBufferParticleRect;
	class Texture;
	class Shader;

}
namespace Tool
{

	class ParticleSnow final : public GameObject
	{
	public:
		ParticleSnow(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		ParticleSnow(const ParticleSnow& Prototype);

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
		VIBufferParticleRect*			viBufferCom = nullptr;

	private:
		HRESULT							ReadyComponents();
		HRESULT							BindShaderResources();

	public:
		static shared_ptr<ParticleSnow>	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		virtual shared_ptr<GameObject>	Clone(void* pArg);
		~ParticleSnow() override;
	};

}