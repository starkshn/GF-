#pragma once
#include "ToolDefines.h"
#include "GameObject.h"

namespace Engine
{

	class ColBoundingBox;

}
namespace Tool
{

	class ColCube final : public GameObject
	{
	public:
		ColCube(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		ColCube(const ColCube& Prototype);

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

	public:
		static shared_ptr<ColCube>		Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		virtual shared_ptr<GameObject>	Clone(void* pArg);
		~ColCube() override;
	};

}