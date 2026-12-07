#pragma once
#include "ToolDefines.h"
#include "GameObject.h"


namespace Engine
{

	class Texture;
	class ColBoundingBox;

}
namespace Tool
{


	class TempCube final : public GameObject
	{
	public:
		TempCube(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		TempCube(const TempCube& Prototype);

	public:
		virtual HRESULT					InitializePrototype() override;
		virtual HRESULT					Initialize(void* pArg) override;
		virtual void					PriorityUpdate(_float fTimeDelta) override;
		virtual void					Update(_float fTimeDelta) override;
		virtual void					LateUpdate(_float fTimeDelta) override;
		virtual HRESULT					Render() override;

	private:
		HRESULT							CreateComponents();

	private:
		ColBoundingBox*					boundingBox = nullptr;
		Texture*						textureCom = nullptr;

	public:
		static shared_ptr<TempCube>		Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		virtual shared_ptr<GameObject>	Clone(void* pArg);
		~TempCube() override;

	};

}