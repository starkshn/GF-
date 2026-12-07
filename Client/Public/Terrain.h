#pragma once
#include "ClientDefines.h"
#include "GameObject.h"


namespace Engine
{

	class Shader;
	class Texture;
	class VIBufferTerrain;
	class Navigation;

}
namespace Client
{

	class Terrain final : public GameObject
	{
	public:
		enum TEXTURETYPE { TYPE_DIFFUSE, TYPE_MASK, TYPE_BRUSH, TYPE_END };

	public:
		Terrain(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		Terrain(const Terrain& Prototype);

	public:
		virtual HRESULT					InitializePrototype() override;
		virtual HRESULT					Initialize(void* pArg) override;
		virtual void					PriorityUpdate(_float fTimeDelta) override;
		virtual void					Update(_float fTimeDelta) override;
		virtual void					LateUpdate(_float fTimeDelta) override;
		virtual HRESULT					Render() override;

	private:
		Shader*							shaderCom = nullptr;
		Texture*						textureCom[TYPE_END] = { nullptr, nullptr, nullptr };
		VIBufferTerrain*				viBufferCom = nullptr;
		Navigation*						navigationCom = nullptr;
		Navigation*						navigationComS2 = nullptr;
		Navigation*						navigationComS3 = nullptr;

	private:
		HRESULT							CreateComponents();
		HRESULT							BindShaderResources();

	public:
		static shared_ptr<Terrain>		Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		virtual shared_ptr<GameObject>	Clone(void* pArg) override;
		~Terrain() override;
	};

}