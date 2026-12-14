#pragma once
#include "ClientDefines.h"
#include "UIObject.h"

namespace Engine
{

	class Shader;
	class VIBufferRect;
	class Texture;

}
namespace Client
{

	class BackGround final : public UIObject
	{
	public:
		typedef struct BackGroundDesc : public UIObject::UI_OBJECT_DESC
		{
		
		} BACKGROUND_DESC;

	public:
		BackGround(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		BackGround(const BackGround& Prototype);

	public:
		virtual HRESULT					InitializePrototype() override;
		virtual HRESULT					Initialize(void* pArg) override;
		virtual void					PriorityUpdate(_float fTimeDelta) override;
		virtual void					Update(_float fTimeDelta) override;
		virtual void					LateUpdate(_float fTimeDelta) override;
		virtual HRESULT					Render() override;

	private:
		HRESULT							CreateComponents();
		HRESULT							BindShaderResources();	// <- Render에서 하나하나 바인딩 하는거 보기 흉하니까 따로 빼두자 240930(정)

	private:
		Shader*							shaderCom = nullptr;
		VIBufferRect*					viBufferCom = nullptr;
		Texture*						textureCom = nullptr;


	public:
		static shared_ptr<BackGround>	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		virtual shared_ptr<GameObject>	Clone(void* pArg);
		~BackGround() override;
	};

}